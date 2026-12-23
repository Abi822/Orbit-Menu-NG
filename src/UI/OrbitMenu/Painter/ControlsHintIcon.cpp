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
		const float textSize = TextSize(_scene.settings.controlsHintTextSize);
		const float height = textSize * Layout::kControlsHintHeight;
		const float padding = HintBarPadding(textSize * kBarPadding, height);
		std::vector<float> actionWidths;
		for (const auto &action : actions)
		{
			float width = textSize * kLabelGap + action.label.Width(textSize);
			for (const auto &key : action.keys)
			{
				width += ControlsHintIconKeyWidth(key, textSize) + textSize * kIconGap;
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
					DrawControlsHintIconKey(key, at, textSize);
					at.x += ControlsHintIconKeyWidth(key, textSize) + textSize * kIconGap;
				}
				at.x += textSize * kLabelGap;
				TextAt(textSize, {at.x, at.y - textSize * 0.5f}, _colors.controlsHint, actions[i].label.text);
				at.x += actions[i].label.Width(textSize) + textSize * kGapBetweenActions;
			}
		}
	}
}
