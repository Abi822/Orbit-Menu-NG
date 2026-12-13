#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr float kIconHeight = 1.7f;
	constexpr float kIconGap = 0.25f;
	constexpr float kLabelGap = 0.3f;
	constexpr float kGapBetweenActions = 1.0f;
	constexpr float kBarPadding = 1.1f;

	float Painter::ControlsHintIconKeyWidth(const HintKey &a_key, float a_textSize) const
	{
		const auto *icon = _scene.keyIcons.Find(a_key.key);
		return icon ? icon->Width(a_textSize * kIconHeight) : ControlsHintTextKeyWidth(a_key, a_textSize);
	}

	void Painter::DrawControlsHintIconKey(const HintKey &a_key, ImVec2 a_leftCenter, float a_textSize) const
	{
		const auto *icon = _scene.keyIcons.Find(a_key.key);
		if (!icon)
		{
			DrawControlsHintTextKey(a_key, a_leftCenter, a_textSize);
			return;
		}
		const float height = a_textSize * kIconHeight;
		const ImVec2 topLeft{std::floor(a_leftCenter.x + 0.5f), std::floor(a_leftCenter.y - height * 0.5f + 0.5f)};
		const auto texture = static_cast<ImTextureID>(reinterpret_cast<std::uintptr_t>(icon->texture.Get()));
		_drawList.AddImage(texture, topLeft, topLeft + ImVec2{icon->Width(height), height}, {0.0f, 0.0f}, {1.0f, 1.0f}, Color(_colors.controlsHintIcon, _alpha));
	}

	void Painter::DrawControlsHintIcon() const
	{
		const auto &actions = _scene.content.ControlsHint();
		const float textSize = TextPx(_scene.settings.controlsHintTextSize);
		ImVec2 barSize{textSize * (kBarPadding * 2.0f - kGapBetweenActions), textSize * Layout::kControlsHintHeight};
		for (const auto &action : actions)
		{
			for (const auto &key : action.keys)
			{
				barSize.x += ControlsHintIconKeyWidth(key, textSize) + textSize * kIconGap;
			}
			barSize.x += action.label.Width(textSize) + textSize * (kLabelGap + kGapBetweenActions);
		}
		const ImVec2 barTopLeft = HintBarTopLeft(barSize);
		DrawHintBar(barTopLeft, barSize);
		ImVec2 at = barTopLeft + ImVec2{textSize * kBarPadding, barSize.y * 0.5f};
		for (const auto &action : actions)
		{
			for (const auto &key : action.keys)
			{
				DrawControlsHintIconKey(key, at, textSize);
				at.x += ControlsHintIconKeyWidth(key, textSize) + textSize * kIconGap;
			}
			at.x += textSize * kLabelGap;
			TextAt(textSize, {at.x, at.y - textSize * 0.5f}, _colors.controlsHint, action.label.text);
			at.x += action.label.Width(textSize) + textSize * kGapBetweenActions;
		}
	}
}
