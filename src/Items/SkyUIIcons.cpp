#include "Items/SkyUIIcons.h"
#include <span>

namespace Orbit::Items
{
	struct SubTypeIcon
	{
		std::string_view subType;
		std::string_view label;
		std::optional<std::uint32_t> color;
	};

	struct ArmorIcon
	{
		std::string_view subType;
		std::string_view light;
		std::string_view heavy;
		std::string_view clothing;
		std::string_view jewelry;
	};

	constexpr std::uint32_t kWeaponColor = 0xA4A5BF;
	constexpr std::uint32_t kArmorColor = 0xEDDA87;
	constexpr std::uint32_t kLightArmorColor = 0x756000;
	constexpr std::uint32_t kHeavyArmorColor = 0x6B7585;
	constexpr std::uint32_t kAmmoColor = 0xA89E8C;
	constexpr std::uint32_t kHealthColor = 0xDB2E73;
	constexpr std::uint32_t kMagickaColor = 0x2E9FDB;
	constexpr std::uint32_t kStaminaColor = 0x51DB2E;
	constexpr std::uint32_t kFireColor = 0xC73636;
	constexpr std::uint32_t kShockColor = 0xEAAB00;
	constexpr std::uint32_t kFrostColor = 0x1FFBFF;
	constexpr std::uint32_t kLeatherColor = 0xBA8D23;

	constexpr std::array kWeaponIcons{SubTypeIcon{"Sword", "weapon_sword", kWeaponColor},
									  SubTypeIcon{"Dagger", "weapon_dagger", kWeaponColor},
									  SubTypeIcon{"WarAxe", "weapon_waraxe", kWeaponColor},
									  SubTypeIcon{"Mace", "weapon_mace", kWeaponColor},
									  SubTypeIcon{"Greatsword", "weapon_greatsword", kWeaponColor},
									  SubTypeIcon{"Battleaxe", "weapon_battleaxe", kWeaponColor},
									  SubTypeIcon{"Warhammer", "weapon_hammer", kWeaponColor},
									  SubTypeIcon{"Bow", "weapon_bow", kWeaponColor},
									  SubTypeIcon{"Crossbow", "weapon_crossbow", kWeaponColor},
									  SubTypeIcon{"Staff", "weapon_staff", kWeaponColor},
									  SubTypeIcon{"Pickaxe", "weapon_pickaxe", kWeaponColor},
									  SubTypeIcon{"WoodAxe", "weapon_woodaxe", kWeaponColor}};

	constexpr ArmorIcon kDefaultArmorIcon{{}, "default_armor", "default_armor", "default_armor", "default_armor"};

	constexpr std::array kArmorIcons{ArmorIcon{"Head", "lightarmor_head", "armor_head", "clothing_head", "default_armor"},
									 ArmorIcon{"Hair", "lightarmor_head", "armor_head", "clothing_head", "default_armor"},
									 ArmorIcon{"LongHair", "lightarmor_head", "armor_head", "clothing_head", "default_armor"},
									 ArmorIcon{"Body", "lightarmor_body", "armor_body", "clothing_body", "default_armor"},
									 ArmorIcon{"Tail", "lightarmor_body", "armor_body", "clothing_body", "default_armor"},
									 ArmorIcon{"Hands", "lightarmor_hands", "armor_hands", "clothing_hands", "default_armor"},
									 ArmorIcon{"Forearms", "lightarmor_forearms", "armor_forearms", "clothing_forearms", "default_armor"},
									 ArmorIcon{"Feet", "lightarmor_feet", "armor_feet", "clothing_feet", "default_armor"},
									 ArmorIcon{"Calves", "lightarmor_calves", "armor_calves", "clothing_calves", "default_armor"},
									 ArmorIcon{"Shield", "lightarmor_shield", "armor_shield", "clothing_shield", "default_armor"},
									 ArmorIcon{"Amulet", "armor_amulet", "armor_amulet", "default_armor", "armor_amulet"},
									 ArmorIcon{"Ring", "armor_ring", "armor_ring", "default_armor", "armor_ring"},
									 ArmorIcon{"Circlet", "armor_circlet", "armor_circlet", "default_armor", "armor_circlet"}};

	constexpr std::array kAmmoIcons{SubTypeIcon{"Bolt", "weapon_bolt", kAmmoColor}};

	constexpr std::array kPotionIcons{SubTypeIcon{"Health", "potion_health", kHealthColor},
									  SubTypeIcon{"HealRate", "potion_health", kHealthColor},
									  SubTypeIcon{"HealRateMult", "potion_health", kHealthColor},
									  SubTypeIcon{"Magicka", "potion_magic", kMagickaColor},
									  SubTypeIcon{"MagickaRate", "potion_magic", kMagickaColor},
									  SubTypeIcon{"MagickaRateMult", "potion_magic", kMagickaColor},
									  SubTypeIcon{"Stamina", "potion_stam", kStaminaColor},
									  SubTypeIcon{"StaminaRate", "potion_stam", kStaminaColor},
									  SubTypeIcon{"StaminaRateMult", "potion_stam", kStaminaColor},
									  SubTypeIcon{"FireResist", "potion_fire", kFireColor},
									  SubTypeIcon{"ElectricResist", "potion_shock", kShockColor},
									  SubTypeIcon{"FrostResist", "potion_frost", kFrostColor},
									  SubTypeIcon{"Drink", "food_wine", std::nullopt},
									  SubTypeIcon{"Food", "default_food", std::nullopt},
									  SubTypeIcon{"Poison", "potion_poison", 0xAD00B3}};

