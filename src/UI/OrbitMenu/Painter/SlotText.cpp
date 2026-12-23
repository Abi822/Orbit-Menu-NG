#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr int kSlotKeySegments = 24;
	constexpr float kSlotTextMargin = 8.0f;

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
		const ImVec2 center = _layout.SlotCenter(a_slot);
		const auto &settings = _scene.settings;
		return {center.x + Scaled(static_cast<float>(settings.slotNameX)), center.y + SlotRadius(a_slot) + Scaled(8.0f + static_cast<float>(settings.slotNameY))};
	}

	void Painter::DrawSlotLabels() const
	{
		const auto &settings = _scene.settings;
		const auto &content = _scene.content;
		const float nameSize = TextSize(settings.slotNameTextSize);
		if (_layout.slotCount == Core::kNoSlots)
		{
			TextCentered(TextSize(settings.noSlotsTextSize), _layout.center, Fade(_colors.noSlots, _alpha), content.NoSlotsLabel());
		}
		for (int slot = 0; slot < _layout.slotCount; ++slot)
		{
			const auto state = content.View(slot).state;
			const float alpha = SlotAlpha(slot);
			if (state == Core::SlotState::kEmpty)
			{
				if (settings.showSlotEmpty)
				{
					TextCentered(TextSize(settings.slotEmptyTextSize), _layout.SlotCenter(slot), Fade(_colors.slotEmpty, alpha), content.EmptyLabel());
				}
				continue;
			}

			const auto &text = content.Text(slot);
			const float hover = _scene.motion.hover[static_cast<std::size_t>(slot)];
			const ImVec4 nameColor = Fade(Mix(_colors.slotName, _colors.slotNameHovered, hover), alpha);
			ImVec2 at = NameAt(slot);
			for (const auto &line : text.title)
			{
				Text(nameSize, at, nameColor, line);
				at.y += nameSize * Content::kTitleLineSpacing;
			}
			if (state == Core::SlotState::kMissing)
			{
				Text(nameSize * Content::kStatusRatio, at, _colors.slotNameDim, text.status);
			}
		}
	}

	std::vector<Painter::SlotKey> Painter::SlotKeys() const
	{
		const auto &settings = _scene.settings;
		const ImVec2 side = PositionSide(static_cast<Config::SlotTextPosition>(settings.slotKeyPosition));
		const float size = TextSize(settings.slotKeyTextSize);
		std::vector<SlotKey> keys;
		for (int slot = 0; slot < _layout.slotCount; ++slot)
		{
			const auto &key = _scene.content.Text(slot).key;
			if (!key.text.empty())
			{
				const ImVec2 at = _layout.SlotCenter(slot) + side * (SlotRadius(slot) * Layout::kSlotKeyInset);
				const float alpha = SlotAlpha(slot);
				keys.push_back({at, size, key, Fade(_colors.slotKey, alpha), alpha});
			}
		}
		return keys;
	}

	void Painter::DrawSlotKeys() const
	{
		const auto keys = SlotKeys();
		if (const auto image = _scene.skin.Find(Skins::Part::kSlotKeyBackground))
		{
			Graphics::PremultipliedDraw premultiplied{_drawList};
			for (const auto &key : keys)
			{
				Image(*image, key.at, key.size * 2.0f, Graphics::PremultipliedColor(key.alpha * _alpha));
			}
		}
		else
		{
			const bool border = _colors.slotKeyBorder.w > 0.0f;
			for (const auto &key : keys)
			{
				_drawList.AddCircleFilled(key.at, key.size, Color(_colors.slotKeyBackground, _alpha), kSlotKeySegments);
				if (border)
				{
					_drawList.AddCircle(key.at, key.size, Color(_colors.slotKeyBorder, key.alpha * _alpha), kSlotKeySegments, LineThickness(1.0f));
				}
			}
		}
		for (const auto &key : keys)
		{
			TextCentered(key.size, key.at, key.color, key.text);
		}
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
			at = TextInsideCircle(_layout.SlotCenter(a_slot), radius, position, {a_line.Width(a_size), a_size});
		}
		TextAt(a_size, at, Fade(a_color, SlotAlpha(a_slot)), a_line.text);
	}

	void Painter::DrawHands() const
	{
		const auto &settings = _scene.settings;
		if (!settings.showHand)
		{
			return;
		}
		const float size = TextSize(settings.handTextSize);
		for (int slot = 0; slot < _layout.slotCount; ++slot)
		{
			DrawSlotText(slot, _scene.content.Text(slot).hand, settings.handPosition, size, _colors.hand);
		}
	}

	void Painter::DrawEquipped() const
	{
		const auto &settings = _scene.settings;
		if (!settings.showEquipped)
		{
			return;
		}
		const float size = TextSize(settings.equippedTextSize);
		for (int slot = 0; slot < _layout.slotCount; ++slot)
		{
			DrawSlotText(slot, _scene.content.Text(slot).equipped, settings.equippedPosition, size, _colors.equipped);
		}
	}
}
