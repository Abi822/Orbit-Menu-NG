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

	static float HintBarImagePartWidth(const Graphics::CachedImage &a_image, float a_height)
	{
		return a_height * a_image.aspectRatio / Layout::kControlsHintImageParts;
	}

	float Painter::HintBarPadding(float a_padding, float a_height) const
	{
		const auto image = _scene.skin.Find(Skins::Part::kControlsHintBackground);
		return image ? HintBarImagePartWidth(*image, a_height) : a_padding;
	}

	std::vector<Painter::HintBar> Painter::HintBars(const std::vector<float> &a_actionWidths, float a_gap, float a_padding, float a_height) const
	{
		const auto &settings = _scene.settings;
		const float overflowWidth = Scaled(static_cast<float>(settings.controlsHintOverflowWidth));
		const auto &actions = _scene.content.ControlsHint();
		float oneLineWidth = a_padding * 2.0f - a_gap;
		for (const float width : a_actionWidths)
		{
			oneLineWidth += a_gap + width;
		}

		std::vector<HintBar> bars;
		for (std::size_t i = 0; i < a_actionWidths.size(); ++i)
		{
			if (bars.empty() || (bars.size() == 1 && actions[i].secondLine && oneLineWidth > overflowWidth))
			{
				bars.push_back({i, i, {}, {a_padding * 2.0f - a_gap, a_height}});
			}
			bars.back().endAction = i + 1;
			bars.back().size.x += a_gap + a_actionWidths[i];
		}

		const float barDistance = a_height * (1.0f + kGapBetweenBars);
		const float neededHeight = barDistance * static_cast<float>(bars.size() - 1) + a_height * (1.0f + kBarBottomGap);
		ImVec2 at = _layout.center + ImVec2{Scaled(static_cast<float>(settings.controlsHintX)), Scaled(static_cast<float>(settings.controlsHintY))};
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
		const ImVec2 inset{Scaled(kBarInnerLineInset), Scaled(kBarInnerLineInset)};
		const ImU32 background = Color(_colors.controlsHintBackground, _alpha);
		if (_scene.settings.useControlsHintRoundedBackground)
		{
			const float rounding = a_size.y * 0.5f;
			_drawList.AddRectFilled(a_topLeft, bottomRight, background, rounding);
			_drawList.AddRect(a_topLeft, bottomRight, Color(_colors.controlsHintBorder, _alpha), rounding, LineThickness(1.5f));
			_drawList.AddRect(a_topLeft + inset, bottomRight - inset, Color(_colors.controlsHintInnerBorder, _alpha), rounding - inset.y, LineThickness(1.0f));
			return;
		}

		const auto outer = HintBarCorners(a_topLeft, bottomRight);
		const auto inner = HintBarCorners(a_topLeft + inset, bottomRight - inset);
		_drawList.AddConvexPolyFilled(outer.data(), static_cast<int>(outer.size()), background);
		_drawList.AddPolyline(outer.data(), static_cast<int>(outer.size()), Color(_colors.controlsHintBorder, _alpha), ImDrawFlags_Closed, LineThickness(1.5f));
		_drawList.AddPolyline(inner.data(), static_cast<int>(inner.size()), Color(_colors.controlsHintInnerBorder, _alpha), ImDrawFlags_Closed, LineThickness(1.0f));
	}

	void Painter::DrawHintBarImage(const Graphics::CachedImage &a_image, ImVec2 a_topLeft, ImVec2 a_size) const
	{
		const float partWidth = HintBarImagePartWidth(a_image, a_size.y);
		const float middleWidth = a_size.x - partWidth * 2.0f;
		const int tileCount = std::max(1, static_cast<int>(std::lround(middleWidth / partWidth)));
		const ImVec2 endSize{partWidth, a_size.y};
		const ImVec2 tileSize{middleWidth / static_cast<float>(tileCount), a_size.y};
		Graphics::PremultipliedDraw premultiplied{_drawList};
		ImVec2 at = a_topLeft;
		DrawHintBarImagePart(a_image, 0, at, endSize);
		at.x += endSize.x;
		for (int i = 0; i < tileCount; ++i)
		{
			DrawHintBarImagePart(a_image, 1, at, tileSize);
			at.x += tileSize.x;
		}
		DrawHintBarImagePart(a_image, 2, at, endSize);
	}

	void Painter::DrawHintBarImagePart(const Graphics::CachedImage &a_image, int a_part, ImVec2 a_topLeft, ImVec2 a_size) const
	{
		const float partUv = (a_image.uv1.x - a_image.uv0.x) / Layout::kControlsHintImageParts;
		const float halfPixelUv = partUv * 0.5f / HintBarImagePartWidth(a_image, a_size.y);
		const float left = a_image.uv0.x + partUv * static_cast<float>(a_part);
		const ImVec2 uv0{left + halfPixelUv, a_image.uv0.y};
		const ImVec2 uv1{left + partUv - halfPixelUv, a_image.uv1.y};
		_drawList.AddImage(a_image.texture, a_topLeft, a_topLeft + a_size, uv0, uv1, Graphics::PremultipliedColor(_alpha));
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
