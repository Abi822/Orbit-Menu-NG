#include "Items/ItemTypeIcons.h"
#include "Items/ItemKind.h"
#include <bit>
#include <span>

namespace Orbit::Items::Icons
{
	namespace
	{
		using Slot = RE::BGSBipedObjectForm::BipedObjectSlot;

		struct MiscItem
		{
			RE::FormID baseId;
			std::string_view subType;
		};

		struct MiscKeyword
		{
			std::string_view keyword;
			std::string_view subType;
		};

		struct SubTypeIcon
		{
			std::string_view subType;
			SkyUIIcon icon;
		};

		struct ArmorIcon
		{
			std::string_view subType;
			std::string_view light;
			std::string_view heavy;
			std::string_view clothing;
			std::string_view jewelry;
		};

		constexpr std::array kPickaxes{0x0E3C16u, 0x06A707u, 0x1019D4u};
		constexpr std::array kWoodAxes{0x02F2F4u, 0x0AE086u};
		constexpr std::array<std::string_view, 9> kWeaponKeywords{"WeapTypeSword", "WeapTypeDagger", "WeapTypeWarAxe", "WeapTypeMace", "WeapTypeGreatsword",
																  "WeapTypeBattleaxe", "WeapTypeWarhammer", "WeapTypeBow", "WeapTypeStaff"};
		constexpr RE::FormID kWeddingWreath = 0x08895A;
		constexpr RE::FormID kVampireLordArmor = 0x011A84;
		constexpr RE::FormID kPotionUseSound = 0x000B6435;
		constexpr std::uint32_t kWeaponColor = 0xA4A5BF;
		constexpr std::uint32_t kArmorColor = 0xEDDA87;
		constexpr std::uint32_t kLightArmorColor = 0x756000;
		constexpr std::uint32_t kHeavyArmorColor = 0x6B7585;
		constexpr std::uint32_t kAmmoColor = 0xA89E8C;
		constexpr std::uint32_t kHealthColor = 0xDB2E73;
		constexpr std::uint32_t kMagickaColor = 0x2E9FDB;
		constexpr std::uint32_t kStaminaColor = 0x51DB2E;
		constexpr std::uint32_t kLeatherColor = 0xBA8D23;
		constexpr std::array kPartOrder{Slot::kBody, Slot::kHair, Slot::kHands, Slot::kForearms, Slot::kFeet, Slot::kCalves, Slot::kShield,
										Slot::kAmulet, Slot::kRing, Slot::kLongHair, Slot::kEars, Slot::kHead, Slot::kCirclet, Slot::kTail};

		constexpr std::array kMiscItems{MiscItem{0x06851E, "Gem"},
										MiscItem{0x04B56C, "DragonClaw"},
										MiscItem{0x0AB7BB, "DragonClaw"},
										MiscItem{0x07C260, "DragonClaw"},
										MiscItem{0x05AF48, "DragonClaw"},
										MiscItem{0x0ED417, "DragonClaw"},
										MiscItem{0x0AB375, "DragonClaw"},
										MiscItem{0x08CDFA, "DragonClaw"},
										MiscItem{0x0B634C, "DragonClaw"},
										MiscItem{0x0999E7, "DragonClaw"},
										MiscItem{0x0663D7, "DragonClaw"},
										MiscItem{0x039647, "DragonClaw"},
										MiscItem{0x00000A, "Lockpick"},
										MiscItem{0x00000F, "Gold"},
										MiscItem{0x0DB5D2, "Leather"},
										MiscItem{0x0800E4, "LeatherStrips"}};

