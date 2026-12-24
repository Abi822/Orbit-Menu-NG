#pragma once

#include "Config/Settings.h"
#include "UI/OrbitMenu/Layout/Layout.h"

namespace Orbit::UI::OrbitMenu
{
	struct Curve
	{
		ImVec2 center{};
		float bendRadius = 0.0f;
		float turnCosine = 1.0f;
		float turnSine = 0.0f;
		float distance = 1.0f;

		static Curve Make(const Config::Settings &a_settings, const Layout &a_layout, ImVec2 a_display)
		{
			constexpr float kViewDistance = 1.2f;
			if (a_settings.curve == 0)
			{
				return {};
			}
			const float halfAngle = static_cast<float>(a_settings.curve) * Core::kRadiansPerDegree * 0.5f;
			const float bendRadius = (a_layout.slotDistance + a_layout.slotRadius) / std::abs(halfAngle);
			return {a_layout.center, bendRadius, std::cos(halfAngle), std::sin(halfAngle), a_display.y * kViewDistance};
		}

		bool IsActive() const { return bendRadius > 0.0f; }

		void Project(ImVec2 &a_point, bool a_bend) const
		{
			const ImVec2 offset = a_point - center;
			float bentX = offset.x;
			float bentZ = 0.0f;
			if (a_bend)
			{
				const float angle = offset.x / bendRadius;
				bentX = bendRadius * std::sin(angle);
				bentZ = bendRadius * (std::cos(angle) - 1.0f);
			}
			const float x = bentX * turnCosine + bentZ * turnSine;
			const float z = bentZ * turnCosine - bentX * turnSine;
			a_point = center + ImVec2{x, offset.y} * (distance / (distance + z));
		}
	};
}
