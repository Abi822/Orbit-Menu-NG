#include "Items/ItemDescription.h"
#include "Translation/Translation.h"

namespace Orbit::Items
{
	static std::string Upper(std::string_view a_text)
	{
		std::string text{a_text};
		std::ranges::transform(text, text.begin(), [](unsigned char a_char)
							   { return static_cast<char>(std::toupper(a_char)); });
		return text;
	}

	static std::string Rounded(float a_value)
	{
		return std::to_string(std::lround(a_value));
	}

	static std::string WithoutDecimals(float a_value)
	{
		return std::to_string(static_cast<int>(a_value));
	}

	static std::string Decimal(float a_value)
	{
		const float rounded = std::round(a_value * 10.0f) / 10.0f;
		return rounded == std::floor(rounded) ? Rounded(rounded) : std::format("{:.1f}", rounded);
	}

	static std::string PlainText(std::string_view a_text)
	{
		std::string text;
		bool inTag = false;
		for (const char character : a_text)
		{
			if (character == '<')
			{
				inTag = true;
			}
			else if (character == '>')
			{
				inTag = false;
			}
			else if (!inTag)
			{
				text += character;
			}
		}
		return text;
	}

	static std::string FormDescription(RE::TESForm &a_form)
	{
		auto *description = a_form.As<RE::TESDescription>();
		if (!description)
		{
			return {};
		}
		RE::BSString text;
		description->GetDescription(text, &a_form);
		return text.c_str() ? text.c_str() : "";
	}

	static std::string MagicDescription(RE::MagicItem *a_magic)
	{
		if (!a_magic)
		{
			return {};
		}
		if (auto text = FormDescription(*a_magic); !text.empty())
		{
			return text;
		}
		using func_t = void (*)(RE::ItemCard *, RE::MagicItem *, RE::BSString *);
		static REL::Relocation<func_t> func{RELOCATION_ID(51022, 51900)};
		RE::BSString text;
		func(nullptr, a_magic, &text);
		return PlainText(text.c_str() ? text.c_str() : "");
	}

	static std::string KnownEffects(RE::IngredientItem &a_ingredient)
	{
		std::string text;
		for (std::uint32_t i = 0; i < a_ingredient.effects.size(); ++i)
		{
			const auto *effect = a_ingredient.effects[i];
			if ((a_ingredient.gamedata.knownEffectFlags & (1u << i)) == 0 || !effect || !effect->baseEffect)
			{
				continue;
			}
			if (!text.empty())
			{
				text += ", ";
			}
			text += effect->baseEffect->GetFullName();
		}
		return text;
	}

	static std::string SpellLevel(const RE::MagicItem &a_spell)
	{
		const auto *base = CostliestEffect(a_spell);
		if (!base)
		{
			return {};
		}
		const auto skill = base->GetMinimumSkillLevel();
		if (skill >= 100)
		{
			return Translation::Translate("Master");
		}
		if (skill >= 75)
		{
			return Translation::Translate("Expert");
		}
		if (skill >= 50)
		{
			return Translation::Translate("Adept");
		}
		if (skill >= 25)
		{
			return Translation::Translate("Apprentice");
		}
		return Translation::Translate("Novice");
	}

	static std::string DamageOrArmor(RE::PlayerCharacter &a_player, RE::TESForm &a_form, ItemKind a_kind, RE::InventoryEntryData &a_entry)
	{
		switch (a_kind)
		{
		case ItemKind::kWeapon:
			return Translation::Translate("Deals {} Damage", Rounded(a_player.GetDamage(&a_entry)));
		case ItemKind::kAmmo:
			return Translation::Translate("Deals {} Damage", Decimal(a_form.As<RE::TESAmmo>()->GetRuntimeData().data.damage));
		case ItemKind::kShield:
		case ItemKind::kArmor:
		{
			const auto armor = std::lround(a_player.GetArmorValue(&a_entry));
			return armor > 0 ? Translation::Translate("Gives {} Armor", armor) : std::string{};
		}
		default:
			return {};
		}
	}

	static std::string ItemText(RE::TESForm &a_form, RE::InventoryEntryData &a_entry)
	{
		if (auto *ingredient = a_form.As<RE::IngredientItem>())
		{
			return KnownEffects(*ingredient);
		}
		if (auto *magic = a_form.As<RE::MagicItem>())
		{
			return MagicDescription(magic);
		}
		if (auto *enchantment = a_entry.GetEnchantment())
		{
			return MagicDescription(enchantment);
		}
		return FormDescription(a_form);
	}

	Core::ItemDescription DescribeItem(RE::PlayerCharacter &a_player, RE::TESForm &a_form, std::string_view a_title, ItemKind a_kind, RE::ExtraDataList *a_extraList)
	{
		Core::ItemDescription description{Upper(a_title)};
		if (a_kind == ItemKind::kSpell || a_kind == ItemKind::kPower)
		{
			auto *spell = a_form.As<RE::MagicItem>();
			description.text = MagicDescription(spell);
			if (a_kind == ItemKind::kSpell && spell)
			{
				const bool perSecond = spell->GetCastingType() == RE::MagicSystem::CastingType::kConcentration;
				description.footer.push_back({Translation::Translate("lvl"), SpellLevel(*spell)});
				description.footer.push_back({Translation::Translate("COST"), WithoutDecimals(spell->CalculateMagickaCost(&a_player)), perSecond ? Translation::Translate("per sec") : ""});
			}
			return description;
		}
		if (a_kind == ItemKind::kShout)
		{
			description.text = FormDescription(a_form);
			return description;
		}

		auto *object = a_form.As<RE::TESBoundObject>();
		if (!object)
		{
			return description;
		}
		RE::InventoryEntryData entry{object, 1};
		entry.AddExtraList(a_extraList);
		const auto damageOrArmor = DamageOrArmor(a_player, a_form, a_kind, entry);
		description.text = ItemText(a_form, entry);
		if (!damageOrArmor.empty())
		{
			description.text = description.text.empty() ? damageOrArmor : damageOrArmor + '\n' + description.text;
		}
		return description;
	}

	Core::ItemDescription DescribeMissingItem(std::string_view a_title, std::string_view a_status)
	{
		Core::ItemDescription description{Upper(a_title)};
		description.text = a_status;
		return description;
	}
}
