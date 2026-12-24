#pragma once

#include "Config/Settings.h"
#include "Core/Slots.h"
#include "UI/OrbitMenu/MenuInput.h"
#include "UI/OrbitMenu/Animation/SmoothAnimation.h"

namespace Orbit::UI::OrbitMenu
{
	struct Motion
	{
		float alpha = 1.0f;
		float scale = 1.0f;
		Core::PerSlot<float> hover{};
		float pointerAngle = 0.0f;
		bool pointerValid = false;
		int flashSlot = Core::kSlotNone;
		float flash = 0.0f;
		SmoothAnimation smoothAnimation;
		int MostHoveredSlot() const;
	};

	class Animation
	{
	public:
		bool Animate(const MenuInput &a_input, int a_highlightedSlot, int a_slotCount, const Config::Settings &a_settings);
		const Motion &GetMotion() const { return _motion; }
		bool IsVisible() const { return _visible; }

	private:
		using Clock = std::chrono::steady_clock;
		float Progress(Clock::time_point a_since, float a_seconds, float a_speed) const;
		void MoveHover(int a_slot, int a_slotCount, const Config::Settings &a_settings);
		Clock::time_point _now{};
		Clock::time_point _lastFrame{};
		Clock::time_point _openedAt{};
		Clock::time_point _closedAt{};
		float _frameSeconds = 0.0f;
		bool _visible = false;
		bool _closing = false;
		int _chosenSlot = Core::kSlotNone;
		Motion _motion;
	};
}
