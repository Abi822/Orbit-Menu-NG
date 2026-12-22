#pragma once

#include "Core/Slots.h"
#include <cstdint>
#include <optional>

namespace Orbit::Core
{
	class OrbitState
	{
	public:
		void Open(int a_slotCount);
		bool ChangeSlotCount(int a_slotCount);
		bool Select(int a_slot);
		std::optional<int> Choose();
		std::optional<int> Close(bool a_chooseHovered);
		bool IsOpen() const { return _open; }
		int HoveredSlot() const { return _hovered; }
		int SlotCount() const { return _slotCount; }
		std::uint32_t OpenCount() const { return _openCount; }

	private:
		bool _open = false;
		bool _chosen = false;
		int _hovered = kSlotNone;
		int _slotCount = kNoSlots;
		std::uint32_t _openCount = 0;
	};
}
