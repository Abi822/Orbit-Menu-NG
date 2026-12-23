#pragma once

#include "Core/ItemType.h"

namespace Orbit::Core
{
	enum class SlotState
	{
		kEmpty,
		kReady,
		kEquipped,
		kMissing
	};

	enum class HeldIn
	{
		kNone,
		kLeft,
		kRight,
		kBoth
	};

	struct ItemIcon
	{
		std::string label;
		std::optional<std::uint32_t> color;
		std::string source;
		bool operator==(const ItemIcon &) const = default;
	};

	struct ItemStat
	{
		std::string label;
		std::string value;
		std::string suffix;
		bool operator==(const ItemStat &) const = default;
	};

	struct ItemDescription
	{
		std::string name;
		std::string text;
		std::vector<ItemStat> footer;
		bool operator==(const ItemDescription &) const = default;
	};

	struct SlotView
	{
		std::string title;
		std::string status;
		SlotState state = SlotState::kEmpty;
		HeldIn heldIn = HeldIn::kNone;
		RE::FormID formID = kFormIDNone;
		ItemType type;
		ItemIcon icon;
		ItemDescription description;
		bool operator==(const SlotView &) const = default;
	};
}
