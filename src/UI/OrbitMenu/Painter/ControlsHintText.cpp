#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr float kKeyHeight = 1.7f;
	constexpr float kKeyPadding = 0.5f;
	constexpr float kKeyRounding = 0.3f;
	constexpr float kKeyGap = 0.25f;
	constexpr float kLabelGap = 0.3f;
	constexpr float kGapBetweenActions = 1.0f;
	constexpr float kBarPadding = 1.1f;

	float Painter::ControlsHintTextKeyWidth(const HintKey &a_key, float a_textSize) const
	{
		return a_key.name.Width(a_textSize) + a_textSize * kKeyPadding * 2.0f;
	}

	void Painter::DrawControlsHintTextKey(const HintKey &a_key, ImVec2 a_leftCenter, float a_textSize) const
	{
		const ImVec2 size{ControlsHintTextKeyWidth(a_key, a_textSize), a_textSize * kKeyHeight};
		const ImVec2 topLeft{std::floor(a_leftCenter.x + 0.5f), std::floor(a_leftCenter.y - size.y * 0.5f + 0.5f)};
		_drawList.AddRect(topLeft, topLeft + size, Color(_colors.controlsHintButton, _alpha), a_textSize * kKeyRounding, std::max(1.0f, Px(1.5f)));
		TextCentered(a_textSize, topLeft + size * 0.5f, _colors.controlsHint, a_key.name);
	}

	void Painter::DrawControlsHintText() const
	{
		const auto &actions = _scene.content.ControlsHint();
		const float textSize = TextPx(_scene.settings.controlsHintTextSize);
		ImVec2 barSize{textSize * (kBarPadding * 2.0f - kGapBetweenActions), textSize * Layout::kControlsHintHeight};
		for (const auto &action : actions)
		{
			for (const auto &key : action.keys)
			{
				barSize.x += ControlsHintTextKeyWidth(key, textSize) + textSize * kKeyGap;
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
				DrawControlsHintTextKey(key, at, textSize);
				at.x += ControlsHintTextKeyWidth(key, textSize) + textSize * kKeyGap;
			}
			at.x += textSize * kLabelGap;
			TextAt(textSize, {at.x, at.y - textSize * 0.5f}, _colors.controlsHint, action.label.text);
			at.x += action.label.Width(textSize) + textSize * kGapBetweenActions;
		}
	}
}