	constexpr std::array kMiscIcons{SubTypeIcon{"Gem", "misc_gem", 0xFFB0D1},
									SubTypeIcon{"DragonClaw", "misc_dragonclaw", std::nullopt},
									SubTypeIcon{"Artifact", "misc_artifact", std::nullopt},
									SubTypeIcon{"Leather", "misc_leather", kLeatherColor},
									SubTypeIcon{"LeatherStrips", "misc_strips", kLeatherColor},
									SubTypeIcon{"Hide", "misc_hide", 0xDBB36E},
									SubTypeIcon{"Remains", "misc_remains", std::nullopt},
									SubTypeIcon{"Ingot", "misc_ingot", 0x828282},
									SubTypeIcon{"ChildrensClothes", "clothing_body", kArmorColor},
									SubTypeIcon{"Firewood", "misc_wood", 0xA89E8C},
									SubTypeIcon{"Clutter", "misc_clutter", std::nullopt},
									SubTypeIcon{"Lockpick", "misc_lockpick", std::nullopt},
									SubTypeIcon{"Gold", "misc_gold", 0xCCCC33}};

	static Core::ItemIcon FindIcon(std::span<const SubTypeIcon> a_icons, std::string_view a_subType, Core::ItemIcon a_default)
	{
		const auto row = std::ranges::find(a_icons, a_subType, &SubTypeIcon::subType);
		if (row == a_icons.end())
		{
			return a_default;
		}
		return {std::string{row->label}, row->color};
	}

	static Core::ItemIcon FindArmorIcon(const Core::ItemType &a_type)
	{
		const auto row = std::ranges::find(kArmorIcons, a_type.subType, &ArmorIcon::subType);
		const auto &icon = row != kArmorIcons.end() ? *row : kDefaultArmorIcon;
		switch (a_type.weightClass)
		{
		case Core::WeightClass::kLight:
			return {std::string{icon.light}, kLightArmorColor};
		case Core::WeightClass::kHeavy:
			return {std::string{icon.heavy}, kHeavyArmorColor};
		case Core::WeightClass::kJewelry:
			return {std::string{icon.jewelry}, kArmorColor};
		default:
			return {std::string{icon.clothing}, kArmorColor};
		}
	}

	static Core::ItemIcon ScrollIcon(RE::ActorValue a_resistance)
	{
		switch (a_resistance)
		{
		case RE::ActorValue::kResistFire:
			return {"default_scroll", kFireColor};
		case RE::ActorValue::kResistShock:
			return {"default_scroll", 0xFFFF00};
		case RE::ActorValue::kResistFrost:
			return {"default_scroll", kFrostColor};
		default:
			return {"default_scroll", std::nullopt};
		}
	}

	static Core::ItemIcon DestructionIcon(RE::ActorValue a_resistance)
	{
		switch (a_resistance)
		{
		case RE::ActorValue::kResistFire:
			return {"magic_fire", kFireColor};
		case RE::ActorValue::kResistShock:
			return {"magic_shock", kShockColor};
		case RE::ActorValue::kResistFrost:
			return {"magic_frost", kFrostColor};
		default:
			return {"default_destruction", std::nullopt};
		}
	}

	static Core::ItemIcon SpellIcon(const Core::ItemType &a_type)
	{
		switch (a_type.school)
		{
		case RE::ActorValue::kAlteration:
			return {"default_alteration", std::nullopt};
		case RE::ActorValue::kConjuration:
			return {"default_conjuration", std::nullopt};
		case RE::ActorValue::kDestruction:
			return DestructionIcon(a_type.resistance);
		case RE::ActorValue::kIllusion:
			return {"default_illusion", std::nullopt};
		case RE::ActorValue::kRestoration:
			return {"default_restoration", std::nullopt};
		default:
			return {"default_power", std::nullopt};
		}
	}

	Core::ItemIcon GetSkyUIIcon(const Core::ItemType &a_type)
	{
		switch (a_type.formType)
		{
		case RE::FormType::Weapon:
			return FindIcon(kWeaponIcons, a_type.subType, {"default_weapon", kWeaponColor});
		case RE::FormType::Armor:
			return FindArmorIcon(a_type);
		case RE::FormType::Light:
			return {"misc_torch", std::nullopt};
		case RE::FormType::Ammo:
			return FindIcon(kAmmoIcons, a_type.subType, {"weapon_arrow", kAmmoColor});
		case RE::FormType::Scroll:
			return ScrollIcon(a_type.resistance);
		case RE::FormType::Spell:
			return SpellIcon(a_type);
		case RE::FormType::Shout:
			return {"default_shout", std::nullopt};
		case RE::FormType::AlchemyItem:
			return FindIcon(kPotionIcons, a_type.subType, {"default_potion", std::nullopt});
		case RE::FormType::Ingredient:
			return {"default_ingredient", std::nullopt};
		case RE::FormType::Misc:
			return FindIcon(kMiscIcons, a_type.subType, {"default_misc", std::nullopt});
		default:
			return {};
		}
	}
}
