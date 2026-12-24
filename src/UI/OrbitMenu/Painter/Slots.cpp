#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr int kCircleSegments = 64;

	std::vector<int> Painter::SlotsTopToBottom() const
	{
		std::vector<int> slots;
		for (int slot = 0; slot < _layout.slotCount; ++slot)
		{
			slots.push_back(slot);
		}
		const float keySide = KeySide().x;
		std::ranges::sort(slots, {}, [this, keySide](int a_slot)
						  {
							  const ImVec2 direction = Core::DirectionFromAngle(Core::SlotCenterAngle(a_slot, _layout.slotCount));
							  return direction.y * 3.0f + direction.x * keySide; });
		return slots;
	}

	bool Painter::IsHighlighted(int a_slot) const
	{
		return a_slot == _mostHoveredSlot && _hoverAmount > kHidden;
	}

	void Painter::DrawSlotGlow(int a_slot) const
	{
		if (!_scene.settings.showSlotGlow)
		{
			return;
		}
		const auto &motion = _scene.motion;
		const float flash = a_slot == motion.flashSlot ? motion.flash : 0.0f;
		const float glow = std::max(motion.hover[static_cast<std::size_t>(a_slot)], flash);
		if (glow <= kHidden)
		{
			return;
		}
		const ImVec2 center = SlotCenter(a_slot);
		const float radius = SlotRadius(a_slot);
		if (const auto image = _scene.skin.Find(Skins::Part::kSlotGlow))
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

	void Painter::DrawSlotBackground(int a_slot) const
	{
		if (!_scene.settings.showSlotBackground)
		{
			return;
		}
		if (_scene.skin.Find(Skins::Part::kSlot))
		{
			DrawSlotImage(a_slot);
		}
		else
		{
			DrawSlotShape(a_slot);
		}
	}

	void Painter::DrawSlotShape(int a_slot) const
	{
		const ImVec2 center = SlotCenter(a_slot);
		const float radius = SlotRadius(a_slot);
		const float hover = _scene.motion.hover[static_cast<std::size_t>(a_slot)];
		const bool equipped = _scene.content.View(a_slot).state == Core::SlotState::kEquipped;

		_drawList.AddCircleFilled(center, radius, Color(_colors.slotFill, _alpha), kCircleSegments);
		if (const ImVec4 ring = equipped ? _colors.slotEquippedRing : _colors.slotInnerRing; ring.w > 0.0f)
		{
			_drawList.AddCircle(center, radius - Scaled(kSlotInnerRingInset), Color(ring, _alpha), kCircleSegments, LineThickness(1.0f));
		}
		if (const ImVec4 border = Mix(_colors.slotBorder, _colors.slotHighlightBorder, hover); border.w > 0.0f)
		{
			_drawList.AddCircle(center, radius, Color(border, SlotAlpha(a_slot) * _alpha), kCircleSegments, LineThickness(std::lerp(2.0f, static_cast<float>(_scene.settings.highlightedSlotBorderWidth), hover)));
		}
	}

	void Painter::DrawSlotImage(int a_slot) const
	{
		const auto equipped = _scene.skin.Find(Skins::Part::kSlotEquipped);
		const auto hovered = _scene.skin.Find(Skins::Part::kSlotHovered);
		auto image = _scene.skin.Find(Skins::Part::kSlot);
		if (hovered && IsHighlighted(a_slot))
		{
			image = hovered;
		}
		else if (equipped && _scene.content.View(a_slot).state == Core::SlotState::kEquipped)
		{
			image = equipped;
		}
		if (image)
		{
			Graphics::PremultipliedDraw premultiplied{_drawList};
			Image(*image, SlotCenter(a_slot), SlotRadius(a_slot) * 2.0f, Graphics::PremultipliedColor(_alpha));
		}
	}

	void Painter::DrawSlotIcon(int a_slot) const
	{
		const auto &settings = _scene.settings;
		if (_scene.content.View(a_slot).state == Core::SlotState::kEmpty)
		{
			return;
		}
		if (const auto icon = _scene.icons.Find(a_slot, IconSize::kSlot))
		{
			const ImVec2 offset{Scaled(static_cast<float>(settings.slotIconX)), Scaled(static_cast<float>(settings.slotIconY))};
			const float hover = _scene.motion.hover[static_cast<std::size_t>(a_slot)];
			const float size = std::floor(Scaled(static_cast<float>(settings.slotIconSize)) * std::lerp(1.0f, settings.highlightedSlotSize, SlotGrowth(a_slot)));
			Graphics::PremultipliedDraw premultiplied{_drawList};
			Image(*icon, SlotCenter(a_slot) + offset, size, Graphics::PremultipliedColor(SlotAlpha(a_slot) * _alpha, std::lerp(settings.slotIconBrightness, 1.0f, hover)));
		}
	}
}
