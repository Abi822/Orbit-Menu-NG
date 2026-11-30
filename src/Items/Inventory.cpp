#include "Items/Inventory.h"
#include "Items/ItemKind.h"

namespace Orbit::Items
{
	namespace
	{
		RE::ExtraDataList *FindWorn(const RE::InventoryEntryData &a_entry, RE::ExtraDataType a_worn)
		{
			if (!a_entry.extraLists)
			{
				return nullptr;
			}
			for (auto *list : *a_entry.extraLists)
			{
				if (list && list->HasType(a_worn))
				{
					return list;
				}
			}
			return nullptr;
		}
	}

	RE::TESForm *Inventory::HeldItem(bool a_leftHand) const
	{
		if (auto *item = _player.GetEquippedObject(a_leftHand))
		{
			return item;
		}
		if (!a_leftHand)
		{
			return nullptr;
		}
		const auto &biped = _player.GetBiped();
		auto *shield = biped ? biped->objects[RE::BIPED_OBJECTS::kShield].item : nullptr;
		return shield && shield->Is(RE::FormType::Armor) ? shield : nullptr;
	}

	bool Inventory::IsInHand(const RE::TESForm &a_item, std::string_view a_name, bool a_leftHand) const
	{
		auto *held = HeldItem(a_leftHand);
		if (held != &a_item)
		{
			return false;
		}
		if (held->Is(RE::FormType::Spell))
		{
			return true;
		}
		auto *object = held->As<RE::TESBoundObject>();
		return object && IsSlotCopy(*object, HeldCopyName(*object, a_leftHand), a_name);
	}

	bool Inventory::IsEquipped(RE::TESForm &a_item, std::string_view a_name) const
	{
		if (auto *ammo = a_item.As<RE::TESAmmo>())
		{
			return _player.GetCurrentAmmo() == ammo && IsWornCopy(*ammo, a_name);
		}
		if (_player.GetActorRuntimeData().selectedPower == &a_item)
		{
			return true;
		}
		if (auto *armor = a_item.As<RE::TESObjectARMO>(); armor && !armor->IsShield())
		{
			return _player.GetWornArmor(armor->GetFormID()) && IsWornCopy(*armor, a_name);
		}
		return IsInHand(a_item, a_name, kRightHand) || IsInHand(a_item, a_name, kLeftHand);
	}

	Core::HeldIn Inventory::HandsHolding(const RE::TESForm &a_item, std::string_view a_name) const
	{
		const bool left = IsInHand(a_item, a_name, kLeftHand);
		const bool right = IsInHand(a_item, a_name, kRightHand);
		if (!left && !right)
		{
			return Core::HeldIn::kNone;
		}
		if ((left && right) || IsTwoHanded(a_item))
		{
			return Core::HeldIn::kBoth;
		}
		return left ? Core::HeldIn::kLeft : Core::HeldIn::kRight;
	}

	bool Inventory::Knows(RE::TESForm &a_magic) const
	{
		if (auto *shout = a_magic.As<RE::TESShout>())
		{
			return _player.HasShout(shout);
		}
		auto *spell = a_magic.As<RE::SpellItem>();
		if (!spell)
		{
			return false;
		}
		if (_player.HasSpell(spell))
		{
			return true;
		}
		const auto *race = _player.GetRace();
		return race && race->actorEffects && race->actorEffects->GetIndex(spell).has_value();
	}

	RE::ExtraDataList *Inventory::HeldExtraList(bool a_leftHand) const
	{
		auto *entry = _player.GetEquippedEntryData(a_leftHand);
		if (!entry || !entry->extraLists)
		{
			return nullptr;
		}
		if (auto *list = FindWorn(*entry, a_leftHand ? RE::ExtraDataType::kWornLeft : RE::ExtraDataType::kWorn))
		{
			return list;
		}
		return entry->extraLists->empty() ? nullptr : entry->extraLists->front();
	}

	RE::ExtraDataList *Inventory::WornExtraList(RE::TESBoundObject &a_object) const
	{
		const auto entry = InventoryEntry(a_object).second;
		return entry ? FindWorn(*entry, RE::ExtraDataType::kWorn) : nullptr;
	}

