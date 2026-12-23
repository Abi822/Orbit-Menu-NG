#include "Integration/I4/RuleParser.h"
#include "Integration/I4/ValueNames.h"
#include <charconv>

namespace Orbit::Integration::I4
{
	static std::optional<std::uint32_t> ParseHex(std::string_view a_text)
	{
		std::string_view digits = a_text;
		if (digits.starts_with('#'))
		{
			digits.remove_prefix(1);
		}
		else if (digits.starts_with("0x") || digits.starts_with("0X"))
		{
			digits.remove_prefix(2);
		}
		std::uint32_t value = 0;
		const auto [end, error] = std::from_chars(digits.data(), digits.data() + digits.size(), value, 16);
		if (error != std::errc{} || end != digits.data() + digits.size())
		{
			logger::warn("I4 Rule Parser: '{}' is not a hex number", a_text);
			return std::nullopt;
		}
		return value;
	}

	static Value ParseColor(std::string_view a_text)
	{
		const auto color = ParseHex(a_text);
		return color ? Value{static_cast<double>(*color)} : Value{};
	}

	static double ParseFormID(const std::string &a_text)
	{
		const auto separator = a_text.find('|');
		const auto localID = separator == std::string::npos ? std::nullopt : ParseHex(std::string_view{a_text}.substr(separator + 1));
		auto *data = RE::TESDataHandler::GetSingleton();
		return localID && data ? static_cast<double>(data->LookupFormID(*localID, a_text.substr(0, separator))) : static_cast<double>(Core::kFormIDNone);
	}

	static std::optional<double> FindActorValue(const std::string &a_name)
	{
		const auto value = RE::ActorValueList::LookupActorValueByName(a_name.c_str());
		return value == RE::ActorValue::kNone ? std::nullopt : std::optional{static_cast<double>(std::to_underlying(value))};
	}

	static double PartBit(double a_slot)
	{
		const auto slot = static_cast<int>(a_slot);
		return slot >= 30 && slot <= 61 ? static_cast<double>(1u << (slot - 30)) : 0.0;
	}

	static std::optional<Value> EnumValue(std::string_view a_key, RE::FormType a_formType, const std::string &a_name)
	{
		std::optional<double> number;
		if (a_key == "weightClass")
		{
			number = ValueOf(kWeightClasses, a_name);
		}
		else if (a_key == "weaponType")
		{
			number = IndexOf(kWeaponTypes, a_name);
		}
		else if (a_key == "spellType")
		{
			number = IndexOf(kSpellTypes, a_name);
		}
		else if (a_key == "archetype")
		{
			number = IndexOf(kArchetypes, a_name);
		}
		else if (a_key == "deliveryType")
		{
			number = IndexOf(kDeliveryTypes, a_name);
		}
		else if (a_key == "castType")
		{
			number = IndexOf(kCastTypes, a_name);
		}
		else if (a_key == "actorValue" || a_key == "resistance" || a_key == "school")
		{
			number = FindActorValue(a_name);
		}
		else if (a_key == "subType" && !SubTypeNames(a_formType).empty())
		{
			number = IndexOf(SubTypeNames(a_formType), a_name);
		}
		else
		{
			return std::nullopt;
		}

		if (number)
		{
			return *number;
		}
		if (SameName(a_name, "Other"))
		{
			return Value{};
		}
		return a_name;
	}

	static Condition TextCondition(std::string_view a_key, RE::FormType a_formType, const std::string &a_text)
	{
		if (a_key == "keywords" || a_key == "effectKeywords")
		{
			return {Condition::Type::kKeyword, a_text};
		}
		if (a_key == "formType")
		{
			return {Condition::Type::kEquals, ValueOf(kFormTypes, a_text).value_or(-1.0)};
		}
		if (a_key == "formId" || a_key == "equipSlot")
		{
			return {Condition::Type::kEquals, ParseFormID(a_text)};
		}
		if (a_key == "iconColor")
		{
			return {Condition::Type::kEquals, ParseColor(a_text)};
		}
		if (const auto flag = ValueOf(FlagNames(a_key, a_formType), a_text))
		{
			return {Condition::Type::kAnyBit, *flag};
		}
		if (auto value = EnumValue(a_key, a_formType, a_text))
		{
			return {Condition::Type::kEquals, std::move(*value)};
		}
		return {Condition::Type::kEquals, a_text};
	}

	static Condition NumberCondition(std::string_view a_key, double a_number)
	{
		if (a_key == "parts")
		{
			return {Condition::Type::kAnyBit, PartBit(a_number)};
		}
		if (a_key == "mainPart")
		{
			return {Condition::Type::kMainPart, PartBit(a_number)};
		}
		return {Condition::Type::kEquals, a_number};
	}

	template <class T>
	static const T *Find(const glz::generic_sorted::object_t &a_object, std::string_view a_key)
	{
		const auto entry = a_object.find(a_key);
		return entry != a_object.end() ? entry->second.get_if<T>() : nullptr;
	}

