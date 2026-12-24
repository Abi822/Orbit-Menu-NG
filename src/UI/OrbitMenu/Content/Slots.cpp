#include "UI/OrbitMenu/Content/Content.h"
#include "Items/EquipController.h"
#include "Items/Pages.h"
#include "Items/ItemSlotStacking.h"
#include "Items/SlotStore.h"
#include "Items/SlotViewBuilder.h"
#include "Translation/Translation.h"

namespace Orbit::UI::OrbitMenu
{
	static IconRequest GetIconRequest(const Core::SlotView &a_view, const Skins::Skin &a_skin)
	{
		IconRequest request;
		if (a_view.state == Core::SlotState::kEmpty)
		{
			return request;
		}
		if (const auto *form = RE::TESForm::LookupByID(a_view.formID))
		{
			request.skinFile = a_skin.IconFile(*form, a_view.type);
		}
		if (request.skinFile.empty())
		{
			request.icon = a_view.icon;
		}
		return request;
	}

	static ItemDescriptionLayout LayoutDescription(const Core::ItemDescription &a_description, bool a_hasIcon, const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
	{
		if (!a_settings.showItemDescription)
		{
			return {};
		}
		if (a_settings.staticItemDescription)
		{
			return ItemDescriptionLayout::ComputeStaticDescription(a_text, a_description, a_settings);
		}
		return ItemDescriptionLayout::ComputeDynamicDescription(a_text, a_description, a_settings, a_hasIcon);
	}

	void Content::PreloadPageIcons(const Config::Settings &a_settings, const Skins::Skin &a_skin)
	{
		_pageIcons.clear();
		if (!a_settings.enablePages)
		{
			return;
		}
		auto settings = a_settings;
		settings.showItemDescription = false;
		const auto pages = Items::Pages::Get().Snapshot();
		const auto pageCount = static_cast<std::size_t>(Items::Pages::Get().PageCount(a_settings));
		for (std::size_t page = 0; page < pageCount; ++page)
		{
			for (const auto &view : Items::SlotViewBuilder::DescribeAll(pages[page], settings))
			{
				auto icon = GetIconRequest(view, a_skin);
				if (!icon.IsEmpty())
				{
					_pageIcons.push_back(std::move(icon));
				}
			}
		}
	}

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
			icons[i] = GetIconRequest(_views[i], a_skin);
			_descriptions[i] = LayoutDescription(_views[i].description, !icons[i].IsEmpty(), a_text, a_settings);
			RefreshSlotText(i, a_text, a_settings);
		}
		if (icons != _iconRequests)
		{
			_iconRequests = std::move(icons);
			++_iconChanges;
		}
	}
}
