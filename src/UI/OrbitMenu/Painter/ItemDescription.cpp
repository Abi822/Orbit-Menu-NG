#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	namespace
	{
		constexpr std::size_t kSides = static_cast<std::size_t>(Layout::kItemDescriptionSides);

		std::size_t NextSide(std::size_t a_side)
		{
			return (a_side + 1) % kSides;
		}
	}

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
		const float alpha = ItemDescriptionBackgroundAlpha();
		if (alpha <= kHidden)
		{
			return;
		}
		if (const auto skin = _scene.skin.Find(Skins::Part::kItemDescriptionBackground))
		{
			Graphics::PremultipliedDraw premultiplied{_drawList};
			Image(*skin, _layout.center, _layout.itemDescriptionBackgroundRadius * 2.0f, Graphics::PremultipliedColor(alpha));
			return;
		}

		std::array<ImVec2, kSides> outer{};
		std::array<ImVec2, kSides> inner{};
		for (std::size_t i = 0; i < kSides; ++i)
		{
			outer[i] = _layout.ItemDescriptionBackgroundVertex(static_cast<int>(i), _layout.itemDescriptionBackgroundRadius);
			inner[i] = _layout.ItemDescriptionBackgroundVertex(static_cast<int>(i), _layout.itemDescriptionBackgroundRadius - Px(9.0f));
		}

		if (_curve.Active())
		{
			std::array<ImVec2, kSides * kEdgeSegments> fill{};
			for (std::size_t i = 0; i < fill.size(); ++i)
			{
				const std::size_t edge = i / kEdgeSegments;
				const float t = static_cast<float>(i % kEdgeSegments) / static_cast<float>(kEdgeSegments);
				fill[i] = outer[edge] + (outer[NextSide(edge)] - outer[edge]) * t;
			}
			_drawList.AddConvexPolyFilled(fill.data(), static_cast<int>(fill.size()), Color(_colors.itemDescriptionFill, alpha));
		}
		else
		{
			_drawList.AddConvexPolyFilled(outer.data(), static_cast<int>(outer.size()), Color(_colors.itemDescriptionFill, alpha));
		}
		for (std::size_t i = 0; i < kSides; ++i)
		{
			if (_colors.itemDescriptionBorder.w > 0.0f)
			{
				Line(outer[i], outer[NextSide(i)], Color(_colors.itemDescriptionBorder, alpha), std::max(1.0f, Px(1.5f)));
			}
			if (_colors.itemDescriptionInnerBorder.w > 0.0f)
			{
				Line(inner[i], inner[NextSide(i)], Color(_colors.itemDescriptionInnerBorder, alpha), std::max(1.0f, Px(1.0f)));
			}
		}
		DrawItemDescriptionHighlight(outer);
	}

	void Painter::DrawItemDescriptionHighlight(const std::array<ImVec2, Layout::kItemDescriptionSides> &a_outer) const
	{
		const auto &motion = _scene.motion;
		if (_strength <= kHidden || !motion.pointerValid || _colors.itemDescriptionHighlight.w <= 0.0f)
		{
			return;
		}
		for (std::size_t i = 0; i < kSides; ++i)
		{
			const float distance = Core::AngularDistance(static_cast<float>(i) * Layout::kItemDescriptionSlice, motion.pointerAngle);
			const float strength = std::clamp(1.0f - distance / Layout::kItemDescriptionSlice, 0.0f, 1.0f) * _strength;
			if (strength <= kHidden)
			{
				continue;
			}
			Line(a_outer[i], a_outer[NextSide(i)], Color(_colors.itemDescriptionHighlight, 0.18f * strength * _alpha), Px(9.0f));
			Line(a_outer[i], a_outer[NextSide(i)], Color(_colors.itemDescriptionHighlight, strength * _alpha), std::max(1.5f, Px(3.0f)));
		}
	}

	void Painter::DrawItemDescriptionIcon() const
	{
		const auto &settings = _scene.settings;
		const auto &content = _scene.content;
		if (!settings.showItemIconDescription || _descriptionStrength <= kHidden)
		{
			return;
		}
		const auto &view = content.View(_descriptionSlot);
		if (const auto icon = _scene.icons.Find(_descriptionSlot, IconSize::kItemDescription); icon && view.state != Core::SlotState::kEmpty)
		{
			const float iconSize = static_cast<float>(settings.itemIconDescriptionSize);
			const float top = settings.showItemDescription ? content.Description(_descriptionSlot).iconTop : -iconSize * 0.5f;
			const float size = std::floor(Px(iconSize));
			ImVec2 center{_layout.center.x, _layout.center.y + Px(top) + size * 0.5f};
			if (settings.staticItemDescription)
			{
				center = _layout.center + ImVec2{Px(static_cast<float>(settings.itemIconDescriptionX)), Px(static_cast<float>(settings.itemIconDescriptionY))};
			}
			Graphics::PremultipliedDraw premultiplied{_drawList};
			Image(*icon, center, size, Graphics::PremultipliedColor((view.state == Core::SlotState::kMissing ? kMissingAlpha : 1.0f) * _descriptionStrength * _alpha));
		}
	}

	void Painter::DrawItemDescription() const
	{
		if (!_scene.settings.showItemDescription || _descriptionStrength <= kHidden)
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
			TextAt(piece.size * _layout.scale, _layout.center + piece.topLeft * _layout.scale, Fade(color, _descriptionStrength), piece.text);
		}
	}
}
