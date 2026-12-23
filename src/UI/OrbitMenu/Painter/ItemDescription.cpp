#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	float Painter::ItemDescriptionBackgroundAlpha() const
	{
		const auto &settings = _scene.settings;
		if (!settings.showItemDescriptionBackgroundOnHighlight || (settings.showLastEquippedItemBackground && _hasLastEquipped))
		{
			return _alpha;
		}
		float highlighted = 0.0f;
		for (const float hover : _scene.motion.hover)
		{
			highlighted += hover;
		}
		return _alpha * std::min(1.0f, highlighted);
	}

	void Painter::DrawItemDescriptionBackground() const
	{
		if (!_scene.settings.showItemDescriptionBackground)
		{
			return;
		}
		const float alpha = ItemDescriptionBackgroundAlpha();
		if (alpha <= kHidden)
		{
			return;
		}
		if (const auto image = _scene.skin.Find(Skins::Part::kItemDescriptionBackground))
		{
			Graphics::PremultipliedDraw premultiplied{_drawList};
			Image(*image, _layout.center, _layout.itemDescriptionBackgroundRadius * 2.0f, Graphics::PremultipliedColor(alpha));
			return;
		}

		const auto sides = static_cast<std::size_t>(_layout.itemDescriptionSides);
		Core::PerSlot<ImVec2> outer{};
		Core::PerSlot<ImVec2> inner{};
		for (std::size_t i = 0; i < sides; ++i)
		{
			outer[i] = _layout.ItemDescriptionBackgroundVertex(static_cast<int>(i), _layout.itemDescriptionBackgroundRadius);
			inner[i] = _layout.ItemDescriptionBackgroundVertex(static_cast<int>(i), _layout.itemDescriptionBackgroundRadius - Scaled(9.0f));
		}

		if (_curve.Active())
		{
			std::array<ImVec2, Core::kMaxSlots * kEdgeSegments> fill{};
			for (std::size_t i = 0; i < sides * kEdgeSegments; ++i)
			{
				const std::size_t edge = i / kEdgeSegments;
				const float alongEdge = static_cast<float>(i % kEdgeSegments) / static_cast<float>(kEdgeSegments);
				fill[i] = outer[edge] + (outer[(edge + 1) % sides] - outer[edge]) * alongEdge;
			}
			_drawList.AddConvexPolyFilled(fill.data(), static_cast<int>(sides * kEdgeSegments), Color(_colors.itemDescriptionFill, alpha));
		}
		else
		{
			_drawList.AddConvexPolyFilled(outer.data(), static_cast<int>(sides), Color(_colors.itemDescriptionFill, alpha));
		}
		for (std::size_t i = 0; i < sides; ++i)
		{
			if (_colors.itemDescriptionBorder.w > 0.0f)
			{
				Line(outer[i], outer[(i + 1) % sides], Color(_colors.itemDescriptionBorder, alpha), LineThickness(1.5f));
			}
			if (_colors.itemDescriptionInnerBorder.w > 0.0f)
			{
				Line(inner[i], inner[(i + 1) % sides], Color(_colors.itemDescriptionInnerBorder, alpha), LineThickness(1.0f));
			}
		}
		DrawItemDescriptionHighlight(outer);
	}

	void Painter::DrawItemDescriptionHighlight(const Core::PerSlot<ImVec2> &a_outer) const
	{
		const auto &motion = _scene.motion;
		if (_hoverAmount <= kHidden || !motion.pointerValid || _colors.itemDescriptionHighlight.w <= 0.0f)
		{
			return;
		}
		const auto sides = static_cast<std::size_t>(_layout.itemDescriptionSides);
		const float slice = Core::SliceAngle(_layout.itemDescriptionSides);
		for (std::size_t i = 0; i < sides; ++i)
		{
			const float distance = Core::AngularDistance(static_cast<float>(i) * slice, motion.pointerAngle);
			const float edgeAlpha = std::clamp(1.0f - distance / slice, 0.0f, 1.0f) * _hoverAmount;
			if (edgeAlpha <= kHidden)
			{
				continue;
			}
			Line(a_outer[i], a_outer[(i + 1) % sides], Color(_colors.itemDescriptionHighlight, 0.18f * edgeAlpha * _alpha), Scaled(9.0f));
			Line(a_outer[i], a_outer[(i + 1) % sides], Color(_colors.itemDescriptionHighlight, edgeAlpha * _alpha), std::max(1.5f, Scaled(3.0f)));
		}
	}

	void Painter::DrawItemDescriptionIcon() const
	{
		const auto &settings = _scene.settings;
		const auto &content = _scene.content;
		if (!settings.showItemIconDescription || _descriptionAlpha <= kHidden)
		{
			return;
		}
		const auto &view = content.View(_descriptionSlot);
		if (const auto icon = _scene.icons.Find(_descriptionSlot, IconSize::kItemDescription); icon && view.state != Core::SlotState::kEmpty)
		{
			const float iconSize = static_cast<float>(settings.itemIconDescriptionSize);
			const float top = settings.showItemDescription ? content.Description(_descriptionSlot).iconTop : -iconSize * 0.5f;
			const float size = std::floor(Scaled(iconSize));
			ImVec2 center{_layout.center.x, _layout.center.y + Scaled(top) + size * 0.5f};
			if (settings.staticItemDescription)
			{
				center = _layout.center + ImVec2{Scaled(static_cast<float>(settings.itemIconDescriptionX)), Scaled(static_cast<float>(settings.itemIconDescriptionY))};
			}
			Graphics::PremultipliedDraw premultiplied{_drawList};
			Image(*icon, center, size, Graphics::PremultipliedColor((view.state == Core::SlotState::kMissing ? kMissingAlpha : 1.0f) * _descriptionAlpha * _alpha));
		}
	}

	void Painter::DrawItemDescription() const
	{
		if (!_scene.settings.showItemDescription || _descriptionAlpha <= kHidden)
		{
			return;
		}
		for (const auto &piece : _scene.content.Description(_descriptionSlot).pieces)
		{
			ImVec4 color = _colors.descriptionBright;
			if (piece.role == ItemDescriptionLayout::TextRole::kLabel)
			{
				color = _colors.descriptionDim;
			}
			else if (piece.role == ItemDescriptionLayout::TextRole::kText)
			{
				color = _colors.description;
			}
			TextAt(piece.size * _layout.scale, _layout.center + piece.topLeft * _layout.scale, Fade(color, _descriptionAlpha), piece.text);
		}
	}
}
