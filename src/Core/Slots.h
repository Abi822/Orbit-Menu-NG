#pragma once

#include <array>
#include <cstddef>

namespace Orbit::Core
{
	inline constexpr int kMaxSlots = 22;
	inline constexpr int kSlotKeyCount = 8;

	constexpr bool IsValidSlot(int a_slot)
	{
		return a_slot >= 0 && a_slot < kMaxSlots;
	}

	template <class T>
	using PerSlot = std::array<T, static_cast<std::size_t>(kMaxSlots)>;
}
