#include "Items/ItemType.h"
#include "Items/ItemKind.h"
#include <bit>

namespace Orbit::Items
{
	using Slot = RE::BGSBipedObjectForm::BipedObjectSlot;

	struct MiscItem
	{
		RE::FormID baseID;
		std::string_view subType;
	};

	struct MiscKeyword
	{
		std::string_view keyword;
		std::string_view subType;
	};

	constexpr std::array kPickaxes{0x0E3C16u, 0x06A707u, 0x1019D4u};
	constexpr std::array kWoodAxes{0x02F2F4u, 0x0AE086u};
	constexpr auto kWeaponKeywords = std::to_array<std::string_view>({"WeapTypeSword", "WeapTypeDagger", "WeapTypeWarAxe", "WeapTypeMace", "WeapTypeGreatsword",
																	  "WeapTypeBattleaxe", "WeapTypeWarhammer", "WeapTypeBow", "WeapTypeStaff"});
	constexpr RE::FormID kWeddingWreath = 0x08895A;
	constexpr RE::FormID kVampireLordArmor = 0x011A84;
	constexpr RE::FormID kPotionUseSound = 0x000B6435;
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

	static RE::FormID BaseID(const RE::TESForm &a_form)
	{
		return a_form.GetFormID() & 0x00FFFFFF;
	}

	static std::string_view WeaponSubType(const RE::TESObjectWEAP &a_weapon)
	{
		const auto baseID = BaseID(a_weapon);
		if (std::ranges::find(kPickaxes, baseID) != kPickaxes.end())
		{
			return "Pickaxe";
		}
		if (std::ranges::find(kWoodAxes, baseID) != kWoodAxes.end())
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

	static Slot ArmorBodyPart(const RE::TESObjectARMO &a_armor)
	{
		if (BaseID(a_armor) == kVampireLordArmor)
		{
			return Slot::kBody;
		}
		return static_cast<Slot>(BodyPartFromMask(a_armor.GetSlotMask().underlying()));
	}

	static std::string_view ArmorSubType(Slot a_part)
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

	static Core::WeightClass ArmorWeightClass(const RE::TESObjectARMO &a_armor, Slot a_part)
	{
		if (BaseID(a_armor) == kWeddingWreath)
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

	static std::string_view PotionSubType(const RE::AlchemyItem &a_potion)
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

	static std::string_view MiscSubType(const RE::TESObjectMISC &a_misc)
	{
		const auto item = std::ranges::find(kMiscItems, BaseID(a_misc), &MiscItem::baseID);
		if (item != kMiscItems.end())
		{
			return item->subType;
		}
		const auto keyword = std::ranges::find_if(kMiscKeywords, [&a_misc](const MiscKeyword &a_row)
												  { return a_misc.HasKeywordString(a_row.keyword); });
		return keyword != kMiscKeywords.end() ? keyword->subType : std::string_view{};
	}

	static bool HasCustomType(const RE::TESObjectWEAP &a_weapon)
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

	Core::ItemType GetItemType(const RE::TESForm &a_form)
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
			type.weightClass = ArmorWeightClass(armor, part);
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
