#include "UI/OrbitMenu/Animation.h"
#include "Core/OrbitMath.h"

namespace Orbit::UI::OrbitMenu
{
	static float EaseOutCubic(float a_progress)
	{
		const float progress = std::clamp(a_progress, 0.0f, 1.0f);
		const float remaining = 1.0f - progress;
		return 1.0f - remaining * remaining * remaining;
	}

	static float AngleDelta(float a_from, float a_to)
	{
		float delta = std::fmod(a_to - a_from, Core::kTwoPi);
		if (delta > Core::kPi)
		{
			delta -= Core::kTwoPi;
		}
		else if (delta <= -Core::kPi)
		{
			delta += Core::kTwoPi;
		}
		return delta;
	}

	int Motion::MostHoveredSlot() const
	{
		return static_cast<int>(std::ranges::max_element(hover) - hover.begin());
	}

	bool Animation::Animate(const MenuInput &a_input, int a_highlightedSlot, int a_slotCount, const Config::Settings &a_settings)
	{
		_now = Clock::now();
		_frameSeconds = _lastFrame == Clock::time_point{} ? 0.0f : std::clamp(std::chrono::duration<float>(_now - _lastFrame).count(), 0.0f, 0.1f);
		_lastFrame = _now;
		if (a_input.justOpened)
		{
			_openedAt = _now;
			_closing = false;
			_motion.hover.fill(0.0f);
			_motion.pointerValid = false;
			_motion.smoothAnimation.Reset();
		}
		if (a_input.justClosed && _visible)
		{
			_closing = true;
			_closedAt = _now;
			_chosenSlot = a_input.choseSlotOnClose ? a_input.hoveredSlot : Core::kSlotNone;
		}

		float closeProgress = 0.0f;
		if (a_input.open)
		{
			const float openProgress = EaseOutCubic(Progress(_openedAt, a_settings.openingTime, a_settings.animationSpeed));
			_motion.alpha = openProgress;
			_motion.scale = std::lerp(a_settings.menuSizeWhenOpening, 1.0f, openProgress);
		}
		else if (_closing)
		{
			closeProgress = Progress(_closedAt, a_settings.closingTime, a_settings.animationSpeed);
			if (closeProgress >= 1.0f)
			{
				_closing = false;
				_visible = false;
				return false;
			}
			_motion.alpha = 1.0f - closeProgress * closeProgress;
			_motion.scale = std::lerp(1.0f, a_settings.menuSizeWhenClosing, closeProgress);
		}
		else
		{
			_visible = false;
			return false;
		}
		_visible = true;

		_motion.flashSlot = _closing ? _chosenSlot : Core::kSlotNone;
		_motion.flash = _motion.flashSlot != Core::kSlotNone ? 1.0f - closeProgress : 0.0f;
		MoveHover(a_input.open ? a_highlightedSlot : _motion.flashSlot, a_slotCount, a_settings);
		return true;
	}

	float Animation::Progress(Clock::time_point a_since, float a_seconds, float a_speed) const
	{
		return a_speed > 0.0f && a_seconds > 0.0f ? std::chrono::duration<float>(_now - a_since).count() * a_speed / a_seconds : 1.0f;
	}

	void Animation::MoveHover(int a_slot, int a_slotCount, const Config::Settings &a_settings)
	{
		const float moveAmount = a_settings.animationSpeed > 0.0f ? 1.0f - std::exp(-_frameSeconds * a_settings.highlightSpeed * a_settings.animationSpeed) : 1.0f;
		for (std::size_t i = 0; i < _motion.hover.size(); ++i)
		{
			const float targetHover = static_cast<int>(i) == a_slot ? 1.0f : 0.0f;
			_motion.hover[i] += (targetHover - _motion.hover[i]) * moveAmount;
		}
		if (a_slot != Core::kSlotNone)
		{
			const float targetAngle = Core::SlotCenterAngle(a_slot, a_slotCount);
			_motion.pointerAngle = _motion.pointerValid ? _motion.pointerAngle + AngleDelta(_motion.pointerAngle, targetAngle) * moveAmount : targetAngle;
			_motion.pointerValid = true;
		}
		if (a_settings.enableSmoothAnimation)
		{
			_motion.smoothAnimation.Move(a_slot, a_slotCount, _motion.hover, moveAmount, _frameSeconds, a_settings);
		}
	}
}
