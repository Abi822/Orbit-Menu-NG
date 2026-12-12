#include "Items/EquipController.h"
#include "Items/Inventory.h"
#include "Items/ItemKind.h"
#include "Items/Pages.h"
#include "Items/SlotStore.h"

#undef GetObject

namespace Orbit::Items
{
	namespace
	{
		constexpr std::uint32_t kVoiceSource = 2;

		const RE::BGSEquipSlot *HandSlot(bool a_leftHand)
		{
			const auto *objects = RE::BGSDefaultObjectManager::GetSingleton();
			return objects ? objects->GetObject<RE::BGSEquipSlot>(a_leftHand ? RE::DEFAULT_OBJECT::kLeftHandEquip : RE::DEFAULT_OBJECT::kRightHandEquip) : nullptr;
		}

		bool CanChangeHands(const RE::TESForm &a_form)
		{
			return a_form.Is(RE::FormType::Weapon, RE::FormType::Spell, RE::FormType::Scroll) && !IsTwoHanded(a_form);
		}

		bool IsCopyInHand(const CarriedCopy &a_copy, bool a_leftHand)
		{
			return a_copy.extraList && a_copy.extraList->HasType(a_leftHand ? RE::ExtraDataType::kWornLeft : RE::ExtraDataType::kWorn);
		}

		bool IsHeldByPressedHand(Input::Hand a_hand, bool a_inLeft, bool a_inRight)
		{
			switch (a_hand)
			{
			case Input::Hand::kLeft:
				return a_inLeft;
			case Input::Hand::kRight:
				return a_inRight;
			case Input::Hand::kBoth:
				return a_inLeft || a_inRight;
			default:
				return false;
			}
		}

		// Stops player from holding ghost spells
		void UnequipSpell(RE::ActorEquipManager &a_equipManager, RE::Actor &a_actor, RE::SpellItem &a_spell, const RE::BGSEquipSlot *a_slot)
		{
			if (!a_slot)
			{
				return;
			}
			using func_t = void (*)(RE::ActorEquipManager *, RE::Actor *, RE::SpellItem *, const RE::BGSEquipSlot *);
			static REL::Relocation<func_t> func{RELOCATION_ID(37946, 38902)};
			func(&a_equipManager, &a_actor, &a_spell, a_slot);
		}

		void UnequipShout(RE::ActorEquipManager &a_equipManager, RE::Actor &a_actor, RE::TESShout &a_shout)
		{
			using func_t = void (*)(RE::ActorEquipManager *, RE::Actor *, RE::TESShout *);
			static REL::Relocation<func_t> func{RELOCATION_ID(37948, 38904)};
			func(&a_equipManager, &a_actor, &a_shout);
		}

		void UnequipPower(RE::ActorEquipManager &a_equipManager, RE::Actor &a_actor, RE::SpellItem &a_power)
		{
			using func_t = void (*)(RE::ActorEquipManager *, RE::Actor *, RE::SpellItem *, std::uint32_t);
			static REL::Relocation<func_t> func{RELOCATION_ID(37947, 38903)};
			func(&a_equipManager, &a_actor, &a_power, kVoiceSource);
		}

		// Handles equipping and unequipping items for player.
		class Equipper
		{
		public:
			static std::optional<Equipper> Create()
			{
				auto *player = RE::PlayerCharacter::GetSingleton();
				auto *equipManager = RE::ActorEquipManager::GetSingleton();
				if (!player || !equipManager)
				{
					return std::nullopt;
				}
				return Equipper{*player, *equipManager};
			}

			void EquipOrUse(RE::TESForm &a_form, const AssignedItem &a_assigned, Input::Hand a_hand)
			{
				switch (GetItemKind(&a_form))
				{
				case ItemKind::kWeapon:
				case ItemKind::kScroll:
				case ItemKind::kShield:
				case ItemKind::kTorch:
					EquipHeld(*a_form.As<RE::TESBoundObject>(), a_assigned, a_hand);
					break;
				case ItemKind::kArmor:
					EquipArmor(*a_form.As<RE::TESObjectARMO>(), a_assigned, a_hand);
					break;
				case ItemKind::kSpell:
					EquipSpell(*a_form.As<RE::SpellItem>(), a_assigned, a_hand);
					break;
				case ItemKind::kPower:
				case ItemKind::kShout:
					EquipPowerOrShout(a_form, a_assigned, a_hand);
					break;
				case ItemKind::kAmmo:
					EquipAmmo(*a_form.As<RE::TESAmmo>(), a_assigned, a_hand);
					break;
				case ItemKind::kConsumable:
				case ItemKind::kMisc:
					UseItem(*a_form.As<RE::TESBoundObject>(), a_assigned);
					break;
				default:
					break;
				}
			}

