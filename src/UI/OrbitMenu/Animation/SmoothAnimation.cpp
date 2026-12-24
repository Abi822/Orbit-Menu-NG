#include "UI/OrbitMenu/Animation/SmoothAnimation.h"

namespace Orbit::UI::OrbitMenu
{
	static int NextSlot(int a_from, int a_to, int a_slotCount)
	{
		const int slotsAhead = (a_to - a_from + a_slotCount) % a_slotCount;
		const int step = slotsAhead * 2 <= a_slotCount ? 1 : a_slotCount - 1;
		return (a_from + step) % a_slotCount;
	}

	void SmoothAnimation::Reset()
	{
		_growth.fill(0.0f);
		_trail.fill(0.0f);
		_lastSlot = Core::kSlotNone;
	}

	void SmoothAnimation::Move(int a_slot, int a_slotCount, float a_moveAmount, float a_frameSeconds, const Config::Settings &a_settings)
	{
		const float oneSlot = 1.0f / (a_settings.smoothAnimationSpread + 1.0f);
		GoToSlot(a_slot, a_slotCount, oneSlot);
		if (a_settings.animationSpeed > 0.0f && a_settings.smoothAnimationTime > 0.0f)
		{
			ShortenTrail(oneSlot * a_frameSeconds * a_settings.animationSpeed / a_settings.smoothAnimationTime);
		}
		else
		{
			ShortenTrail(1.0f);
		}
		for (std::size_t i = 0; i < _growth.size(); ++i)
		{
			if (static_cast<int>(i) == a_slot)
			{
				_trail[i] = 1.0f;
			}
			_growth[i] += (_trail[i] - _growth[i]) * a_moveAmount;
		}
	}

	void SmoothAnimation::GoToSlot(int a_slot, int a_slotCount, float a_oneSlot)
	{
		const bool fromSlotToSlot = _lastSlot != Core::kSlotNone && a_slot != Core::kSlotNone && std::max(_lastSlot, a_slot) < a_slotCount;
		while (_lastSlot != a_slot)
		{
			_lastSlot = fromSlotToSlot ? NextSlot(_lastSlot, a_slot, a_slotCount) : a_slot;
			ShortenTrail(a_oneSlot);
			if (_lastSlot != Core::kSlotNone)
			{
				_trail[static_cast<std::size_t>(_lastSlot)] = 1.0f;
			}
		}
	}

	void SmoothAnimation::ShortenTrail(float a_amount)
	{
		for (float &trail : _trail)
		{
			trail = std::max(0.0f, trail - a_amount);
		}
	}
}
