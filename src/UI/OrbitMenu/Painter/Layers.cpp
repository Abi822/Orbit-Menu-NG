#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	void Painter::Paint() const
	{
		DrawBackground();
		const int firstVertex = _drawList.VtxBuffer.Size;
		DrawItemDescriptionBackground();
		DrawPointer();
		DrawSlots();
		DrawNoSlotsText();
		DrawItemDescriptionIcon();
		DrawItemDescription();
		const int controlsHintVertex = _drawList.VtxBuffer.Size;
		DrawControlsHint();
		DrawPageIndicator();
		Bend(firstVertex, controlsHintVertex);
	}

	void Painter::DrawSlots() const
	{
		const auto slots = SlotsTopToBottom();
		for (const int slot : slots)
		{
			if (!IsHighlighted(slot))
			{
				DrawSlot(slot);
			}
		}
		for (const int slot : slots)
		{
			if (IsHighlighted(slot))
			{
				DrawSlot(slot);
			}
		}
	}

	void Painter::DrawSlot(int a_slot) const
	{
		DrawSlotGlow(a_slot);
		DrawSlotBackground(a_slot);
		DrawSlotIcon(a_slot);
		DrawSlotName(a_slot);
		DrawSlotKey(a_slot);
		DrawHand(a_slot);
		DrawEquipped(a_slot);
	}
}