			void SwapHands()
			{
				auto *right = _inventory.HeldItem(kRightHand);
				auto *left = _inventory.HeldItem(kLeftHand);
				if (right == left || (right && !CanChangeHands(*right)) || (left && !CanChangeHands(*left)))
				{
					return;
				}

				auto *rightList = right ? TakeOffCopy(*right, kRightHand, !left) : nullptr;
				auto *leftList = left ? TakeOffCopy(*left, kLeftHand, !right) : nullptr;
				if (right)
				{
					EquipItemInHand(*right, rightList, kLeftHand, !left || !left->Is(RE::FormType::Spell));
				}
				if (left)
				{
					EquipItemInHand(*left, leftList, kRightHand, !right);
				}
				logger::info("Equip Controller: Swapped the items in the left and right hands");
			}

		private:
			Equipper(RE::PlayerCharacter &a_player, RE::ActorEquipManager &a_equipManager) : _player(a_player),
																							 _equipManager(a_equipManager),
																							 _inventory(a_player, SlotStore::Get().Snapshot())
			{
			}

			void EquipHeld(RE::TESBoundObject &a_object, const AssignedItem &a_assigned, Input::Hand a_hand)
			{
				const auto copy = FindCopy(a_object, a_assigned);
				if (!copy)
				{
					return;
				}

				const bool inLeft = _inventory.IsInHand(a_object, a_assigned.name, kLeftHand);
				const bool inRight = _inventory.IsInHand(a_object, a_assigned.name, kRightHand);
				const bool leftOnly = a_object.Is(RE::FormType::Armor, RE::FormType::Light);
				if (leftOnly || IsTwoHanded(a_object))
				{
					if (!(leftOnly ? inLeft : inRight))
					{
						_equipManager.EquipObject(&_player, &a_object, copy->extraList, 1, nullptr, false);
					}
					else if (IsHeldByPressedHand(a_hand, inLeft, inRight) || (a_object.Is(RE::FormType::Light) && a_hand != Input::Hand::kDefault))
					{
						_equipManager.UnequipObject(&_player, &a_object, _inventory.WornExtraList(a_object, leftOnly), 1, nullptr, false);
					}
					return;
				}

				switch (a_hand)
				{
				case Input::Hand::kLeft:
					EquipInOneHand(a_object, *copy, kLeftHand, inLeft);
					break;
				case Input::Hand::kRight:
					EquipInOneHand(a_object, *copy, kRightHand, inRight);
					break;
				case Input::Hand::kBoth:
					EquipInBothHands(a_object, a_assigned, *copy, inLeft, inRight);
					break;
				default:
					EquipInDefaultHand(a_object, *copy, inRight);
					break;
				}
			}

			void EquipInOneHand(RE::TESBoundObject &a_object, const CarriedCopy &a_copy, bool a_leftHand, bool a_inHand)
			{
				if (a_inHand)
				{
					UnequipObjectFromHand(a_object, a_leftHand);
				}
				else
				{
					EquipCopy(a_object, a_copy, a_leftHand);
				}
			}

			void EquipInBothHands(RE::TESBoundObject &a_object, const AssignedItem &a_assigned, const CarriedCopy &a_copy, bool a_inLeft, bool a_inRight)
			{
				if (a_inLeft && a_inRight)
				{
					UnequipObjectFromHand(a_object, kRightHand);
					UnequipObjectFromHand(a_object, kLeftHand, false);
					return;
				}

				std::optional<CarriedCopy> other;
				if (!a_inLeft && a_copy.usable > 1)
				{
					other = a_inRight ? a_copy : _inventory.FindCarriedCopy(a_object, a_assigned.name, &a_copy);
				}
				const bool equipLeft = other && !IsCopyInHand(*other, kRightHand);
				if (!a_inRight)
				{
					EquipCopy(a_object, a_copy, kRightHand);
				}
				if (equipLeft)
				{
					_equipManager.EquipObject(&_player, &a_object, other->extraList, 1, HandSlot(kLeftHand), false, false, a_inRight);
				}
			}

			void EquipInDefaultHand(RE::TESBoundObject &a_object, const CarriedCopy &a_copy, bool a_inRight)
			{
				if (a_inRight)
				{
					return;
				}
				if (IsCopyInHand(a_copy, kLeftHand))
				{
					EquipCopy(a_object, a_copy, kRightHand);
					return;
				}
				const auto *slot = a_object.Is(RE::FormType::Scroll) ? HandSlot(kRightHand) : nullptr;
				_equipManager.EquipObject(&_player, &a_object, a_copy.extraList, 1, slot, false);
			}

