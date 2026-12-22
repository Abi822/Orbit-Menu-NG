#pragma once

#include <string_view>

namespace Orbit::Core
{
	inline constexpr RE::FormID kFormIDNone = 0;

	enum class WeightClass
	{
		kLight,
		kHeavy,
		kNone,
		kClothing,
		kJewelry
	};

	struct ItemType
	{
		RE::FormType formType = RE::FormType::None;
		std::string_view subType;
		bool customType = false;
		WeightClass weightClass = WeightClass::kNone;
		RE::ActorValue school = RE::ActorValue::kNone;
		RE::ActorValue resistance = RE::ActorValue::kNone;
		RE::ActorValue actorValue = RE::ActorValue::kNone;
		bool operator==(const ItemType &) const = default;
	};
}