	static void AddConditions(const glz::generic_sorted &a_value, std::string_view a_key, RE::FormType a_formType, std::vector<Condition> &a_conditions)
	{
		if (const auto *text = a_value.get_if<std::string>())
		{
			a_conditions.push_back(TextCondition(a_key, a_formType, *text));
		}
		else if (const auto *number = a_value.get_if<double>())
		{
			a_conditions.push_back(NumberCondition(a_key, *number));
		}
		else if (const auto *boolean = a_value.get_if<bool>())
		{
			a_conditions.push_back({Condition::Type::kEquals, *boolean});
		}
		else if (a_value.is_null())
		{
			a_conditions.push_back({});
		}
		else if (const auto *list = a_value.get_if<glz::generic_sorted::array_t>())
		{
			for (const auto &item : *list)
			{
				AddConditions(item, a_key, a_formType, a_conditions);
			}
		}
		else if (const auto *object = a_value.get_if<glz::generic_sorted::object_t>())
		{
			if (const auto *anyOf = Find<glz::generic_sorted::array_t>(*object, "anyOf"))
			{
				Condition any{Condition::Type::kAnyOf};
				for (const auto &item : *anyOf)
				{
					AddConditions(item, a_key, a_formType, any.parts);
				}
				a_conditions.push_back(std::move(any));
			}
			const auto *min = Find<double>(*object, "min");
			const auto *max = Find<double>(*object, "max");
			if (min || max)
			{
				Condition range{Condition::Type::kRange};
				if (min)
				{
					range.min = *min;
				}
				if (max)
				{
					range.max = *max;
				}
				a_conditions.push_back(std::move(range));
			}
		}
	}

	static std::optional<Value> AssignedValue(std::string_view a_key, RE::FormType a_formType, const glz::generic_sorted &a_data)
	{
		if (const auto *boolean = a_data.get_if<bool>())
		{
			return *boolean;
		}
		if (const auto *number = a_data.get_if<double>())
		{
			return *number;
		}
		const auto *text = a_data.get_if<std::string>();
		if (!text)
		{
			return std::nullopt;
		}
		if (a_key == "iconColor")
		{
			return ParseColor(*text);
		}
		if (a_key == "subType" || a_key == "weightClass")
		{
			if (const auto number = IndexOf(a_key == "subType" ? SubTypeNames(a_formType) : kArmorSubTypes, *text))
			{
				return *number;
			}
		}
		return *text;
	}

	static bool IconSourceExists(const std::string &a_source)
	{
		static std::map<std::string, bool, std::less<>> checked;
		if (const auto known = checked.find(a_source); known != checked.end())
		{
			return known->second;
		}
		RE::BSResourceNiBinaryStream stream{std::format("Interface/{}", a_source)};
		return checked.emplace(a_source, stream.good()).first->second;
	}

	std::optional<Rule> ParseRule(const glz::generic_sorted::object_t &a_rule)
	{
		const auto *match = Find<glz::generic_sorted::object_t>(a_rule, "match");
		const auto *assign = Find<glz::generic_sorted::object_t>(a_rule, "assign");
		if (!match || !assign)
		{
			return std::nullopt;
		}

		auto formType = RE::FormType::None;
		if (const auto *name = Find<std::string>(*match, "formType"))
		{
			if (const auto value = ValueOf(kFormTypes, *name))
			{
				formType = static_cast<RE::FormType>(static_cast<int>(*value));
			}
		}

		Rule rule;
		for (const auto &[key, value] : *match)
		{
			if (key.empty() || key.starts_with('$'))
			{
				continue;
			}
			std::vector<Condition> conditions;
			AddConditions(value, key, formType, conditions);
			if (!conditions.empty())
			{
				const bool bodyPart = key == "parts" || key == "mainPart";
				rule.match[bodyPart ? "partMask" : key] = std::move(conditions.back());
			}
		}

		for (const auto &[key, data] : *assign)
		{
			if (key.empty() || key.starts_with('$'))
			{
				continue;
			}
			if (auto value = AssignedValue(key, formType, data))
			{
				auto &values = key.starts_with("icon") ? rule.icon : rule.info;
				values[key] = std::move(*value);
			}
		}

		if (const auto source = rule.icon.find("iconSource"); source != rule.icon.end())
		{
			const auto *path = std::get_if<std::string>(&source->second);
			if (!path || !IconSourceExists(*path))
			{
				rule.icon.erase(source);
				rule.icon.erase("iconLabel");
			}
		}
		else if (rule.icon.contains("iconLabel"))
		{
			rule.icon["iconSource"] = Value{};
		}

		if (rule.match.empty() || (rule.info.empty() && rule.icon.empty()))
		{
			return std::nullopt;
		}
		return rule;
	}
}