		constexpr std::array kMiscKeywords{MiscKeyword{"BYOHAdoptionClothesKeyword", "ChildrensClothes"},
										   MiscKeyword{"BYOHAdoptionToyKeyword", "Toy"},
										   MiscKeyword{"BYOHHouseCraftingCategoryWeaponRacks", "HousePart"},
										   MiscKeyword{"BYOHHouseCraftingCategoryShelf", "HousePart"},
										   MiscKeyword{"BYOHHouseCraftingCategoryFurniture", "HousePart"},
										   MiscKeyword{"BYOHHouseCraftingCategoryExterior", "HousePart"},
										   MiscKeyword{"BYOHHouseCraftingCategoryContainers", "HousePart"},
										   MiscKeyword{"BYOHHouseCraftingCategoryBuilding", "HousePart"},
										   MiscKeyword{"BYOHHouseCraftingCategorySmithing", "HousePart"},
										   MiscKeyword{"VendorItemDaedricArtifact", "Artifact"},
										   MiscKeyword{"VendorItemGem", "Gem"},
										   MiscKeyword{"VendorItemAnimalHide", "Hide"},
										   MiscKeyword{"VendorItemTool", "Tool"},
										   MiscKeyword{"VendorItemAnimalPart", "Remains"},
										   MiscKeyword{"VendorItemOreIngot", "Ingot"},
										   MiscKeyword{"VendorItemClutter", "Clutter"},
										   MiscKeyword{"VendorItemFirewood", "Firewood"}};

		constexpr std::array kWeaponIcons{SubTypeIcon{"Sword", {"weapon_sword", kWeaponColor}},
										  SubTypeIcon{"Dagger", {"weapon_dagger", kWeaponColor}},
										  SubTypeIcon{"WarAxe", {"weapon_waraxe", kWeaponColor}},
										  SubTypeIcon{"Mace", {"weapon_mace", kWeaponColor}},
										  SubTypeIcon{"Greatsword", {"weapon_greatsword", kWeaponColor}},
										  SubTypeIcon{"Battleaxe", {"weapon_battleaxe", kWeaponColor}},
										  SubTypeIcon{"Warhammer", {"weapon_hammer", kWeaponColor}},
										  SubTypeIcon{"Bow", {"weapon_bow", kWeaponColor}},
										  SubTypeIcon{"Crossbow", {"weapon_crossbow", kWeaponColor}},
										  SubTypeIcon{"Staff", {"weapon_staff", kWeaponColor}},
										  SubTypeIcon{"Pickaxe", {"weapon_pickaxe", kWeaponColor}},
										  SubTypeIcon{"WoodAxe", {"weapon_woodaxe", kWeaponColor}}};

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

		constexpr std::array kAmmoIcons{SubTypeIcon{"Bolt", {"weapon_bolt", kAmmoColor}}};

		constexpr std::array kPotionIcons{SubTypeIcon{"Health", {"potion_health", kHealthColor}},
										  SubTypeIcon{"HealRate", {"potion_health", kHealthColor}},
										  SubTypeIcon{"HealRateMult", {"potion_health", kHealthColor}},
										  SubTypeIcon{"Magicka", {"potion_magic", kMagickaColor}},
										  SubTypeIcon{"MagickaRate", {"potion_magic", kMagickaColor}},
										  SubTypeIcon{"MagickaRateMult", {"potion_magic", kMagickaColor}},
										  SubTypeIcon{"Stamina", {"potion_stam", kStaminaColor}},
										  SubTypeIcon{"StaminaRate", {"potion_stam", kStaminaColor}},
										  SubTypeIcon{"StaminaRateMult", {"potion_stam", kStaminaColor}},
										  SubTypeIcon{"FireResist", {"potion_fire", 0xC73636}},
										  SubTypeIcon{"ElectricResist", {"potion_shock", 0xEAAB00}},
										  SubTypeIcon{"FrostResist", {"potion_frost", 0x1FFBFF}},
										  SubTypeIcon{"Drink", {"food_wine", std::nullopt}},
										  SubTypeIcon{"Food", {"default_food", std::nullopt}},
										  SubTypeIcon{"Poison", {"potion_poison", 0xAD00B3}}};

