#include "Core/OrbitState.h"

namespace Orbit::Core
{
	void OrbitState::Open(int a_slots)
	{
		_open = true;
		_slots = a_slots;
		_chosen = false;
		_pointer = {};
		_hovered = -1;
		++_openCount;
	}

	void OrbitState::ChangeSlots(int a_slots)
	{
		if (a_slots == _slots)
		{
			return;
		}
		_slots = a_slots;
		_pointer = {};
		if (_hovered >= _slots)
		{
			_hovered = -1;
		}
	}

	void OrbitState::AddPointerDelta(ImVec2 a_delta, const PointerLimits &a_limits)
	{
		if (!_open)
		{
			return;
		}

		_pointer += a_delta;
		if (const float length = std::hypot(_pointer.x, _pointer.y); length > a_limits.maxDistance)
		{
			_pointer *= a_limits.maxDistance / length;
		}
		UpdateHover(a_limits);
	}

	void OrbitState::SetPointer(ImVec2 a_position, const PointerLimits &a_limits)
	{
		if (!_open)
		{
			return;
		}
		_pointer = a_position;
		UpdateHover(a_limits);
	}

	void OrbitState::Select(int a_slot)
	{
		if (!_open || a_slot < 0 || a_slot >= _slots)
		{
			return;
		}
		_hovered = a_slot;
		_pointer = {};
	}

	void OrbitState::UpdateHover(const PointerLimits &a_limits)
	{
		if (_slots == 0 || std::hypot(_pointer.x, _pointer.y) <= a_limits.deadzone)
		{
			return;
		}

		const float angle = AngleFromUp(_pointer);
		const int newSlot = SlotFromAngle(angle, _slots);
		if (newSlot == _hovered)
		{
			return;
		}

		if (_hovered >= 0)
		{
			const float angleFromHovered = AngularDistance(angle, SlotCenterAngle(_hovered, _slots));
			if (angleFromHovered < SliceAngle(_slots) * 0.5f + a_limits.stickiness)
			{
				return;
			}
		}

		_hovered = newSlot;
	}

	std::optional<int> OrbitState::Choose()
	{
		if (!_open || _hovered < 0)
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
		_pointer = {};
		return slot;
	}
}
