#include "UI/OrbitMenu/Content/Content.h"
#include "Items/EquipController.h"
#include "Items/ItemSlotStacking.h"
#include "Items/SlotStore.h"
#include "Items/SlotViewBuilder.h"
#include "Translation/Translation.h"

namespace Orbit::UI::OrbitMenu
{
	int Content::FirstFilledSlot() const
	{
		for (int slot = 0; slot < Core::kMaxSlots; ++slot)
		{
			if (View(slot).state != Core::SlotState::kEmpty)
			{
				return slot;
			}
		}
		return Core::kSlotNone;
	}

	bool Content::DescribeSlots(const Config::Settings &a_settings, bool a_force)
	{
		const auto slotChanges = Items::SlotStore::Get().ChangeCount();
		const auto equipChanges = Items::EquipController::Get().ChangeCount();
		if (!a_force && slotChanges == _seenSlotChanges && equipChanges == _seenEquipChanges)
		{
			return false;
		}
		_seenSlotChanges = slotChanges;
		_seenEquipChanges = equipChanges;
		_lastEquippedSlot = Items::EquipController::Get().LastEquippedSlot();

		auto views = Items::SlotViewBuilder::DescribeAll(Items::SlotStore::Get().Snapshot(), a_settings);
		if (a_settings.enableItemSlotStacking)
		{
			Items::ItemSlotStacking::Get().AddStats(views);
		}
		if (views == _views)
		{
			return false;
		}
		_views = std::move(views);
		return true;
	}

	void Content::RefreshSlots(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings, const Skins::Skin &a_skin)
	{
		_emptyLabel = Measure(a_text, Translation::Translate("Empty"));
		_noSlotsLabel = Measure(a_text, Translation::Translate("No Slots"));
		Core::PerSlot<IconRequest> icons;
		for (std::size_t i = 0; i < _views.size(); ++i)
		{
			icons[i] = IconRequest::FindIcon(_views[i], a_skin);
			_descriptions[i] = ItemDescriptionLayout::PlaceItemDescription(a_text, _views[i].description, a_settings, !icons[i].IsEmpty());
			RefreshSlotText(i, a_text, a_settings);
		}
		if (icons != _iconRequests)
		{
			_iconRequests = std::move(icons);
			++_iconChanges;
		}
	}
}
