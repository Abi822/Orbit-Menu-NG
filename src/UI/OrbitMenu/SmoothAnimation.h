#pragma once

#include "Config/Settings.h"
#include "Core/Slots.h"

namespace Orbit::UI::OrbitMenu
{
	class SmoothAnimation
	{
	public:
		void Reset();
		void Move(int a_slot, int a_slotCount, const Core::PerSlot<float> &a_hover, float a_moveAmount, float a_frameSeconds, const Config::Settings &a_settings);
		float Growth(int a_slot) const { return _growth[static_cast<std::size_t>(a_slot)]; }

	private:
		float MovePosition(int a_slot, int a_slotCount, float a_frameSeconds, const Config::Settings &a_settings);
		void MoveGrowth(int a_slotCount, float a_hoverAmount, float a_moveAmount);
		float TargetGrowth(int a_slot, int a_slotCount, float a_hoverAmount) const;
		Core::PerSlot<float> _growth{};
		float _position = 0.0f;
		float _width = 1.0f;
		bool _shown = false;
	};
}
