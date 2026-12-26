#pragma once

#include "UI/OrbitMenu/Layout/Layout.h"

namespace Orbit::UI::OrbitMenu
{
	struct TextArea
	{
		ImVec2 topCenter{};
		float width = 0.0f;
		float bottom = 0.0f;
		float cutCorner = 0.0f;
		bool insideBackground = false;

		static TextArea Make(std::int32_t a_x, std::int32_t a_y, std::int32_t a_width)
		{
			return {.topCenter = {static_cast<float>(a_x), static_cast<float>(a_y)}, .width = static_cast<float>(a_width)};
		}

		static TextArea MakeInsideBackground(const Config::Settings &a_settings, float a_iconSpace)
		{
			constexpr float kEdgeInset = 16.0f;
			constexpr float kIconInset = 22.0f;
			const float radius = static_cast<float>(a_settings.itemDescriptionBackgroundSize) * 0.5f;
			const float innerRadius = Layout::InnerRadius(radius);
			const float topInset = a_iconSpace > 0.0f ? kIconInset + a_iconSpace : kEdgeInset;
			const float cornerAngle = Core::SliceAngle(Layout::kItemDescriptionSides) * 0.5f;
			TextArea area;
			area.topCenter.y = topInset - innerRadius;
			area.bottom = innerRadius - kEdgeInset;
			area.width = area.bottom * 2.0f;
			area.cutCorner = radius * (std::cos(cornerAngle) + std::sin(cornerAngle)) - kEdgeInset * std::numbers::sqrt2_v<float>;
			area.insideBackground = true;
			return area;
		}

		float WidthAt(float a_top, float a_height) const
		{
			if (!insideBackground)
			{
				return width;
			}
			const float furthestFromMiddle = std::max(std::abs(a_top), std::abs(a_top + a_height));
			return std::clamp((cutCorner - furthestFromMiddle) * 2.0f, 0.0f, width);
		}

		float NarrowestWidth(float a_height) const { return WidthAt(bottom - a_height, a_height); }
		bool HasRoom(float a_top, float a_height) const { return !insideBackground || a_top + a_height <= bottom; }
	};
}
