#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr float kControlsHintLineSpacing = 1.3f;
	constexpr float kControlsHintPadding = 1.1f;

	void Painter::DrawHintBar(ImVec2 a_topLeft, ImVec2 a_size, float a_textSize) const
	{
		_drawList.AddRectFilled(a_topLeft, a_topLeft + a_size, Color(_colors.controlsHintBackground, _alpha), a_textSize * kHintBarHeight * 0.5f);
	}

	void Painter::DrawControlsHint() const
	{
		const auto &settings = _scene.settings;
		if (!settings.showControlsHint || !_scene.input.open)
		{
			return;
		}
		const float size = TextPx(settings.controlsHintTextSize);
		const auto &controlsHint = _scene.content.ControlsHint();
		const auto &pageLine = _scene.content.PageLine();
		const float pageLineGap = pageLine.text.empty() ? 0.0f : size * kControlsHintLineSpacing;
		const ImVec2 barSize{std::max(controlsHint.Width(size), pageLine.Width(size)) + size * kControlsHintPadding * 2.0f, size * kHintBarHeight + pageLineGap};
		ImVec2 at = _layout.center + ImVec2{Px(static_cast<float>(settings.controlsHintX)), Px(static_cast<float>(settings.controlsHintY))};
		at.y = std::min(at.y, _display.y - barSize.y - size * kHintBarBottomGap);
		DrawHintBar({at.x - barSize.x * 0.5f, at.y}, barSize, size);
		at.y += size * (kHintBarHeight - 1.0f) * 0.5f;
		Text(size, at, _colors.controlsHint, controlsHint);
		if (pageLineGap > 0.0f)
		{
			at.y += pageLineGap;
			Text(size, at, _colors.controlsHint, pageLine);
		}
	}
}
