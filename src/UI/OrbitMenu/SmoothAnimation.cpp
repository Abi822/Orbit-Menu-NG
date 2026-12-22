#include "UI/OrbitMenu/SmoothAnimation.h"
#include "Core/OrbitMath.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr float kSettled = 0.0001f;

	static float HighlightStrength(int a_slot, const Core::PerSlot<float> &a_hover)
	{
		if (a_slot != Core::kSlotNone)
		{
			return 1.0f;
		}
		float highlighted = 0.0f;
		for (const float hover : a_hover)
		{
			highlighted += hover;
		}
		return std::min(1.0f, highlighted);
	}

	void SmoothAnimation::Reset()
	{
		_growth.fill(0.0f);
		_travel = 0.0f;
		_shown = false;
	}

	void SmoothAnimation::Move(int a_slot, int a_slotCount, const Core::PerSlot<float> &a_hover, float a_moveAmount, float a_frameSeconds, const Config::Settings &a_settings)
	{
		float targetTravel = 0.0f;
		if (a_slot != Core::kSlotNone)
		{
			targetTravel = MovePosition(a_slot, a_slotCount, a_frameSeconds, a_settings);
		}
		MoveTravel(targetTravel, a_moveAmount);
		MoveGrowth(a_slotCount, HighlightStrength(a_slot, a_hover), a_moveAmount, a_settings.smoothAnimationSpread);
	}

	float SmoothAnimation::MovePosition(int a_slot, int a_slotCount, float a_frameSeconds, const Config::Settings &a_settings)
	{
		const auto slot = static_cast<float>(a_slot);
		const auto slotCount = static_cast<float>(a_slotCount);
		if (!_shown)
		{
			_position = slot;
		}
		const float distance = std::remainder(slot - _position, slotCount);
		if (a_settings.animationSpeed <= 0.0f || a_settings.smoothAnimationTime <= 0.0f || std::fabs(distance) < kSettled)
		{
			_position = slot;
			return 0.0f;
		}
		const float slotsPerSecond = 3.0f * a_settings.animationSpeed / a_settings.smoothAnimationTime;
		const float maxStep = slotsPerSecond * a_frameSeconds;
		const float step = distance * (1.0f - std::exp(-a_frameSeconds * slotsPerSecond));
		_position = std::fmod(_position + std::clamp(step, -maxStep, maxStep) + slotCount, slotCount);
		return std::min(1.0f, std::fabs(distance));
	}

	void SmoothAnimation::MoveTravel(float a_targetTravel, float a_moveAmount)
	{
		_travel += (a_targetTravel - _travel) * a_moveAmount;
		if (_travel < kSettled)
		{
			_travel = 0.0f;
		}
	}

	void SmoothAnimation::MoveGrowth(int a_slotCount, float a_strength, float a_moveAmount, float a_spread)
	{
		const float width = 1.0f + a_spread * _travel;
		_shown = false;
		for (int slot = 0; slot < Core::kMaxSlots; ++slot)
		{
			const float target = TargetGrowth(slot, a_slotCount, a_strength, width);
			float &growth = _growth[static_cast<std::size_t>(slot)];
			growth += (target - growth) * a_moveAmount;
			if (std::fabs(target - growth) < kSettled)
			{
				growth = target;
			}
			if (growth > 0.0f)
			{
				_shown = true;
			}
		}
	}

	float SmoothAnimation::TargetGrowth(int a_slot, int a_slotCount, float a_strength, float a_width) const
	{
		if (a_slot >= a_slotCount)
		{
			return 0.0f;
		}
		const float distance = std::fabs(std::remainder(static_cast<float>(a_slot) - _position, static_cast<float>(a_slotCount)));
		if (distance + kSettled >= a_width)
		{
			return 0.0f;
		}
		const float bump = std::cos(Core::kPi * distance / (2.0f * a_width));
		return a_strength * bump * bump;
	}
}