			void EquipArmor(RE::TESObjectARMO &a_armor, const AssignedItem &a_assigned, Input::Hand a_hand)
			{
				if (_inventory.IsEquipped(a_armor, a_assigned.name))
				{
					if (a_hand != Input::Hand::kDefault)
					{
						_equipManager.UnequipObject(&_player, &a_armor, _inventory.WornExtraList(a_armor), 1, nullptr, false);
					}
					return;
				}
				if (const auto copy = FindCopy(a_armor, a_assigned))
				{
					_equipManager.EquipObject(&_player, &a_armor, copy->extraList, 1, nullptr, false);
				}
			}

			void EquipSpell(RE::SpellItem &a_spell, const AssignedItem &a_assigned, Input::Hand a_hand)
			{
				if (!_inventory.Knows(a_spell))
				{
					logger::info("Equip Controller: Player doesn't know {}", a_assigned.name);
					return;
				}

				const bool inLeft = _inventory.IsInHand(a_spell, a_assigned.name, kLeftHand);
				const bool inRight = _inventory.IsInHand(a_spell, a_assigned.name, kRightHand);
				if (a_spell.IsTwoHanded())
				{
					if (IsHeldByPressedHand(a_hand, inLeft, inRight))
					{
						UnequipSpellFromHands(a_spell, inLeft, inRight);
					}
					else
					{
						_equipManager.EquipSpell(&_player, &a_spell, a_spell.GetEquipSlot());
					}
					return;
				}

				const bool useLeft = a_hand == Input::Hand::kLeft || a_hand == Input::Hand::kBoth;
				const bool useRight = a_hand != Input::Hand::kLeft;
				const bool held = (inLeft || !useLeft) && (inRight || !useRight);
				if (held)
				{
					if (a_hand != Input::Hand::kDefault)
					{
						UnequipSpellFromHands(a_spell, useLeft, useRight);
					}
					return;
				}
				if (useLeft && !inLeft)
				{
					_equipManager.EquipSpell(&_player, &a_spell, HandSlot(kLeftHand));
				}
				if (useRight && !inRight)
				{
					_equipManager.EquipSpell(&_player, &a_spell, HandSlot(kRightHand));
				}
			}

			void EquipPowerOrShout(RE::TESForm &a_form, const AssignedItem &a_assigned, Input::Hand a_hand)
			{
				if (!_inventory.Knows(a_form))
				{
					logger::info("Equip Controller: Player doesn't know {}", a_assigned.name);
					return;
				}
				const bool unequip = _inventory.IsEquipped(a_form, a_assigned.name);
				if (unequip && a_hand == Input::Hand::kDefault)
				{
					return;
				}
				if (auto *shout = a_form.As<RE::TESShout>())
				{
					if (unequip)
					{
						UnequipShout(_equipManager, _player, *shout);
					}
					else
					{
						_equipManager.EquipShout(&_player, shout);
					}
				}
				else if (auto *power = a_form.As<RE::SpellItem>())
				{
					if (unequip)
					{
						UnequipPower(_equipManager, _player, *power);
					}
					else
					{
						_equipManager.EquipSpell(&_player, power, power->GetEquipSlot());
					}
				}
			}

			void EquipAmmo(RE::TESAmmo &a_ammo, const AssignedItem &a_assigned, Input::Hand a_hand)
			{
				const auto copy = FindCopy(a_ammo, a_assigned);
				if (!copy)
				{
					return;
				}
				if (_inventory.IsEquipped(a_ammo, a_assigned.name))
				{
					if (a_hand != Input::Hand::kDefault)
					{
						auto *worn = _inventory.WornExtraList(a_ammo);
						const auto count = worn ? worn->GetCount() : copy->usable;
						_equipManager.UnequipObject(&_player, &a_ammo, worn, static_cast<std::uint32_t>(count), nullptr, false);
					}
					return;
				}
				const auto count = copy->extraList ? copy->extraList->GetCount() : copy->usable;
				_equipManager.EquipObject(&_player, &a_ammo, copy->extraList, static_cast<std::uint32_t>(count), nullptr, false);
			}

			void UseItem(RE::TESBoundObject &a_item, const AssignedItem &a_assigned)
			{
				const auto copy = _inventory.FindCarriedCopy(a_item, a_assigned.name);
				if (!copy)
				{
					logger::info("Equip Controller: Player has no {} left", a_assigned.name);
					return;
				}
				const bool misc = a_item.Is(RE::FormType::Misc); // Checks Misc items, so they equip right away and their scripts run, for mods like Skyrim's Got Talent
				_equipManager.EquipObject(&_player, &a_item, copy->extraList, 1, nullptr, false, misc);
			}

