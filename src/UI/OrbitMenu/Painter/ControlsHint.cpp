#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr float kBarBottomGap = 0.25f;
	constexpr float kGapBetweenBars = 0.15f;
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

	std::vector<Painter::HintBar> Painter::HintBars(const std::vector<float> &a_actionWidths, float a_gap, float a_padding, float a_height) const
	{
		const float menuWidth = (_layout.ringRadius + _layout.slotRadius) * 2.0f;
		const auto &actions = _scene.content.ControlsHint();
		float oneLineWidth = a_padding * 2.0f - a_gap;
		for (const float width : a_actionWidths)
		{
			oneLineWidth += a_gap + width;
		}

		std::vector<HintBar> bars;
		for (std::size_t i = 0; i < a_actionWidths.size(); ++i)
		{
			if (bars.empty() || (bars.size() == 1 && actions[i].secondLine && oneLineWidth > menuWidth))
			{
				bars.push_back({i, i, {}, {a_padding * 2.0f - a_gap, a_height}});
			}
			bars.back().endAction = i + 1;
			bars.back().size.x += a_gap + a_actionWidths[i];
		}

		const auto &settings = _scene.settings;
		const float barDistance = a_height * (1.0f + kGapBetweenBars);
		const float neededHeight = barDistance * static_cast<float>(bars.size() - 1) + a_height * (1.0f + kBarBottomGap);
		ImVec2 at = _layout.center + ImVec2{Px(static_cast<float>(settings.controlsHintX)), Px(static_cast<float>(settings.controlsHintY))};
		at.y = std::min(at.y, _display.y - neededHeight);
		for (auto &bar : bars)
		{
			bar.topLeft = {at.x - bar.size.x * 0.5f, at.y};
			at.y += barDistance;
		}
		return bars;
	}

	void Painter::DrawHintBar(ImVec2 a_topLeft, ImVec2 a_size) const
	{
		if (const auto image = _scene.skin.Find(Skins::Part::kControlsHintBackground))
		{
			DrawHintBarImage(*image, a_topLeft, a_size);
			return;
		}

		const ImVec2 bottomRight = a_topLeft + a_size;
		const ImU32 background = Color(_colors.controlsHintBackground, _alpha);
		const ImU32 border = Color(_colors.controlsHintBorder, _alpha);
		const float borderThickness = std::max(1.0f, Px(1.5f));
		if (_scene.settings.controlsHintRoundedBorder)
		{
			const float rounding = a_size.y * 0.5f;
			_drawList.AddRectFilled(a_topLeft, bottomRight, background, rounding);
			_drawList.AddRect(a_topLeft, bottomRight, border, rounding, borderThickness);
			return;
		}

		const ImVec2 inset{Px(kBarInnerLineInset), Px(kBarInnerLineInset)};
		const auto outer = HintBarCorners(a_topLeft, bottomRight);
		const auto inner = HintBarCorners(a_topLeft + inset, bottomRight - inset);
		_drawList.AddConvexPolyFilled(outer.data(), static_cast<int>(outer.size()), background);
		_drawList.AddPolyline(outer.data(), static_cast<int>(outer.size()), border, ImDrawFlags_Closed, borderThickness);
		_drawList.AddPolyline(inner.data(), static_cast<int>(inner.size()), Color(_colors.controlsHintInnerBorder, _alpha), ImDrawFlags_Closed, std::max(1.0f, Px(1.0f)));
	}

	void Painter::DrawHintBarImage(const Graphics::CachedImage &a_image, ImVec2 a_topLeft, ImVec2 a_size) const
	{
		const ImVec2 bottomRight = a_topLeft + a_size;
		const float imageWidth = a_size.y * a_image.aspectRatio;
		const float endWidth = std::min(imageWidth, a_size.x) * 0.5f;
		const float endUv = (a_image.uv1.x - a_image.uv0.x) * endWidth / imageWidth;
		const std::array x{a_topLeft.x, a_topLeft.x + endWidth, bottomRight.x - endWidth, bottomRight.x};
		const std::array u{a_image.uv0.x, a_image.uv0.x + endUv, a_image.uv1.x - endUv, a_image.uv1.x};
		Graphics::PremultipliedDraw premultiplied{_drawList};
		for (std::size_t i = 0; i + 1 < x.size(); ++i)
		{
			_drawList.AddImage(a_image.texture, {x[i], a_topLeft.y}, {x[i + 1], bottomRight.y}, {u[i], a_image.uv0.y}, {u[i + 1], a_image.uv1.y}, Graphics::PremultipliedColor(_alpha));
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
