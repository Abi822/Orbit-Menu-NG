#pragma once

#include "Config/Settings.h"
#include "Core/SlotView.h"
#include "Core/Slots.h"
#include "Items/Inventory.h"
#include "Items/ItemKind.h"
#include "Items/SlotStore.h"

namespace Orbit::Items
{
	class SlotViewBuilder
	{
	public:
		static Core::PerSlot<Core::SlotView> DescribeAll(const SlotArray &a_slots, const Config::Settings &a_settings);

	private:
		SlotViewBuilder(RE::PlayerCharacter &a_player, const SlotArray &a_slots, const Config::Settings &a_settings);
		Core::SlotView Describe(const AssignedItem &a_assigned) const;
		Core::SlotView DescribeForm(RE::TESForm &a_form, const std::string &a_name, ItemKind a_kind, RE::ExtraDataList *&a_extraList) const;
		Core::SlotView MissingView(const std::string &a_name, std::string a_status) const;
		void AddIcon(Core::SlotView &a_view, const RE::TESForm &a_form, const RE::ExtraDataList *a_extraList) const;
		RE::PlayerCharacter &_player;
		Inventory _inventory;
		const Config::Settings &_settings;
	};
}
