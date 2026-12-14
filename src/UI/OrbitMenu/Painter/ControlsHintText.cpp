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
		const float height = textSize * Layout::kControlsHintHeight;
		const float padding = HintBarPadding(textSize * kBarPadding, height);
		std::vector<float> actionWidths;
		for (const auto &action : actions)
		{
			float width = textSize * kLabelGap + action.label.Width(textSize);
			for (const auto &key : action.keys)
			{
				width += ControlsHintTextKeyWidth(key, textSize) + textSize * kKeyGap;
			}
			actionWidths.push_back(width);
		}

		for (const auto &bar : HintBars(actionWidths, textSize * kGapBetweenActions, padding, height))
		{
			DrawHintBar(bar.topLeft, bar.size);
			ImVec2 at = bar.topLeft + ImVec2{padding, bar.size.y * 0.5f};
			for (std::size_t i = bar.firstAction; i < bar.endAction; ++i)
			{
				for (const auto &key : actions[i].keys)
				{
					DrawControlsHintTextKey(key, at, textSize);
					at.x += ControlsHintTextKeyWidth(key, textSize) + textSize * kKeyGap;
				}
				at.x += textSize * kLabelGap;
				TextAt(textSize, {at.x, at.y - textSize * 0.5f}, _colors.controlsHint, actions[i].label.text);
				at.x += actions[i].label.Width(textSize) + textSize * kGapBetweenActions;
			}
		}
	}
}
