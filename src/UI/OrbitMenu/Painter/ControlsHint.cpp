#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr float kBarBottomGap = 0.25f;
	constexpr float kBarCornerCut = 0.293f;
	constexpr float kBarInnerLineInset = 4.0f;

	static std::array<ImVec2, 8> HintBarCorners(ImVec2 a_topLeft, ImVec2 a_bottomRight)
	{
		const float cut = (a_bottomRight.y - a_topLeft.y) * kBarCornerCut;
		return {ImVec2{a_topLeft.x + cut, a_topLeft.y}, ImVec2{a_bottomRight.x - cut, a_topLeft.y},
				ImVec2{a_bottomRight.x, a_topLeft.y + cut}, ImVec2{a_bottomRight.x, a_bottomRight.y - cut},
				ImVec2{a_bottomRight.x - cut, a_bottomRight.y}, ImVec2{a_topLeft.x + cut, a_bottomRight.y},
				ImVec2{a_topLeft.x, a_bottomRight.y - cut}, ImVec2{a_topLeft.x, a_topLeft.y + cut}};
	}

	ImVec2 Painter::HintBarTopLeft(ImVec2 a_size) const
	{
		const auto &settings = _scene.settings;
		const ImVec2 topCenter = _layout.center + ImVec2{Px(static_cast<float>(settings.controlsHintX)), Px(static_cast<float>(settings.controlsHintY))};
		return {topCenter.x - a_size.x * 0.5f, std::min(topCenter.y, _display.y - a_size.y * (1.0f + kBarBottomGap))};
	}

	void Painter::DrawHintBar(ImVec2 a_topLeft, ImVec2 a_size) const
	{
		const ImVec2 bottomRight = a_topLeft + a_size;
		const auto image = _scene.skin.Find(Skins::Part::kControlsHintBackground);
		if (!image)
		{
			if (_scene.settings.controlsHintRoundedBorder)
			{
				_drawList.AddRectFilled(a_topLeft, bottomRight, Color(_colors.controlsHintBackground, _alpha), a_size.y * 0.5f);
				_drawList.AddRect(a_topLeft, bottomRight, Color(_colors.controlsHintBorder, _alpha), a_size.y * 0.5f, std::max(1.0f, Px(1.5f)));
				return;
			}
			const ImVec2 inset{Px(kBarInnerLineInset), Px(kBarInnerLineInset)};
			const auto outer = HintBarCorners(a_topLeft, bottomRight);
			const auto inner = HintBarCorners(a_topLeft + inset, bottomRight - inset);
			_drawList.AddConvexPolyFilled(outer.data(), static_cast<int>(outer.size()), Color(_colors.controlsHintBackground, _alpha));
			_drawList.AddPolyline(outer.data(), static_cast<int>(outer.size()), Color(_colors.controlsHintBorder, _alpha), ImDrawFlags_Closed, std::max(1.0f, Px(1.5f)));
			_drawList.AddPolyline(inner.data(), static_cast<int>(inner.size()), Color(_colors.controlsHintInnerBorder, _alpha), ImDrawFlags_Closed, std::max(1.0f, Px(1.0f)));
			return;
		}
		const float imageWidth = a_size.y * image->widthPerHeight;
		const float end = std::min(imageWidth, a_size.x) * 0.5f;
		const float endUv = (image->uv1.x - image->uv0.x) * end / imageWidth;
		const std::array x{a_topLeft.x, a_topLeft.x + end, bottomRight.x - end, bottomRight.x};
		const std::array u{image->uv0.x, image->uv0.x + endUv, image->uv1.x - endUv, image->uv1.x};
		Graphics::PremultipliedDraw premultiplied{_drawList};
		for (std::size_t i = 0; i + 1 < x.size(); ++i)
		{
			_drawList.AddImage(image->texture, {x[i], a_topLeft.y}, {x[i + 1], bottomRight.y}, {u[i], image->uv0.y}, {u[i + 1], image->uv1.y}, Graphics::PremultipliedColor(_alpha));
		}
	}

	void Painter::DrawControlsHint() const
	{
		if (!_scene.settings.showControlsHint || !_scene.input.open || _scene.content.ControlsHint().empty())
		{
			return;
		}
		if (_scene.settings.useImGuiIcons)
		{
			DrawControlsHintIcon();
		}
		else
		{
			DrawControlsHintText();
		}
	}
}