		constexpr std::array kMiscIcons{SubTypeIcon{"Gem", {"misc_gem", 0xFFB0D1}},
										SubTypeIcon{"DragonClaw", {"misc_dragonclaw", std::nullopt}},
										SubTypeIcon{"Artifact", {"misc_artifact", std::nullopt}},
										SubTypeIcon{"Leather", {"misc_leather", kLeatherColor}},
										SubTypeIcon{"LeatherStrips", {"misc_strips", kLeatherColor}},
										SubTypeIcon{"Hide", {"misc_hide", 0xDBB36E}},
										SubTypeIcon{"Remains", {"misc_remains", std::nullopt}},
										SubTypeIcon{"Ingot", {"misc_ingot", 0x828282}},
										SubTypeIcon{"ChildrensClothes", {"clothing_body", kArmorColor}},
										SubTypeIcon{"Firewood", {"misc_wood", 0xA89E8C}},
										SubTypeIcon{"Clutter", {"misc_clutter", std::nullopt}},
										SubTypeIcon{"Lockpick", {"misc_lockpick", std::nullopt}},
										SubTypeIcon{"Gold", {"misc_gold", 0xCCCC33}}};

		RE::FormID BaseId(const RE::TESForm &a_form)
		{
			return a_form.GetFormID() & 0x00FFFFFF;
		}

		std::string_view WeaponSubType(const RE::TESObjectWEAP &a_weapon)
		{
			const auto base = BaseId(a_weapon);
			if (std::ranges::find(kPickaxes, base) != kPickaxes.end())
			{
				return "Pickaxe";
			}
			if (std::ranges::find(kWoodAxes, base) != kWoodAxes.end())
			{
				return "WoodAxe";
			}

			switch (a_weapon.GetWeaponType())
			{
			case RE::WEAPON_TYPE::kOneHandSword:
				return "Sword";
			case RE::WEAPON_TYPE::kOneHandDagger:
				return "Dagger";
			case RE::WEAPON_TYPE::kOneHandAxe:
				return "WarAxe";
			case RE::WEAPON_TYPE::kOneHandMace:
				return "Mace";
			case RE::WEAPON_TYPE::kTwoHandSword:
				return "Greatsword";
			case RE::WEAPON_TYPE::kTwoHandAxe:
				return a_weapon.HasKeywordString("WeapTypeWarhammer") ? "Warhammer" : "Battleaxe";
			case RE::WEAPON_TYPE::kBow:
				return "Bow";
			case RE::WEAPON_TYPE::kStaff:
				return "Staff";
			case RE::WEAPON_TYPE::kCrossbow:
				return "Crossbow";
			default:
				return "Melee";
			}
		}

		Slot ArmorBodyPart(const RE::TESObjectARMO &a_armor)
		{
			if (BaseId(a_armor) == kVampireLordArmor)
			{
				return Slot::kBody;
			}
			return static_cast<Slot>(BodyPartFromMask(a_armor.GetSlotMask().underlying()));
		}

		std::string_view ArmorSubType(Slot a_part)
		{
			switch (a_part)
			{
			case Slot::kHead:
				return "Head";
			case Slot::kHair:
				return "Hair";
			case Slot::kLongHair:
				return "LongHair";
			case Slot::kBody:
				return "Body";
			case Slot::kForearms:
				return "Forearms";
			case Slot::kHands:
				return "Hands";
			case Slot::kShield:
				return "Shield";
			case Slot::kCalves:
				return "Calves";
			case Slot::kFeet:
				return "Feet";
			case Slot::kCirclet:
				return "Circlet";
			case Slot::kAmulet:
				return "Amulet";
			case Slot::kEars:
				return "Ears";
			case Slot::kRing:
				return "Ring";
			case Slot::kTail:
				return "Tail";
			default:
				return {};
			}
		}

		Core::WeightClass WeightClassOf(const RE::TESObjectARMO &a_armor, Slot a_part)
		{
			if (BaseId(a_armor) == kWeddingWreath)
			{
				return Core::WeightClass::kJewelry;
			}
			if (a_armor.IsLightArmor())
			{
				return Core::WeightClass::kLight;
			}
			if (a_armor.IsHeavyArmor())
			{
				return Core::WeightClass::kHeavy;
			}
			if (a_armor.HasKeywordString("VendorItemClothing"))
			{
				return Core::WeightClass::kClothing;
			}
			if (a_armor.HasKeywordString("VendorItemJewelry"))
			{
				return Core::WeightClass::kJewelry;
			}
			switch (a_part)
			{
			case Slot::kAmulet:
			case Slot::kRing:
			case Slot::kCirclet:
			case Slot::kEars:
				return Core::WeightClass::kJewelry;
			default:
				return ArmorSubType(a_part).empty() ? Core::WeightClass::kNone : Core::WeightClass::kClothing;
			}
		}

