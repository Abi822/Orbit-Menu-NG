#include "Game/SlowMotion.h"
#include "Config/Settings.h"

namespace Orbit::Game
{
	constexpr float kChangeTolerance = 1e-4f;
	constexpr float kMinSpeed = 1e-6f;

	SlowMotion &SlowMotion::Get()
	{
		static SlowMotion instance;
		return instance;
	}

	void SlowMotion::Update(bool a_menuOpen)
	{
		if (a_menuOpen != _menuOpen)
		{
			_menuOpen = a_menuOpen;
			const auto settings = Config::SettingsStore::Get().Snapshot();
			if (a_menuOpen && settings.enableSlowMotion)
			{
				FadeTo(settings.slowMotionTimeSpeed, settings.slowMotionFadeIn);
			}
			else if (!a_menuOpen && _active)
			{
				FadeTo(1.0f, settings.slowMotionFadeOut);
			}
		}
		if (!_fading)
		{
			return;
		}
		const float progress = FadeProgress();
		if (progress >= 1.0f)
		{
			Apply(_fadeTo);
			_fading = false;
			_active = _timeSpeed < 1.0f;
			return;
		}
		const float smoothProgress = progress * progress * (3.0f - 2.0f * progress);
		Apply(_fadeFrom * std::pow(_fadeTo / _fadeFrom, smoothProgress));
	}

	void SlowMotion::Reset()
	{
		if (_active)
		{
			Apply(1.0f);
		}
		_menuOpen = false;
		_active = false;
		_fading = false;
	}

	void SlowMotion::FadeTo(float a_timeSpeed, float a_seconds)
	{
		if (!_active)
		{
			_baseSpeed = RE::BSTimer::QGlobalTimeMultiplierTarget();
			_lastSpeed = _baseSpeed;
			_maxBaseSpeed = std::max(1.0f, _baseSpeed);
			_timeSpeed = 1.0f;
			_active = true;
		}
		_fadeFrom = _timeSpeed;
		_fadeTo = a_timeSpeed;
		_fadeSeconds = a_seconds;
		_fadeStart = Clock::now();
		_fading = true;
	}

	void SlowMotion::Apply(float a_timeSpeed)
	{
		auto *timer = RE::BSTimer::GetSingleton();
		if (!timer)
		{
			return;
		}
		if (const float current = RE::BSTimer::QGlobalTimeMultiplierTarget(); std::abs(current - _lastSpeed) > kChangeTolerance * _lastSpeed)
		{
			_baseSpeed = std::min(current / _timeSpeed, _maxBaseSpeed);
		}
		const float speed = std::max(_baseSpeed * a_timeSpeed, kMinSpeed);
		timer->SetGlobalTimeMultiplier(speed, true);
		_lastSpeed = speed;
		_timeSpeed = a_timeSpeed;
	}

	float SlowMotion::FadeProgress() const
	{
		if (_fadeSeconds <= 0.0f)
		{
			return 1.0f;
		}
		return std::min(std::chrono::duration<float>(Clock::now() - _fadeStart).count() / _fadeSeconds, 1.0f);
	}
}