	std::optional<CarriedCopy> Inventory::FindCarriedCopy(RE::TESBoundObject &a_object, std::string_view a_name, const CarriedCopy *a_taken) const
	{
		const auto [total, entry] = InventoryEntry(a_object);
		if (total <= 0)
		{
			return std::nullopt;
		}

		const bool inRight = HeldItem(kRightHand) == &a_object;
		const bool inLeft = HeldItem(kLeftHand) == &a_object;
		std::int32_t countInLists = 0;
		std::int32_t usable = 0;
		RE::ExtraDataList *anyFree = nullptr;
		RE::ExtraDataList *namedFree = nullptr;
		RE::ExtraDataList *anyHeld = nullptr;
		RE::ExtraDataList *namedHeld = nullptr;
		if (entry && entry->extraLists)
		{
			for (auto *list : *entry->extraLists)
			{
				if (!list)
				{
					continue;
				}
				countInLists += list->GetCount();
				const char *listName = list->GetDisplayName(&a_object);
				if (listName && IsOnOtherSlot(a_object, listName, a_name))
				{
					continue;
				}
				usable += list->GetCount();
				if (a_taken && list == a_taken->extraList)
				{
					continue;
				}
				const bool held = (inRight && list->HasType(RE::ExtraDataType::kWorn)) || (inLeft && list->HasType(RE::ExtraDataType::kWornLeft));
				auto &any = held ? anyHeld : anyFree;
				auto &named = held ? namedHeld : namedFree;
				if (!any)
				{
					any = list;
				}
				if (!named && listName && a_name == listName)
				{
					named = list;
				}
			}
		}

		std::int32_t plain = IsOnOtherSlot(a_object, a_object.GetName(), a_name) ? 0 : total - countInLists;
		usable += plain;
		plain -= a_taken && !a_taken->extraList ? 1 : 0;
		if (namedFree)
		{
			return CarriedCopy{namedFree, usable};
		}
		if (plain > 0)
		{
			return CarriedCopy{nullptr, usable};
		}
		for (auto *list : {anyFree, namedHeld, anyHeld})
		{
			if (list)
			{
				return CarriedCopy{list, usable};
			}
		}
		return std::nullopt;
	}

	const char *Inventory::HeldCopyName(RE::TESBoundObject &a_object, bool a_leftHand) const
	{
		if (const auto entry = InventoryEntry(a_object).second)
		{
			auto *list = FindWorn(*entry, a_leftHand ? RE::ExtraDataType::kWornLeft : RE::ExtraDataType::kWorn);
			if (!list && a_object.Is(RE::FormType::Armor, RE::FormType::Light))
			{
				list = FindWorn(*entry, RE::ExtraDataType::kWorn);
			}
			if (list)
			{
				return list->GetDisplayName(&a_object);
			}
		}
		auto *equipped = _player.GetEquippedEntryData(a_leftHand);
		return equipped ? equipped->GetDisplayName() : nullptr;
	}

	bool Inventory::IsWornCopy(RE::TESBoundObject &a_object, std::string_view a_name) const
	{
		auto *list = WornExtraList(a_object);
		return IsSlotCopy(a_object, list ? list->GetDisplayName(&a_object) : nullptr, a_name);
	}

	bool Inventory::IsSlotCopy(RE::TESBoundObject &a_object, const char *a_copyName, std::string_view a_name) const
	{
		if (!a_copyName)
		{
			return std::ranges::none_of(_slots, [&](const AssignedItem &a_slot)
										{ return a_slot.formID == a_object.GetFormID() && a_slot.name != a_name; });
		}
		return a_name == a_copyName || (!CarriesCopyNamed(a_object, a_name) && !IsOnOtherSlot(a_object, a_copyName, a_name));
	}

	bool Inventory::IsOnOtherSlot(const RE::TESForm &a_item, std::string_view a_copyName, std::string_view a_slotName) const
	{
		return a_copyName != a_slotName && std::ranges::any_of(_slots, [&](const AssignedItem &a_slot)
														   { return a_slot.formID == a_item.GetFormID() && a_slot.name == a_copyName; });
	}

	bool Inventory::CarriesCopyNamed(RE::TESBoundObject &a_object, std::string_view a_name) const
	{
		const auto [total, entry] = InventoryEntry(a_object);
		std::int32_t countInLists = 0;
		if (entry && entry->extraLists)
		{
			for (auto *list : *entry->extraLists)
			{
				if (!list)
				{
					continue;
				}
				countInLists += list->GetCount();
				const char *listName = list->GetDisplayName(&a_object);
				if (listName && a_name == listName)
				{
					return true;
				}
			}
		}
		return total > countInLists && a_name == a_object.GetName();
	}

	RE::TESObjectREFR::InventoryItemMap::mapped_type Inventory::InventoryEntry(RE::TESBoundObject &a_object) const
	{
		auto inventory = _player.GetInventory([&a_object](RE::TESBoundObject &a_candidate)
											  { return &a_candidate == &a_object; });
		const auto it = inventory.find(&a_object);
		if (it == inventory.end())
		{
			return {0, nullptr};
		}
		return std::move(it->second);
	}
}
