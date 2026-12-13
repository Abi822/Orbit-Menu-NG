#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr float kIconHeight = 1.7f;
	constexpr float kKeyGap = 0.25f;
	constexpr float kLabelGap = 0.3f;
	constexpr float kActionGap = 2.2f;
	constexpr float kKeyNamePadding = 0.5f;
	constexpr float kKeyNameRounding = 0.3f;

	float Painter::HintKeyWidth(const HintKey &a_key, float a_textSize) const
	{
		const auto *icon = _scene.keyIcons.Find(a_key.key);
		return icon ? icon->Width(a_textSize * kIconHeight) : a_key.name.Width(a_textSize) + a_textSize * kKeyNamePadding * 2.0f;
	}

	float Painter::HintActionWidth(const HintAction &a_action, float a_textSize) const
	{
		float width = a_textSize * kLabelGap + a_action.label.Width(a_textSize);
		for (const auto &key : a_action.keys)
		{
			width += HintKeyWidth(key, a_textSize) + a_textSize * kKeyGap;
		}
		return width;
	}

	void Painter::DrawHintKey(const HintKey &a_key, ImVec2 a_leftCenter, float a_textSize) const
	{
		const ImVec2 size{HintKeyWidth(a_key, a_textSize), a_textSize * kIconHeight};
		const ImVec2 topLeft{std::floor(a_leftCenter.x + 0.5f), std::floor(a_leftCenter.y - size.y * 0.5f + 0.5f)};
		const ImU32 color = Color(_colors.controlsHint, _alpha);
		if (const auto *icon = _scene.keyIcons.Find(a_key.key))
		{
			const auto texture = static_cast<ImTextureID>(reinterpret_cast<std::uintptr_t>(icon->texture.Get()));
			_drawList.AddImage(texture, topLeft, topLeft + size, {0.0f, 0.0f}, {1.0f, 1.0f}, color);
			return;
		}
		_drawList.AddRect(topLeft, topLeft + size, color, a_textSize * kKeyNameRounding, std::max(1.0f, Px(1.5f)));
		TextCentered(a_textSize, topLeft + size * 0.5f, _colors.controlsHint, a_key.name);
	}

	void Painter::DrawIconHint() const
	{
		const auto &settings = _scene.settings;
		const auto &actions = _scene.content.IconHint();
		if (!settings.showControlsHint || !_scene.input.open || actions.empty())
		{
			return;
		}
		const float textSize = TextPx(settings.controlsHintTextSize);
		const float actionGap = textSize * kActionGap;
		ImVec2 barSize{0.0f, textSize * kHintBarHeight};
		for (const auto &action : actions)
		{
			barSize.x += HintActionWidth(action, textSize) + actionGap;
		}
		ImVec2 barTopLeft = _layout.center + ImVec2{Px(static_cast<float>(settings.controlsHintX)) - barSize.x * 0.5f, Px(static_cast<float>(settings.controlsHintY))};
		barTopLeft.y = std::min(barTopLeft.y, _display.y - barSize.y - textSize * kHintBarBottomGap);
		DrawHintBar(barTopLeft, barSize, textSize);
		ImVec2 at = barTopLeft + ImVec2{actionGap * 0.5f, barSize.y * 0.5f};
		for (const auto &action : actions)
		{
			for (const auto &key : action.keys)
			{
				DrawHintKey(key, at, textSize);
				at.x += HintKeyWidth(key, textSize) + textSize * kKeyGap;
			}
			at.x += textSize * kLabelGap;
			TextAt(textSize, {at.x, at.y - textSize * 0.5f}, _colors.controlsHint, action.label.text);
			at.x += action.label.Width(textSize) + actionGap;
		}
	}
}
