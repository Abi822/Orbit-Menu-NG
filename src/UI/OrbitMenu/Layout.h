#pragma once

#include "Config/Settings.h"
#include "Core/OrbitMath.h"

namespace Orbit::UI::OrbitMenu
{
	struct Layout
	{
		static constexpr float kBaseScreenHeight = 1080.0f;
		static constexpr float kSlotGlowRatio = 1.5f;
		static constexpr float kSlotKeyInset = 0.72f;
		static constexpr float kControlsHintHeight = 2.6f;
		static constexpr int kControlsHintImageParts = 3;
		static constexpr int kItemDescriptionSides = 8;
		ImVec2 center{};
		float scale = 1.0f;
		float slotDistance = 0.0f;
		float slotRadius = 0.0f;
		float itemDescriptionBackgroundRadius = 0.0f;
		int slotCount = Core::kNoSlots;
		int itemDescriptionSides = kItemDescriptionSides;

		static float ScreenScale(ImVec2 a_display)
		{
			return std::min(a_display.x, a_display.y) / kBaseScreenHeight;
		}

		static Layout Make(const Config::Settings &a_settings, int a_slotCount, ImVec2 a_display, float a_animationScale)
		{
			Layout layout;
			const float screenScale = ScreenScale(a_display);
			const ImVec2 offset{static_cast<float>(a_settings.positionX), static_cast<float>(a_settings.positionY)};
			layout.center = a_display * 0.5f + offset * screenScale;
			layout.scale = screenScale * a_settings.orbitMenuScale * a_animationScale;
			layout.slotDistance = static_cast<float>(a_settings.slotDistance) * layout.scale;
			layout.slotRadius = static_cast<float>(a_settings.slotSize) * 0.5f * layout.scale;
			layout.itemDescriptionBackgroundRadius = static_cast<float>(a_settings.itemDescriptionBackgroundSize) * 0.5f * layout.scale;
			layout.slotCount = a_slotCount;
			if (layout.slotCount > Core::kNoSlots)
			{
				layout.itemDescriptionSides = (kItemDescriptionSides + layout.slotCount - 1) / layout.slotCount * layout.slotCount;
			}
			return layout;
		}

		ImVec2 PointAt(float a_angle, float a_distance) const
		{
			return center + Core::DirectionFromAngle(a_angle) * a_distance;
		}

		ImVec2 SlotCenter(int a_slot, ImVec2 a_offset) const
		{
			const ImVec2 distance{slotDistance + a_offset.x, slotDistance + a_offset.y};
			return center + Core::DirectionFromAngle(Core::SlotCenterAngle(a_slot, slotCount)) * distance;
		}

		ImVec2 ItemDescriptionBackgroundVertex(int a_index, float a_radius) const
		{
			return PointAt((static_cast<float>(a_index) - 0.5f) * Core::SliceAngle(itemDescriptionSides), a_radius);
		}

		static float InnerRadius(float a_radius, int a_sides = kItemDescriptionSides)
		{
			return a_radius * std::cos(Core::SliceAngle(a_sides) * 0.5f);
		}
	};
}
