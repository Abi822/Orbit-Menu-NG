#include "UI/OrbitMenu/Palette.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr float kBrighter = 1.216f;
	constexpr float kDimmer = 0.75f;

	static ImVec4 FromArgb(std::uint32_t a_argb, float a_alpha)
	{
		return {static_cast<float>((a_argb >> 16) & 0xFF) / 255.0f, static_cast<float>((a_argb >> 8) & 0xFF) / 255.0f,
				static_cast<float>(a_argb & 0xFF) / 255.0f, a_alpha * static_cast<float>((a_argb >> 24) & 0xFF) / 255.0f};
	}

	static ImVec4 ShownColor(bool a_show, std::uint32_t a_argb)
	{
		return FromArgb(a_argb, a_show ? 1.0f : 0.0f);
	}

	static ImVec4 Shade(ImVec4 a_color, float a_brightness, float a_alpha)
	{
		return {std::min(a_color.x * a_brightness, 1.0f), std::min(a_color.y * a_brightness, 1.0f), std::min(a_color.z * a_brightness, 1.0f), a_alpha * a_color.w};
	}

	static ImVec4 Gray(ImVec4 a_color)
	{
		const float gray = 0.2126f * a_color.x + 0.7152f * a_color.y + 0.0722f * a_color.z;
		return {gray, gray, gray, a_color.w};
	}

	Palette Palette::Make(const Config::Settings &a_settings)
	{
		Palette colors;
		colors.slotGlow = FromArgb(a_settings.slotGlowColor, 1.0f);
		colors.pointer = FromArgb(a_settings.pointerColor, 1.0f);
		colors.itemDescriptionFill = FromArgb(a_settings.itemDescriptionBackgroundColor, 1.0f);
		colors.slotFill = FromArgb(a_settings.slotColor, 0.92f);
		colors.slotKeyBackground = FromArgb(a_settings.slotKeyBackgroundColor, 0.95f);
		colors.background = FromArgb(a_settings.backgroundColor, 1.0f);
		if (a_settings.advancedHighlightColors)
		{
			colors.slotBorder = ShownColor(a_settings.showSlotBorder, a_settings.slotBorderColor);
			colors.slotInnerRing = ShownColor(a_settings.showSlotInnerRing, a_settings.slotInnerRingColor);
			colors.slotKeyBorder = ShownColor(a_settings.showSlotKeyBorder, a_settings.slotKeyBorderColor);
			colors.itemDescriptionHighlight = ShownColor(a_settings.showItemDescriptionHighlight, a_settings.itemDescriptionHighlightColor);
			colors.itemDescriptionBorder = ShownColor(a_settings.showItemDescriptionBorder, a_settings.itemDescriptionBorderColor);
			colors.itemDescriptionInnerBorder = ShownColor(a_settings.showItemDescriptionInnerBorder, a_settings.itemDescriptionInnerBorderColor);
			colors.controlsHintInnerBorder = ShownColor(a_settings.showControlsHintInnerBorder, a_settings.controlsHintInnerBorderColor);
			colors.slotHighlightBorder = a_settings.showSlotHighlightBorder ? FromArgb(a_settings.slotHighlightBorderColor, 1.0f) : colors.slotBorder;
			colors.slotEquippedRing = a_settings.showSlotEquippedRing ? FromArgb(a_settings.slotEquippedRingColor, 1.0f) : colors.slotInnerRing;
		}
		else if (a_settings.showHighlightColor)
		{
			const ImVec4 highlight = FromArgb(a_settings.highlightColor, 1.0f);
			const ImVec4 tint = Mix(Gray(highlight), highlight, 0.5f);
			colors.slotHighlightBorder = highlight;
			colors.slotEquippedRing = Fade(highlight, 0.5f);
			colors.slotBorder = Shade(tint, 0.64f, 0.85f);
			colors.slotInnerRing = Shade(tint, 1.0f, 0.07f);
			colors.slotKeyBorder = colors.slotBorder;
			colors.itemDescriptionHighlight = highlight;
			colors.itemDescriptionBorder = Shade(tint, 0.86f, 0.55f);
			colors.itemDescriptionInnerBorder = Shade(tint, 1.0f, 0.10f);
			colors.controlsHintInnerBorder = Fade(colors.slotBorder, 0.18f);
		}
		colors.slotName = FromArgb(a_settings.slotNameColor, 1.0f);
		colors.slotNameHovered = Shade(colors.slotName, kBrighter, 1.0f);
		colors.slotNameDim = Shade(colors.slotName, kDimmer, 1.0f);
		colors.slotEmpty = FromArgb(a_settings.slotEmptyColor, 1.0f);
		colors.slotKey = FromArgb(a_settings.slotKeyColor, 1.0f);
		colors.hand = FromArgb(a_settings.handColor, 1.0f);
		colors.equipped = FromArgb(a_settings.equippedColor, 1.0f);
		colors.description = FromArgb(a_settings.itemDescriptionColor, 1.0f);
		colors.descriptionBright = Shade(colors.description, kBrighter, 1.0f);
		colors.descriptionDim = Shade(colors.description, kDimmer, 1.0f);
		colors.controlsHint = FromArgb(a_settings.controlsHintColor, 1.0f);
		colors.controlsHintBackground = FromArgb(a_settings.controlsHintBackgroundColor, 1.0f);
		colors.controlsHintButton = ShownColor(a_settings.showControlsHintButtonColor, a_settings.controlsHintButtonColor);
		if (a_settings.showControlsHintIconColor)
		{
			colors.controlsHintIcon = FromArgb(a_settings.controlsHintIconColor, 1.0f);
		}
		colors.controlsHintRoundedBorder = FromArgb(a_settings.controlsHintRoundedBorderColor, 1.0f);
		colors.controlsHintRoundedInnerBorder = ShownColor(a_settings.showControlsHintRoundedInnerBorder, a_settings.controlsHintRoundedInnerBorderColor);
		colors.pageIndicatorActive = FromArgb(a_settings.pageIndicatorActiveColor, 1.0f);
		colors.pageIndicatorInactive = FromArgb(a_settings.pageIndicatorInactiveColor, 1.0f);
		return colors;
	}

	ImU32 Color(ImVec4 a_color, float a_alpha)
	{
		return ImGui::ColorConvertFloat4ToU32(Fade(a_color, a_alpha));
	}

	ImVec4 Mix(ImVec4 a_from, ImVec4 a_to, float a_amount)
	{
		return {a_from.x + (a_to.x - a_from.x) * a_amount, a_from.y + (a_to.y - a_from.y) * a_amount,
				a_from.z + (a_to.z - a_from.z) * a_amount, a_from.w + (a_to.w - a_from.w) * a_amount};
	}

	ImVec4 Fade(ImVec4 a_color, float a_alpha)
	{
		a_color.w *= a_alpha;
		return a_color;
	}
}
