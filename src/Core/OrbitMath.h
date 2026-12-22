#pragma once

#include "Core/Slots.h"
#include <imgui.h>
#include <cmath>
#include <numbers>

namespace Orbit::Core
{
	// Works out which slot the mouse or thumb stick is pointing at, and where each slot sits around the circle.
	inline constexpr float kPi = std::numbers::pi_v<float>;
	inline constexpr float kTwoPi = 2.0f * kPi;
	inline constexpr float kRadiansPerDegree = kPi / 180.0f;

	inline float AngleFromUp(ImVec2 a_direction)
	{
		float angle = std::atan2(a_direction.x, -a_direction.y);
		if (angle < 0.0f)
		{
			angle += kTwoPi;
		}
		return angle;
	}

	inline ImVec2 DirectionFromAngle(float a_angle)
	{
		return {std::sin(a_angle), -std::cos(a_angle)};
	}

	inline float SliceAngle(int a_slotCount)
	{
		return kTwoPi / static_cast<float>(a_slotCount);
	}

	inline float SlotCenterAngle(int a_slot, int a_slotCount)
	{
		return static_cast<float>(a_slot) * SliceAngle(a_slotCount);
	}

	inline int SlotFromAngle(float a_angle, int a_slotCount)
	{
		const float slice = SliceAngle(a_slotCount);
		const int slot = static_cast<int>(std::floor((a_angle + slice * 0.5f) / slice));
		return ((slot % a_slotCount) + a_slotCount) % a_slotCount;
	}

	inline float AngularDistance(float a_lhs, float a_rhs)
	{
		const float difference = std::fmod(std::fabs(a_lhs - a_rhs), kTwoPi);
		return difference > kPi ? kTwoPi - difference : difference;
	}
}
