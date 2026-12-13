#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	static Layout LayoutFor(ImVec2 a_display, const Scene &a_scene)
	{
		const auto &settings = a_scene.settings;
		const ImVec2 offset{static_cast<float>(settings.positionX), static_cast<float>(settings.positionY)};
		return Layout::Compute(a_display, offset, settings.orbitMenuScale, a_scene.motion.scale, static_cast<float>(settings.slotDistance),
							   static_cast<float>(settings.slotSize) * 0.5f, static_cast<float>(settings.itemDescriptionBackgroundSize) * 0.5f, settings.SlotCount());
	}

	Painter::Painter(ImDrawList &a_drawList, ImFont &a_font, ImVec2 a_display, const Scene &a_scene) : _drawList(a_drawList),
																									   _font(a_font),
																									   _display(a_display),
																									   _scene(a_scene),
																									   _colors(a_scene.content.Colors()),
																									   _layout(LayoutFor(a_display, a_scene)),
																									   _curve(Curve::Make(a_scene.settings, _layout, a_display)),
																									   _alpha(a_scene.motion.alpha),
																									   _mostHoveredSlot(a_scene.motion.MostHoveredSlot()),
																									   _hoverAmount(a_scene.motion.hover[static_cast<std::size_t>(_mostHoveredSlot)]),
																									   _descriptionSlot(_mostHoveredSlot),
																									   _descriptionAlpha(_hoverAmount)
	{
		const int last = a_scene.content.LastEquippedSlot();
		const bool closingAfterHighlight = !a_scene.input.open && a_scene.motion.pointerValid;
		_hasLastEquipped = a_scene.settings.showLastEquippedItem && last >= 0 && !closingAfterHighlight &&
						   a_scene.content.View(last).state == Core::SlotState::kEquipped;
		if (_hasLastEquipped && 1.0f - _hoverAmount > _hoverAmount)
		{
			_descriptionSlot = last;
			_descriptionAlpha = 1.0f - _hoverAmount;
		}
	}

	void Painter::Paint() const
	{
		DrawBackdrop();
		const int firstVertex = _drawList.VtxBuffer.Size;
		if (_scene.settings.showItemDescriptionBackground)
		{
			DrawItemDescriptionBackground();
		}
		if (_scene.settings.showPointer)
		{
			DrawPointer();
		}
		if (_scene.settings.showSlotGlow)
		{
			for (int slot = 0; slot < _layout.slots; ++slot)
			{
				DrawSlotGlow(slot);
			}
		}
		if (_scene.settings.showSlotBackground)
		{
			if (_scene.skin.Find(Skins::Part::kSlot))
			{
				Graphics::PremultipliedDraw premultiplied{_drawList};
				for (int slot = 0; slot < _layout.slots; ++slot)
				{
					DrawSkinSlot(slot);
				}
			}
			else
			{
				for (int slot = 0; slot < _layout.slots; ++slot)
				{
					DrawSlotShape(slot);
				}
			}
		}
		DrawItemDescriptionIcon();
		DrawSlotIcons();
		for (int slot = 0; slot < _layout.slots; ++slot)
		{
			DrawSlotLabels(slot);
		}
		DrawSlotKeys();
		DrawHands();
		if (_scene.settings.showEquipped)
		{
			DrawEquipped();
		}
		DrawItemDescription();
		const int controlsHintVertex = _drawList.VtxBuffer.Size;
		if (_scene.settings.useImGuiIcons)
		{
			DrawIconHint();
		}
		else
		{
			DrawControlsHint();
		}
		DrawPageIndicator();
		Bend(firstVertex, controlsHintVertex);
	}

	float Painter::Px(float a_base) const
	{
		return a_base * _layout.scale;
	}

	float Painter::TextPx(std::int32_t a_size) const
	{
		return std::max(8.0f, Px(static_cast<float>(a_size)));
	}

	float Painter::SlotRadius(int a_slot) const
	{
		return _layout.slotRadius * (1.0f + Layout::kSlotHoverGrowth * _scene.motion.hover[static_cast<std::size_t>(a_slot)]);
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
