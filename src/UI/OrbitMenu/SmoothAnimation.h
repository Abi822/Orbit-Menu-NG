#pragma once

#include "Config/Settings.h"
#include "Core/Slots.h"

namespace Orbit::UI::OrbitMenu
{
	class SmoothAnimation
	{
	public:
		void Reset();
		void Move(int a_slot, int a_slotCount, float a_moveAmount, float a_frameSeconds, const Config::Settings &a_settings);
		float Growth(int a_slot) const { return _growth[static_cast<std::size_t>(a_slot)]; }

	private:
		void GoToSlot(int a_slot, int a_slotCount, float a_oneSlot);
		void ShortenTrail(float a_amount);
		Core::PerSlot<float> _growth{};
		Core::PerSlot<float> _trail{};
		int _lastSlot = Core::kSlotNone;
	};
}
