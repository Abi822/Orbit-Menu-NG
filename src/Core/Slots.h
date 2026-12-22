#pragma once

#include <array>
#include <cstddef>

namespace Orbit::Core
{
	inline constexpr int kSlotNone = -1;
	inline constexpr int kNoSlots = 0;
	inline constexpr int kMaxSlots = 22;

	constexpr bool IsValidSlot(int a_slot)
	{
		return a_slot >= 0 && a_slot < kMaxSlots;
	}

	template <class T>
	using PerSlot = std::array<T, static_cast<std::size_t>(kMaxSlots)>;
}
