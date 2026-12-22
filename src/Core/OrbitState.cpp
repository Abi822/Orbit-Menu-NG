#include "Core/OrbitState.h"

namespace Orbit::Core
{
	void OrbitState::Open(int a_slotCount)
	{
		_open = true;
		_slotCount = a_slotCount;
		_chosen = false;
		_hovered = kSlotNone;
		++_openCount;
	}

	bool OrbitState::ChangeSlotCount(int a_slotCount)
	{
		if (a_slotCount == _slotCount)
		{
			return false;
		}
		_slotCount = a_slotCount;
		if (_hovered >= _slotCount)
		{
			_hovered = kSlotNone;
		}
		return true;
	}

	bool OrbitState::Select(int a_slot)
	{
		if (!_open || a_slot < 0 || a_slot >= _slotCount)
		{
			return false;
		}
		_hovered = a_slot;
		return true;
	}

	std::optional<int> OrbitState::Choose()
	{
		if (!_open || _hovered == kSlotNone)
		{
			return std::nullopt;
		}
		_chosen = true;
		return _hovered;
	}

	std::optional<int> OrbitState::Close(bool a_chooseHovered)
	{
		if (!_open)
		{
			return std::nullopt;
		}
		const auto slot = a_chooseHovered && !_chosen ? Choose() : std::nullopt;
		_open = false;
		return slot;
	}
}
