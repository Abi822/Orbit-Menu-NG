#include "Items/SlotViewBuilder.h"
#include "Integration/I4/Icons.h"
#include "Items/ItemDescription.h"
#include "Items/ItemTypeIcons.h"
#include "Translation/Translation.h"

namespace Orbit::Items
{
	Core::PerSlot<Core::SlotView> SlotViewBuilder::DescribeAll(const SlotArray &a_slots, const Config::Settings &a_settings)
	{
		Core::PerSlot<Core::SlotView> views{};
		auto *player = RE::PlayerCharacter::GetSingleton();
		if (!player)
		{
			return views;
		}
		const SlotViewBuilder builder{*player, a_slots, a_settings};
		for (std::size_t i = 0; i < static_cast<std::size_t>(a_settings.numberOfSlots); ++i)
		{
			if (!a_slots[i].IsEmpty())
			{
				views[i] = builder.Describe(a_slots[i]);
			}
		}
		return views;
	}

	SlotViewBuilder::SlotViewBuilder(RE::PlayerCharacter &a_player, const SlotArray &a_slots, const Config::Settings &a_settings) : _player(a_player),
																																	_inventory(a_player, a_slots),
																																	_settings(a_settings)
	{
	}

	Core::SlotView SlotViewBuilder::Describe(const AssignedItem &a_assigned) const
	{
		auto *form = RE::TESForm::LookupByID(a_assigned.formID);
		const auto kind = GetItemKind(form);
		Core::SlotView view{a_assigned.name, Translation::Translate("Missing"), Core::SlotState::kMissing};
		if (kind != ItemKind::kNone)
		{
			RE::ExtraDataList *extraList = nullptr;
			view = DescribeForm(*form, a_assigned.name, kind, extraList);
			AddIcon(view, *form, extraList);
		}
		view.formID = a_assigned.formID;
		return view;
	}

	Core::SlotView SlotViewBuilder::DescribeForm(RE::TESForm &a_form, const std::string &a_name, ItemKind a_kind, RE::ExtraDataList *&a_extraList) const
	{
		std::int32_t itemCount = 0;
		RE::TESBoundObject *object = nullptr;
		if (a_kind == ItemKind::kSpell || a_kind == ItemKind::kPower || a_kind == ItemKind::kShout)
		{
			if (!_inventory.Knows(a_form))
			{
				return MissingView(a_name, Translation::Translate("Not known"));
			}
		}
		else
		{
			const bool counted = a_kind == ItemKind::kConsumable || a_kind == ItemKind::kAmmo || a_kind == ItemKind::kScroll || a_kind == ItemKind::kMisc;
			object = a_form.As<RE::TESBoundObject>();
			const auto copy = _inventory.FindCarriedCopy(*object, a_name);
			if (!copy)
			{
				return MissingView(a_name, Translation::Translate(counted ? "None left" : "Not in inventory"));
			}
			a_extraList = copy->extraList;
			if (counted)
			{
				itemCount = copy->usableCount;
			}
		}
		const auto state = _inventory.IsEquipped(a_form, a_name) ? Core::SlotState::kEquipped : Core::SlotState::kReady;
		Core::SlotView view{itemCount > 1 ? std::format("{} ({})", a_name, itemCount) : a_name, {}, state};
		if (state == Core::SlotState::kEquipped)
		{
			view.heldIn = _inventory.HandsHolding(a_form, a_name);
			if (auto *worn = object ? _inventory.WornExtraList(*object, view.heldIn == Core::HeldIn::kLeft) : nullptr)
			{
				a_extraList = worn;
			}
		}
		if (_settings.showItemDescription)
		{
			view.description = DescribeItem(_player, a_form, view.title, a_kind, a_extraList);
		}
		return view;
	}

	Core::SlotView SlotViewBuilder::MissingView(const std::string &a_name, std::string a_status) const
	{
		Core::SlotView view{a_name, std::move(a_status), Core::SlotState::kMissing};
		if (_settings.showItemDescription)
		{
			view.description = DescribeMissingItem(view.title, view.status);
		}
		return view;
	}

	void SlotViewBuilder::AddIcon(Core::SlotView &a_view, const RE::TESForm &a_form, const RE::ExtraDataList *a_extraList) const
	{
		const auto &i4 = Integration::I4::Icons::Get();
		a_view.type = Icons::ItemTypeOf(a_form);
		Integration::I4::Values itemData;
		if (_settings.useI4)
		{
			itemData = Integration::I4::ItemDataFor(a_form, a_extraList, a_view.type, a_view.state == Core::SlotState::kEquipped);
			a_view.type = i4.ChangeType(itemData, a_view.type);
		}
		const auto icon = Icons::SkyUIIconFor(a_view.type);
		a_view.iconLabel = icon.label;
		a_view.iconColor = icon.color;
		if (!_settings.useI4)
		{
			return;
		}
		auto look = i4.ChangeIcon(std::move(itemData), icon);
		a_view.iconSource = std::move(look.iconSource);
		a_view.iconLabel = std::move(look.iconLabel);
		a_view.iconColor = look.iconColor;
	}
}
