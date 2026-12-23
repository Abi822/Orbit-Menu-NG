#pragma once

#include "Core/SlotView.h"
#include "Items/SlotStore.h"

namespace Orbit::Items
{
	inline constexpr bool kLeftHand = true;
	inline constexpr bool kRightHand = false;

	struct CarriedCopy
	{
		RE::ExtraDataList *extraList = nullptr;
		std::int32_t usableCount = 0;
		bool IsInHand(bool a_leftHand) const { return extraList && extraList->HasType(a_leftHand ? RE::ExtraDataType::kWornLeft : RE::ExtraDataType::kWorn); }
	};

	class Inventory
	{
	public:
		Inventory(RE::PlayerCharacter &a_player, const SlotArray &a_slots) : _player(a_player), _slots(a_slots) {}
		RE::TESForm *HeldItem(bool a_leftHand) const;
		bool IsInHand(const RE::TESForm &a_item, std::string_view a_name, bool a_leftHand) const;
		bool IsEquipped(RE::TESForm &a_item, std::string_view a_name) const;
		Core::HeldIn HandsHolding(const RE::TESForm &a_item, std::string_view a_name) const;
		bool Knows(RE::TESForm &a_magic) const;
		RE::ExtraDataList *WornExtraList(RE::TESBoundObject &a_object, bool a_leftHand = kRightHand) const;
		std::optional<CarriedCopy> FindCarriedCopy(RE::TESBoundObject &a_object, std::string_view a_name, const CarriedCopy *a_otherCopy = nullptr) const;

	private:
		const char *HeldCopyName(RE::TESBoundObject &a_object, bool a_leftHand) const;
		bool IsWornCopy(RE::TESBoundObject &a_object, std::string_view a_name) const;
		bool IsSlotCopy(RE::TESBoundObject &a_object, const char *a_copyName, std::string_view a_name) const;
		bool IsOnOtherSlot(const RE::TESForm &a_item, std::string_view a_copyName, std::string_view a_slotName) const;
		bool CarriesCopyNamed(RE::TESBoundObject &a_object, std::string_view a_name) const;
		RE::TESObjectREFR::InventoryItemMap::mapped_type InventoryEntry(RE::TESBoundObject &a_object) const;
		RE::PlayerCharacter &_player;
		SlotArray _slots;
	};
}