		std::string_view PotionSubType(const RE::AlchemyItem &a_potion)
		{
			if (a_potion.data.flags.any(RE::AlchemyItem::AlchemyFlag::kFoodItem))
			{
				const auto *sound = a_potion.data.consumptionSound;
				return sound && sound->GetFormID() == kPotionUseSound ? "Drink" : "Food";
			}
			if (a_potion.data.flags.any(RE::AlchemyItem::AlchemyFlag::kPoison))
			{
				return "Poison";
			}
			const auto *effect = CostliestEffect(a_potion);
			switch (effect ? effect->data.primaryAV : RE::ActorValue::kNone)
			{
			case RE::ActorValue::kHealth:
				return "Health";
			case RE::ActorValue::kHealRate:
				return "HealRate";
			case RE::ActorValue::kHealRateMult:
				return "HealRateMult";
			case RE::ActorValue::kMagicka:
				return "Magicka";
			case RE::ActorValue::kMagickaRate:
				return "MagickaRate";
			case RE::ActorValue::kMagickaRateMult:
				return "MagickaRateMult";
			case RE::ActorValue::kStamina:
				return "Stamina";
			case RE::ActorValue::kStaminaRate:
				return "StaminaRate";
			case RE::ActorValue::kStaminaRateMult:
				return "StaminaRateMult";
			case RE::ActorValue::kResistFire:
				return "FireResist";
			case RE::ActorValue::kResistShock:
				return "ElectricResist";
			case RE::ActorValue::kResistFrost:
				return "FrostResist";
			default:
				return "Potion";
			}
		}

		std::string_view MiscSubType(const RE::TESObjectMISC &a_misc)
		{
			const auto item = std::ranges::find(kMiscItems, BaseId(a_misc), &MiscItem::baseId);
			if (item != kMiscItems.end())
			{
				return item->subType;
			}
			const auto keyword = std::ranges::find_if(kMiscKeywords, [&a_misc](const MiscKeyword &a_row)
													  { return a_misc.HasKeywordString(a_row.keyword); });
			return keyword != kMiscKeywords.end() ? keyword->subType : std::string_view{};
		}

		SkyUIIcon IconOf(std::span<const SubTypeIcon> a_icons, std::string_view a_subType, SkyUIIcon a_default)
		{
			const auto row = std::ranges::find(a_icons, a_subType, &SubTypeIcon::subType);
			return row != a_icons.end() ? row->icon : a_default;
		}

		SkyUIIcon ArmorIconOf(const Core::ItemType &a_type)
		{
			const auto row = std::ranges::find(kArmorIcons, a_type.subType, &ArmorIcon::subType);
			const auto &icon = row != kArmorIcons.end() ? *row : kDefaultArmorIcon;
			switch (a_type.weightClass)
			{
			case Core::WeightClass::kLight:
				return {icon.light, kLightArmorColor};
			case Core::WeightClass::kHeavy:
				return {icon.heavy, kHeavyArmorColor};
			case Core::WeightClass::kJewelry:
				return {icon.jewelry, kArmorColor};
			default:
				return {icon.clothing, kArmorColor};
			}
		}

		SkyUIIcon ScrollIcon(RE::ActorValue a_resistance)
		{
			switch (a_resistance)
			{
			case RE::ActorValue::kResistFire:
				return {"default_scroll", 0xC73636};
			case RE::ActorValue::kResistShock:
				return {"default_scroll", 0xFFFF00};
			case RE::ActorValue::kResistFrost:
				return {"default_scroll", 0x1FFBFF};
			default:
				return {"default_scroll", std::nullopt};
			}
		}

