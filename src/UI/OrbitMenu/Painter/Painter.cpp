#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	Painter::Painter(ImDrawList &a_drawList, ImFont &a_font, ImVec2 a_display, const Scene &a_scene) : _drawList(a_drawList),
																									   _font(a_font),
																									   _display(a_display),
																									   _scene(a_scene),
																									   _colors(a_scene.content.Colors()),
																									   _layout(Layout::Make(a_scene.settings, a_scene.content.SlotCount(), a_display, a_scene.motion.scale)),
																									   _curve(Curve::Make(a_scene.settings, _layout, a_display)),
																									   _alpha(a_scene.motion.alpha),
																									   _mostHoveredSlot(a_scene.motion.MostHoveredSlot()),
																									   _hoverAmount(a_scene.motion.hover[static_cast<std::size_t>(_mostHoveredSlot)]),
																									   _descriptionSlot(_mostHoveredSlot),
																									   _descriptionAlpha(_hoverAmount)
	{
		const int lastEquippedSlot = a_scene.content.LastEquippedSlot();
		const bool closingAfterHighlight = !a_scene.input.open && a_scene.motion.pointerValid;
		_hasLastEquipped = a_scene.settings.showLastEquippedItem && lastEquippedSlot != Core::kSlotNone && !closingAfterHighlight &&
						   a_scene.content.View(lastEquippedSlot).state == Core::SlotState::kEquipped;
		if (_hasLastEquipped && 1.0f - _hoverAmount > _hoverAmount)
		{
			_descriptionSlot = lastEquippedSlot;
			_descriptionAlpha = 1.0f - _hoverAmount;
		}
	}

	void Painter::Paint() const
	{
		DrawBackground();
		const int firstVertex = _drawList.VtxBuffer.Size;
		DrawItemDescriptionBackground();
		DrawPointer();
		DrawSlotGlow();
		DrawSlotBackgrounds();
		DrawItemDescriptionIcon();
		DrawSlotIcons();
		DrawSlotLabels();
		DrawSlotKeys();
		DrawHands();
		DrawEquipped();
		DrawItemDescription();
		const int controlsHintVertex = _drawList.VtxBuffer.Size;
		DrawControlsHint();
		DrawPageIndicator();
		Bend(firstVertex, controlsHintVertex);
	}

	float Painter::Scaled(float a_size) const
	{
		return a_size * _layout.scale;
	}

	float Painter::TextSize(std::int32_t a_size) const
	{
		return std::max(8.0f, Scaled(static_cast<float>(a_size)));
	}

	float Painter::LineThickness(float a_thickness) const
	{
		return std::max(1.0f, Scaled(a_thickness));
	}

	float Painter::SlotGrowth(int a_slot) const
	{
		if (_scene.settings.enableSmoothAnimation)
		{
			return _scene.motion.smoothAnimation.Growth(a_slot);
		}
		return _scene.motion.hover[static_cast<std::size_t>(a_slot)];
	}

	ImVec2 Painter::SlotCenter(int a_slot) const
	{
		const ImVec2 offset{static_cast<float>(_scene.settings.highlightedSlotOffsetX), static_cast<float>(_scene.settings.highlightedSlotOffsetY)};
		return _layout.SlotCenter(a_slot, offset * Scaled(SlotGrowth(a_slot)));
	}

	float Painter::SlotRadius(int a_slot) const
	{
		return _layout.slotRadius * std::lerp(1.0f, _scene.settings.highlightedSlotSize, SlotGrowth(a_slot));
	}

	float Painter::SlotAlpha(int a_slot) const
	{
		switch (_scene.content.View(a_slot).state)
		{
		case Core::SlotState::kMissing:
			return kMissingAlpha;
		case Core::SlotState::kEmpty:
			return 0.7f;
		default:
			return 1.0f;
		}
	}

	void Painter::Bend(int a_firstVertex, int a_controlsHintVertex) const
	{
		if (!_curve.Active())
		{
			return;
		}
		for (int i = a_firstVertex; i < _drawList.VtxBuffer.Size; ++i)
		{
			_curve.Project(_drawList.VtxBuffer[i].pos, i < a_controlsHintVertex);
		}
	}
}
