#include "UI/Skins/SkinTypeIcons.h"
#include <span>

namespace Orbit::UI::Skins
{
	namespace
	{
		struct TypeName
		{
			std::string_view subType;
			std::string_view name;
		};

		struct ArmorName
		{
			std::string_view subType;
			std::string_view light;
			std::string_view heavy;
			std::string_view clothing;
		};

		constexpr std::array kWeaponNames{TypeName{"Melee", "hand_to_hand"},
										  TypeName{"Sword", "sword_one_handed"},
										  TypeName{"Dagger", "dagger"},
										  TypeName{"WarAxe", "axe_one_handed"},
										  TypeName{"Mace", "mace"},
										  TypeName{"Greatsword", "sword_two_handed"},
										  TypeName{"Battleaxe", "axe_two_handed"},
										  TypeName{"Warhammer", "warhammer_two_handed"},
										  TypeName{"Bow", "bow"},
										  TypeName{"Crossbow", "crossbow"},
										  TypeName{"Staff", "staff"},
										  TypeName{"Pickaxe", "pickaxe"},
										  TypeName{"WoodAxe", "woodaxe"}};

		constexpr std::array kArmorNames{ArmorName{"Head", "armor_light_head", "armor_heavy_head", "armor_clothing_head"},
										 ArmorName{"Hair", "armor_light_head", "armor_heavy_head", "armor_clothing_head"},
										 ArmorName{"LongHair", "armor_light_head", "armor_heavy_head", "armor_clothing_head"},
										 ArmorName{"Body", "armor_light_chest", "armor_heavy_chest", "armor_clothing_chest"},
										 ArmorName{"Hands", "armor_light_arm", "armor_heavy_arm", "armor_clothing_arm"},
										 ArmorName{"Forearms", "armor_light_arm", "armor_heavy_arm", "armor_clothing_arm"},
										 ArmorName{"Feet", "armor_light_foot", "armor_heavy_foot", "armor_clothing_foot"},
										 ArmorName{"Calves", "armor_light_foot", "armor_heavy_foot", "armor_clothing_foot"},
										 ArmorName{"Shield", "armor_light_shield", "armor_heavy_shield", "shield"},
										 ArmorName{"Amulet", "armor_necklace", "armor_necklace", "armor_necklace"},
										 ArmorName{"Ring", "armor_ring", "armor_ring", "armor_ring"},
										 ArmorName{"Circlet", "armor_circlet", "armor_circlet", "armor_circlet"}};

		constexpr std::array kPotionNames{TypeName{"Health", "potion_health"},
										  TypeName{"HealRate", "potion_health"},
										  TypeName{"HealRateMult", "potion_health"},
										  TypeName{"Magicka", "potion_magicka"},
										  TypeName{"MagickaRate", "potion_magicka"},
										  TypeName{"MagickaRateMult", "potion_magicka"},
										  TypeName{"Stamina", "potion_stamina"},
										  TypeName{"StaminaRate", "potion_stamina"},
										  TypeName{"StaminaRateMult", "potion_stamina"},
										  TypeName{"FireResist", "potion_fire_resist"},
										  TypeName{"ElectricResist", "potion_shock_resist"},
										  TypeName{"FrostResist", "potion_frost_resist"},
										  TypeName{"Potion", "potion_default"},
										  TypeName{"Drink", "food"},
										  TypeName{"Food", "food"},
										  TypeName{"Poison", "poison_default"}};

		std::string_view NameOf(std::span<const TypeName> a_names, std::string_view a_subType)
		{
			const auto row = std::ranges::find(a_names, a_subType, &TypeName::subType);
			return row != a_names.end() ? row->name : std::string_view{};
		}

		std::string_view ArmorNameOf(const Core::ItemType &a_type)
		{
			const auto row = std::ranges::find(kArmorNames, a_type.subType, &ArmorName::subType);
			if (row == kArmorNames.end())
			{
				return "armor_default";
			}
			switch (a_type.weightClass)
			{
			case Core::WeightClass::kLight:
				return row->light;
			case Core::WeightClass::kHeavy:
				return row->heavy;
			default:
				return row->clothing;
			}
		}

		std::string_view SpellName(const Core::ItemType &a_type)
		{
			if (a_type.subType == "Power")
			{
				return "power";
			}
			switch (a_type.school)
			{
			case RE::ActorValue::kAlteration:
				return "alteration";
			case RE::ActorValue::kConjuration:
				return "conjuration";
			case RE::ActorValue::kIllusion:
				return "illusion";
			case RE::ActorValue::kRestoration:
				return "restoration";
			case RE::ActorValue::kDestruction:
				switch (a_type.resistance)
				{
				case RE::ActorValue::kResistFire:
					return "destruction_fire";
				case RE::ActorValue::kResistFrost:
					return "destruction_frost";
				case RE::ActorValue::kResistShock:
					return "destruction_shock";
				default:
					return "destruction";
				}
			default:
				return "spell_default";
			}
		}

		std::string_view PotionName(const Core::ItemType &a_type)
		{
			if (a_type.subType == "Potion" && a_type.actorValue == RE::ActorValue::kResistMagic)
			{
				return "potion_magic_resist";
			}
			return NameOf(kPotionNames, a_type.subType);
		}
	}

	std::string_view TypeIconName(const Core::ItemType &a_type)
	{
		switch (a_type.formType)
		{
		case RE::FormType::Weapon:
			return NameOf(kWeaponNames, a_type.subType);
		case RE::FormType::Armor:
			return ArmorNameOf(a_type);
		case RE::FormType::Light:
			return "torch";
		case RE::FormType::Ammo:
			return "arrow";
		case RE::FormType::Scroll:
			return "scroll";
		case RE::FormType::Spell:
			return SpellName(a_type);
		case RE::FormType::Shout:
			return "shout";
		case RE::FormType::AlchemyItem:
			return PotionName(a_type);
		default:
			return {};
		}
	}
}
