#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr int kPageIndicatorSegments = 24;

	std::vector<ImVec2> Painter::PageIndicatorSpots(ImVec2 a_across, ImVec2 a_down, float a_distance) const
	{
		const auto &settings = _scene.settings;
		const int pageCount = _scene.content.PageCount();
		const int columns = std::min(settings.pageIndicatorColumns, pageCount);
		const int rows = (pageCount + columns - 1) / columns;
		const ImVec2 middle = _layout.center + ImVec2{Scaled(static_cast<float>(settings.pageIndicatorX)), Scaled(static_cast<float>(settings.pageIndicatorY))};
		std::vector<ImVec2> spots;
		for (int page = 0; page < pageCount; ++page)
		{
			const int row = page / columns;
			const int inRow = row == rows - 1 ? pageCount - row * columns : columns;
			const float x = (static_cast<float>(page % columns) - static_cast<float>(inRow - 1) * 0.5f) * a_distance;
			const float y = (static_cast<float>(row) - static_cast<float>(rows - 1) * 0.5f) * a_distance;
			spots.push_back(middle + a_across * x + a_down * y);
		}
		return spots;
	}

	void Painter::DrawPageIndicator() const
	{
		const auto &settings = _scene.settings;
		if (!settings.enablePages || !settings.showPageIndicator || !_scene.input.open)
		{
			return;
		}
		const float size = Scaled(static_cast<float>(settings.pageIndicatorSize));
		const float rotation = static_cast<float>(settings.pageIndicatorRotation) * Core::kRadiansPerDegree;
		const ImVec2 across = Core::DirectionFromAngle(rotation + Core::kPi * 0.5f);
		const ImVec2 down = Core::DirectionFromAngle(rotation + Core::kPi);
		const auto spots = PageIndicatorSpots(across, down, size + Scaled(static_cast<float>(settings.pageIndicatorSpacing)));
		const auto current = static_cast<std::size_t>(_scene.content.Page());

		const auto active = _scene.skin.Find(Skins::Part::kPageIndicatorActive);
		const auto inactive = _scene.skin.Find(Skins::Part::kPageIndicatorInactive);
		if (active || inactive)
		{
			const ImVec2 up = down * (-size * 0.5f);
			const ImVec2 right = across * (size * 0.5f);
			Graphics::PremultipliedDraw premultiplied{_drawList};
			for (std::size_t page = 0; page < spots.size(); ++page)
			{
				if (const auto &image = page == current ? active : inactive)
				{
					RotatedImage(*image, spots[page], up, right, Graphics::PremultipliedColor(_alpha));
				}
			}
		}
		for (std::size_t page = 0; page < spots.size(); ++page)
		{
			if (page == current && !active)
			{
				_drawList.AddCircleFilled(spots[page], size * 0.5f, Color(_colors.pageIndicatorActive, _alpha), kPageIndicatorSegments);
			}
			else if (page != current && !inactive)
			{
				_drawList.AddCircle(spots[page], size * 0.5f - Scaled(1.0f), Color(_colors.pageIndicatorInactive, _alpha), kPageIndicatorSegments, LineThickness(1.5f));
			}
		}
	}
}