			RE::ExtraDataList *TakeOffCopy(RE::TESForm &a_item, bool a_leftHand, bool a_otherHandEmpty)
			{
				if (a_item.Is(RE::FormType::Spell))
				{
					if (a_otherHandEmpty)
					{
						UnequipSpell(_equipManager, _player, *a_item.As<RE::SpellItem>(), HandSlot(a_leftHand));
					}
					return nullptr;
				}
				auto *object = a_item.As<RE::TESBoundObject>();
				auto *list = _inventory.WornExtraList(*object, a_leftHand);
				const char *listName = list ? list->GetDisplayName(object) : nullptr;
				const std::string name = listName ? listName : a_item.GetName();
				UnequipObjectFromHand(*object, a_leftHand, false);
				const auto copy = _inventory.FindCarriedCopy(*object, name);
				return copy ? copy->extraList : nullptr;
			}

			void EquipItemInHand(RE::TESForm &a_item, RE::ExtraDataList *a_extra, bool a_leftHand, bool a_playSound)
			{
				if (a_item.Is(RE::FormType::Spell))
				{
					_equipManager.EquipSpell(&_player, a_item.As<RE::SpellItem>(), HandSlot(a_leftHand));
				}
				else
				{
					_equipManager.EquipObject(&_player, a_item.As<RE::TESBoundObject>(), a_extra, 1, HandSlot(a_leftHand), false, false, a_playSound);
				}
			}

			std::optional<CarriedCopy> FindCopy(RE::TESBoundObject &a_object, const AssignedItem &a_assigned) const
			{
				const auto copy = _inventory.FindCarriedCopy(a_object, a_assigned.name);
				if (!copy)
				{
					logger::info("Equip Controller: {} is not in inventory", a_assigned.name);
				}
				return copy;
			}

			void EquipCopy(RE::TESBoundObject &a_object, const CarriedCopy &a_copy, bool a_leftHand)
			{
				auto *list = a_copy.extraList;
				if (IsCopyInHand(a_copy, !a_leftHand) && UnequipObjectFromHand(a_object, !a_leftHand, false))
				{
					list = nullptr;
				}
				_equipManager.EquipObject(&_player, &a_object, list, 1, HandSlot(a_leftHand), false);
			}

			bool UnequipObjectFromHand(RE::TESBoundObject &a_object, bool a_leftHand, bool a_playSound = true)
			{
				return _equipManager.UnequipObject(&_player, &a_object, _inventory.WornExtraList(a_object, a_leftHand), 1, HandSlot(a_leftHand), false, false, a_playSound);
			}

			void UnequipSpellFromHands(RE::SpellItem &a_spell, bool a_left, bool a_right)
			{
				if (a_left)
				{
					UnequipSpell(_equipManager, _player, a_spell, HandSlot(kLeftHand));
				}
				if (a_right)
				{
					UnequipSpell(_equipManager, _player, a_spell, HandSlot(kRightHand));
				}
			}

			RE::PlayerCharacter &_player;
			RE::ActorEquipManager &_equipManager;
			Inventory _inventory;
		};
	}

	EquipController &EquipController::Get()
	{
		static EquipController instance;
		return instance;
	}

	void EquipController::Register()
	{
		if (auto *events = RE::ScriptEventSourceHolder::GetSingleton())
		{
			events->AddEventSink<RE::TESEquipEvent>(this);
		}
	}

	void EquipController::EquipSlot(int a_slot, Input::Hand a_hand)
	{
		const auto slot = SlotStore::Get().Slot(a_slot);
		auto *form = slot.IsEmpty() ? nullptr : RE::TESForm::LookupByID(slot.formID);
		auto equipper = Equipper::Create();
		if (!form || !equipper)
		{
			return;
		}
		logger::info("Equip Controller: Slot {}: {}", a_slot + 1, slot.name);
		equipper->EquipOrUse(*form, slot, a_hand);
		{
			std::scoped_lock lock{_lock};
			_lastEquippedPage = Pages::Get().Current();
			_lastEquippedSlot = a_slot;
		}
		++_changes;
	}

	void EquipController::SwapHands()
	{
		if (auto equipper = Equipper::Create())
		{
			equipper->SwapHands();
			++_changes;
		}
	}

	int EquipController::LastEquippedSlot() const
	{
		std::scoped_lock lock{_lock};
		return _lastEquippedPage == Pages::Get().Current() ? _lastEquippedSlot : -1;
	}

	void EquipController::Revert() // Forgets the Show Last Equipped Item after next save load, permanently not stuck to the last equipped item
	{
		std::scoped_lock lock{_lock};
		_lastEquippedPage = -1;
		_lastEquippedSlot = -1;
	}

	RE::BSEventNotifyControl EquipController::ProcessEvent(const RE::TESEquipEvent *a_event, RE::BSTEventSource<RE::TESEquipEvent> *)
	{
		if (a_event && a_event->actor.get() == RE::PlayerCharacter::GetSingleton())
		{
			++_changes;
		}
		return RE::BSEventNotifyControl::kContinue;
	}
}
