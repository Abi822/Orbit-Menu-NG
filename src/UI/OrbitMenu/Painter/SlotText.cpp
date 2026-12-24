#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr int kSlotKeySegments = 24;
	constexpr float kSlotKeyInset = 0.72f;
	constexpr float kSlotTextMargin = 8.0f;
	constexpr float kTitleLineSpacing = 1.15f;
	constexpr float kStatusRatio = 0.8125f;

	static ImVec2 PositionSide(Config::SlotTextPosition a_position)
	{
		const auto index = static_cast<int>(a_position);
		return {static_cast<float>(index % 3 - 1), index < 3 ? -1.0f : 1.0f};
	}

	static ImVec2 TextInsideCircle(ImVec2 a_center, float a_radius, Config::SlotTextPosition a_position, ImVec2 a_box)
	{
		const ImVec2 side = PositionSide(a_position);
		if (side.x == 0.0f)
		{
			const float edge = std::sqrt(std::max(0.0f, a_radius * a_radius - a_box.x * a_box.x * 0.25f));
			return a_center + ImVec2{-a_box.x * 0.5f, side.y < 0.0f ? -edge : edge - a_box.y};
		}
		const float edge = a_radius * std::numbers::sqrt2_v<float> * 0.5f;
		return a_center + ImVec2{side.x < 0.0f ? -edge : edge - a_box.x, side.y < 0.0f ? -edge : edge - a_box.y};
	}

	ImVec2 Painter::NameAt(int a_slot) const
	{
		const ImVec2 center = SlotCenter(a_slot);
		const auto &settings = _scene.settings;
		return {center.x + Scaled(static_cast<float>(settings.slotNameX)), center.y + SlotRadius(a_slot) + Scaled(8.0f + static_cast<float>(settings.slotNameY))};
	}

	void Painter::DrawSlotName(int a_slot) const
	{
		const auto &settings = _scene.settings;
		const auto &content = _scene.content;
		const auto state = content.View(a_slot).state;
		const float alpha = SlotAlpha(a_slot);
		if (state == Core::SlotState::kEmpty)
		{
			if (settings.showSlotEmpty)
			{
				TextCentered(TextSize(settings.slotEmptyTextSize), SlotCenter(a_slot), Fade(_colors.slotEmpty, alpha), content.EmptyLabel());
			}
			return;
		}

		const auto &text = content.Text(a_slot);
		const float nameSize = TextSize(settings.slotNameTextSize);
		const float hover = SlotHover(a_slot);
		const ImVec4 nameColor = Fade(Mix(_colors.slotName, _colors.slotNameHovered, hover), alpha);
		ImVec2 at = NameAt(a_slot);
		for (const auto &line : text.title)
		{
			Text(nameSize, at, nameColor, line);
			at.y += nameSize * kTitleLineSpacing;
		}
		if (state == Core::SlotState::kMissing)
		{
			Text(nameSize * kStatusRatio, at, _colors.slotNameDim, text.status);
		}
	}

	ImVec2 Painter::KeySide() const
	{
		return PositionSide(static_cast<Config::SlotTextPosition>(_scene.settings.slotKeyPosition));
	}

	void Painter::DrawSlotKey(int a_slot) const
	{
		const auto &key = _scene.content.Text(a_slot).key;
		if (key.text.empty())
		{
			return;
		}
		const ImVec2 at = SlotCenter(a_slot) + KeySide() * (SlotRadius(a_slot) * kSlotKeyInset);
		const float size = TextSize(_scene.settings.slotKeyTextSize);
		const float alpha = SlotAlpha(a_slot);
		if (const auto image = _scene.skin.Find(Skins::Part::kSlotKeyBackground))
		{
			Graphics::PremultipliedDraw premultiplied{_drawList};
			Image(*image, at, size * 2.0f, Graphics::PremultipliedColor(alpha * _alpha));
		}
		else
		{
			_drawList.AddCircleFilled(at, size, Color(_colors.slotKeyBackground, _alpha), kSlotKeySegments);
			if (_colors.slotKeyBorder.w > 0.0f)
			{
				_drawList.AddCircle(at, size, Color(_colors.slotKeyBorder, alpha * _alpha), kSlotKeySegments, LineThickness(1.0f));
			}
		}
		TextCentered(size, at, Fade(_colors.slotKey, alpha), key);
	}

	void Painter::DrawSlotText(int a_slot, const TextLine &a_line, std::int32_t a_position, float a_size, ImVec4 a_color) const
	{
		if (a_line.text.empty())
		{
			return;
		}

		const auto position = static_cast<Config::SlotTextPosition>(a_position);
		ImVec2 at;
		if (position == Config::SlotTextPosition::kNextToName)
		{
			const auto &title = _scene.content.Text(a_slot).title;
			const float nameSize = TextSize(_scene.settings.slotNameTextSize);
			const ImVec2 name = NameAt(a_slot);
			const float left = title.empty() ? -a_line.Width(a_size) * 0.5f : title.front().Width(nameSize) * 0.5f + Scaled(4.0f);
			at = {name.x + left, name.y + (nameSize - a_size) * 0.5f};
		}
		else
		{
			const float radius = SlotRadius(a_slot) - Scaled(kSlotInnerRingInset + kSlotTextMargin);
			at = TextInsideCircle(SlotCenter(a_slot), radius, position, {a_line.Width(a_size), a_size});
		}
		TextAt(a_size, at, Fade(a_color, SlotAlpha(a_slot)), a_line.text);
	}

	void Painter::DrawHand(int a_slot) const
	{
		const auto &settings = _scene.settings;
		if (settings.showHand)
		{
			DrawSlotText(a_slot, _scene.content.Text(a_slot).hand, settings.handPosition, TextSize(settings.handTextSize), _colors.hand);
		}
	}

	void Painter::DrawEquipped(int a_slot) const
	{
		const auto &settings = _scene.settings;
		if (settings.showEquipped)
		{
			DrawSlotText(a_slot, _scene.content.Text(a_slot).equipped, settings.equippedPosition, TextSize(settings.equippedTextSize), _colors.equipped);
		}
	}

	void Painter::DrawNoSlotsText() const
	{
		if (_layout.slotCount == Core::kNoSlots)
		{
			TextCentered(TextSize(_scene.settings.noSlotsTextSize), _layout.center, Fade(_colors.noSlots, _alpha), _scene.content.NoSlotsLabel());
		}
	}
}
