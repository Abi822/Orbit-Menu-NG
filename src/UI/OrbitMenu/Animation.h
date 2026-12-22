#pragma once

#include "Config/Settings.h"
#include "Core/Slots.h"
#include "Input/InputManager.h"
#include "UI/OrbitMenu/SmoothAnimation.h"

namespace Orbit::UI::OrbitMenu
{
	struct MenuInput
	{
		bool open = false;
		bool justOpened = false;
		bool previewing = false;
		bool gamepad = false;
		bool assign = false;
		int hoveredSlot = Core::kSlotNone;
	};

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
		MenuInput Track(Input::OrbitSnapshot a_snapshot);
		bool Animate(int a_hoveredSlot, int a_slotCount, const Config::Settings &a_settings);
		const Motion &GetMotion() const { return _motion; }
		bool IsVisible() const { return _visible; }
		bool IsPreviewing() const { return _preview.load(); }
		void SetPreview(bool a_preview) { _preview.store(a_preview); }

	private:
		using Clock = std::chrono::steady_clock;
		float Progress(Clock::time_point a_since, float a_seconds, float a_speed) const;
		void MoveHover(int a_slot, int a_slotCount, const Config::Settings &a_settings);
		std::atomic<bool> _preview{false};
		Input::OrbitSnapshot _snapshot{};
		Clock::time_point _now{};
		Clock::time_point _lastFrame{};
		Clock::time_point _openedAt{};
		Clock::time_point _closedAt{};
		float _frameSeconds = 0.0f;
		std::uint32_t _seenOpenCount = 0;
		std::uint32_t _seenCloseCount = 0;
		bool _visible = false;
		bool _previewing = false;
		bool _previewEnded = false;
		bool _closing = false;
		bool _choseSlotOnClose = false;
		int _closingSlot = Core::kSlotNone;
		Motion _motion;
	};
}
