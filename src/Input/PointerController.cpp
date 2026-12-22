#include "Input/PointerController.h"
#include "Core/OrbitMath.h"

namespace Orbit::Input
{
	constexpr float kThumbstickDeadzone = 0.5f;
	constexpr float kStickiness = 0.07f;

	static int SlotAt(ImVec2 a_position, const Core::OrbitState &a_state)
	{
		const int slotCount = a_state.SlotCount();
		const int hoveredSlot = a_state.HoveredSlot();
		if (slotCount == Core::kNoSlots)
		{
			return hoveredSlot;
		}
		const float angle = Core::AngleFromUp(a_position);
		if (hoveredSlot != Core::kSlotNone && Core::AngularDistance(angle, Core::SlotCenterAngle(hoveredSlot, slotCount)) < Core::SliceAngle(slotCount) * 0.5f + kStickiness)
		{
			return hoveredSlot;
		}
		return Core::SlotFromAngle(angle, slotCount);
	}

	void PointerController::Open()
	{
		Center();
		_thumbstickCentered = std::hypot(_thumbstick.x, _thumbstick.y) <= kThumbstickDeadzone;
	}

	void PointerController::Center()
	{
		_pointer = {};
		_reachedSlot = false;
	}

	void PointerController::MoveMouse(ImVec2 a_move, const Config::Settings &a_settings, Core::OrbitState &a_state)
	{
		if (a_state.SlotCount() == Core::kNoSlots)
		{
			return;
		}
		const ImVec2 move = a_move * a_settings.mouseSensitivity;
		const float itemDescriptionToSlotDistance = static_cast<float>(a_settings.itemDescriptionToSlotDistance);
		if (_reachedSlot)
		{
			const float distance = std::hypot(_pointer.x, _pointer.y);
			const ImVec2 direction = _pointer / distance;
			const float outward = move.x * direction.x + move.y * direction.y;
			const float sideways = move.y * direction.x - move.x * direction.y;
			if (std::fabs(outward) <= 2.0f * std::fabs(sideways))
			{
				const float angle = Core::AngleFromUp(_pointer) + sideways / static_cast<float>(a_settings.slotToSlotDistance) * Core::SliceAngle(a_state.SlotCount());
				_pointer = Core::DirectionFromAngle(angle) * distance;
				a_state.Select(SlotAt(_pointer, a_state));
				return;
			}
			const float newDistance = std::min(distance + outward, itemDescriptionToSlotDistance);
			_pointer = direction * newDistance;
			if (newDistance > 0.0f)
			{
				return;
			}
			_reachedSlot = false;
		}
		else
		{
			_pointer += move;
		}
		if (const float distance = std::hypot(_pointer.x, _pointer.y); distance >= itemDescriptionToSlotDistance)
		{
			_pointer *= itemDescriptionToSlotDistance / distance;
			_reachedSlot = true;
			a_state.Select(SlotAt(_pointer, a_state));
		}
	}

	void PointerController::MoveThumbstick(ImVec2 a_thumbstick, Core::OrbitState &a_state)
	{
		_thumbstick = a_thumbstick;
		if (!a_state.IsOpen())
		{
			return;
		}
		const float distance = std::hypot(_thumbstick.x, _thumbstick.y);
		_thumbstickCentered = _thumbstickCentered || distance <= kThumbstickDeadzone;
		if (!_thumbstickCentered)
		{
			return;
		}
		Center();
		if (distance > kThumbstickDeadzone)
		{
			a_state.Select(SlotAt(_thumbstick, a_state));
		}
	}
}