		SkyUIIcon DestructionIcon(RE::ActorValue a_resistance)
		{
			switch (a_resistance)
			{
			case RE::ActorValue::kResistFire:
				return {"magic_fire", 0xC73636};
			case RE::ActorValue::kResistShock:
				return {"magic_shock", 0xEAAB00};
			case RE::ActorValue::kResistFrost:
				return {"magic_frost", 0x1FFBFF};
			default:
				return {"default_destruction", std::nullopt};
			}
		}

		SkyUIIcon SpellIcon(const Core::ItemType &a_type)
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

		bool HasCustomType(const RE::TESObjectWEAP &a_weapon)
		{
			for (const auto *keyword : a_weapon.GetKeywords())
			{
				if (!keyword)
				{
					continue;
				}
				const std::string_view name = keyword->formEditorID;
				if (name.starts_with("WeapType") && std::ranges::find(kWeaponKeywords, name) == kWeaponKeywords.end())
				{
					return true;
				}
			}
			return false;
		}
	}

	Core::ItemType ItemTypeOf(const RE::TESForm &a_form)
	{
		Core::ItemType type{.formType = a_form.GetFormType()};
		switch (type.formType)
		{
		case RE::FormType::Weapon:
		{
			const auto &weapon = *a_form.As<RE::TESObjectWEAP>();
			type.subType = WeaponSubType(weapon);
			type.customType = HasCustomType(weapon);
			break;
		}
		case RE::FormType::Armor:
		{
			const auto &armor = *a_form.As<RE::TESObjectARMO>();
			const auto part = ArmorBodyPart(armor);
			type.subType = ArmorSubType(part);
			type.weightClass = WeightClassOf(armor, part);
			break;
		}
		case RE::FormType::Ammo:
			type.subType = a_form.As<RE::TESAmmo>()->GetRuntimeData().data.flags.none(RE::AMMO_DATA::Flag::kNonBolt) ? "Bolt" : "Arrow";
			break;
		case RE::FormType::Spell:
			type.subType = GetItemKind(&a_form) == ItemKind::kPower ? "Power" : "";
			break;
		case RE::FormType::AlchemyItem:
			type.subType = PotionSubType(*a_form.As<RE::AlchemyItem>());
			break;
		case RE::FormType::Misc:
			type.subType = MiscSubType(*a_form.As<RE::TESObjectMISC>());
			break;
		default:
			break;
		}
		const auto *magic = a_form.As<RE::MagicItem>();
		if (const auto *effect = magic ? CostliestEffect(*magic) : nullptr)
		{
			type.school = effect->data.associatedSkill;
			type.resistance = effect->data.resistVariable;
			type.actorValue = effect->data.primaryAV;
		}
		return type;
	}

	SkyUIIcon SkyUIIconFor(const Core::ItemType &a_type)
	{
		switch (a_type.formType)
		{
		case RE::FormType::Weapon:
			return IconOf(kWeaponIcons, a_type.subType, {"default_weapon", kWeaponColor});
		case RE::FormType::Armor:
			return ArmorIconOf(a_type);
		case RE::FormType::Light:
			return {"misc_torch", std::nullopt};
		case RE::FormType::Ammo:
			return IconOf(kAmmoIcons, a_type.subType, {"weapon_arrow", kAmmoColor});
		case RE::FormType::Scroll:
			return ScrollIcon(a_type.resistance);
		case RE::FormType::Spell:
			return SpellIcon(a_type);
		case RE::FormType::Shout:
			return {"default_shout", std::nullopt};
		case RE::FormType::AlchemyItem:
			return IconOf(kPotionIcons, a_type.subType, {"default_potion", std::nullopt});
		case RE::FormType::Ingredient:
			return {"default_ingredient", std::nullopt};
		case RE::FormType::Misc:
			return IconOf(kMiscIcons, a_type.subType, {"default_misc", std::nullopt});
		default:
			return {};
		}
	}

	std::uint32_t BodyPartFromMask(std::uint32_t a_slotMask)
	{
		for (const auto part : kPartOrder)
		{
			const auto bit = static_cast<std::uint32_t>(part);
			if ((a_slotMask & bit) != 0)
			{
				return bit;
			}
		}
		return a_slotMask == 0 ? 0 : 1u << std::countr_zero(a_slotMask);
	}
}
