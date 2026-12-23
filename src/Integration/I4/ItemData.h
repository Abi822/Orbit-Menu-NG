#pragma once

#include "Core/ItemType.h"
#include <map>
#include <variant>

namespace Orbit::Integration::I4
{
	using Keywords = std::vector<std::string_view>;
	using Value = std::variant<std::monostate, double, bool, std::string, Keywords>;
	using Values = std::map<std::string, Value, std::less<>>;
	Values GetItemData(const RE::TESForm &a_form, const RE::ExtraDataList *a_extraList, const Core::ItemType &a_type, bool a_equipped);
	Core::ItemType ReadItemType(const Values &a_itemData, Core::ItemType a_type);
}
