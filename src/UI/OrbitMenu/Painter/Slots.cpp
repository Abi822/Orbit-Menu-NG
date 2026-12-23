#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr int kCircleSegments = 64;

	void Painter::DrawSlotGlow() const
	{
		if (!_scene.settings.showSlotGlow)
		{
			return;
		}
		const auto &motion = _scene.motion;
		const auto image = _scene.skin.Find(Skins::Part::kSlotGlow);
		for (int slot = 0; slot < _layout.slotCount; ++slot)
		{
			const float flash = slot == motion.flashSlot ? motion.flash : 0.0f;
			const float glow = std::max(motion.hover[static_cast<std::size_t>(slot)], flash);
			if (glow <= kHidden)
			{
				continue;
			}
			const ImVec2 center = _layout.SlotCenter(slot);
			const float radius = SlotRadius(slot);
			if (image)
			{
				Graphics::PremultipliedDraw premultiplied{_drawList};
				Image(*image, center, radius * 2.0f * Layout::kSlotGlowRatio, Graphics::PremultipliedColor(glow * _alpha));
			}
			else
			{
				_drawList.AddCircleFilled(center, radius + Scaled(14.0f + static_cast<float>(_scene.settings.releaseToEquipHighlight) * flash), Color(_colors.slotGlow, 0.06f * glow * _alpha), kCircleSegments);
				_drawList.AddCircleFilled(center, radius + Scaled(7.0f), Color(_colors.slotGlow, 0.10f * glow * _alpha), kCircleSegments);
			}
		}
	}

	void Painter::DrawSlotBackgrounds() const
	{
		if (!_scene.settings.showSlotBackground)
		{
			return;
		}
		if (_scene.skin.Find(Skins::Part::kSlot))
		{
			DrawSlotImages();
		}
		else
		{
			DrawSlotShapes();
		}
	}

	void Painter::DrawSlotShapes() const
	{
		for (int slot = 0; slot < _layout.slotCount; ++slot)
		{
			const ImVec2 center = _layout.SlotCenter(slot);
			const float radius = SlotRadius(slot);
			const float hover = _scene.motion.hover[static_cast<std::size_t>(slot)];
			const bool equipped = _scene.content.View(slot).state == Core::SlotState::kEquipped;

			_drawList.AddCircleFilled(center, radius, Color(_colors.slotFill, _alpha), kCircleSegments);
			if (const ImVec4 ring = equipped ? _colors.slotEquippedRing : _colors.slotInnerRing; ring.w > 0.0f)
			{
				_drawList.AddCircle(center, radius - Scaled(kSlotInnerRingInset), Color(ring, _alpha), kCircleSegments, LineThickness(1.0f));
			}
			if (const ImVec4 border = Mix(_colors.slotBorder, _colors.slotHighlightBorder, hover); border.w > 0.0f)
			{
				_drawList.AddCircle(center, radius, Color(border, SlotAlpha(slot) * _alpha), kCircleSegments, LineThickness(std::lerp(2.0f, static_cast<float>(_scene.settings.highlightedSlotBorderWidth), hover)));
			}
		}
	}

	void Painter::DrawSlotImages() const
	{
		const auto normal = _scene.skin.Find(Skins::Part::kSlot);
		const auto equipped = _scene.skin.Find(Skins::Part::kSlotEquipped);
		const auto hovered = _scene.skin.Find(Skins::Part::kSlotHovered);
		Graphics::PremultipliedDraw premultiplied{_drawList};
		for (int slot = 0; slot < _layout.slotCount; ++slot)
		{
			auto image = normal;
			if (hovered && slot == _mostHoveredSlot && _hoverAmount > kHidden)
			{
				image = hovered;
			}
			else if (equipped && _scene.content.View(slot).state == Core::SlotState::kEquipped)
			{
				image = equipped;
			}
			if (image)
			{
				Image(*image, _layout.SlotCenter(slot), SlotRadius(slot) * 2.0f, Graphics::PremultipliedColor(_alpha));
			}
		}
	}

	void Painter::DrawSlotIcons() const
	{
		const auto &settings = _scene.settings;
		const auto &content = _scene.content;
		const auto &icons = _scene.icons;
		const ImVec2 offset{Scaled(static_cast<float>(settings.slotIconX)), Scaled(static_cast<float>(settings.slotIconY))};
		Graphics::PremultipliedDraw premultiplied{_drawList};
		for (int slot = 0; slot < _layout.slotCount; ++slot)
		{
			if (content.View(slot).state == Core::SlotState::kEmpty)
			{
				continue;
			}
			if (const auto icon = icons.Find(slot, IconSize::kSlot))
			{
				const float hover = _scene.motion.hover[static_cast<std::size_t>(slot)];
				const float size = std::floor(Scaled(static_cast<float>(settings.slotIconSize)) * std::lerp(1.0f, settings.highlightedSlotSize, SlotGrowth(slot)));
				Image(*icon, _layout.SlotCenter(slot) + offset, size, Graphics::PremultipliedColor(SlotAlpha(slot) * _alpha, std::lerp(settings.slotIconBrightness, 1.0f, hover)));
			}
		}
	}
}
