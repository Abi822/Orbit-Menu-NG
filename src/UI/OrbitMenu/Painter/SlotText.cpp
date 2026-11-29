#include "UI/OrbitMenu/Painter/Painter.h"

namespace Orbit::UI::OrbitMenu
{
	namespace
	{
		constexpr int kSlotKeySegments = 24;
		constexpr float kSlotTextMargin = 8.0f;

		ImVec2 PositionSide(Config::SlotTextPosition a_position)
		{
			const auto index = static_cast<int>(a_position);
			return {static_cast<float>(index % 3 - 1), index < 3 ? -1.0f : 1.0f};
		}

		ImVec2 TextInsideCircle(ImVec2 a_center, float a_radius, Config::SlotTextPosition a_position, ImVec2 a_box)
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
	}

	ImVec2 Painter::NameAt(int a_slot) const
	{
		const ImVec2 center = _layout.SlotCenter(a_slot);
		const auto &settings = _scene.settings;
		return {center.x + Px(static_cast<float>(settings.slotNameX)), center.y + SlotRadius(a_slot) + Px(8.0f + static_cast<float>(settings.slotNameY))};
	}

	void Painter::DrawSlotLabels(int a_slot) const
	{
		const auto &settings = _scene.settings;
		const auto &content = _scene.content;
		const auto state = content.View(a_slot).state;
		const float alpha = SlotAlpha(a_slot);
		if (state == Core::SlotState::kEmpty)
		{
			if (settings.showSlotEmpty)
			{
				TextCentered(TextPx(settings.slotEmptyTextSize), _layout.SlotCenter(a_slot), Fade(_colors.slotEmpty, alpha), content.EmptyLabel());
			}
			return;
		}

		const auto &text = content.Text(a_slot);
		const float hover = _scene.motion.hover[static_cast<std::size_t>(a_slot)];
		const float nameSize = TextPx(settings.slotNameTextSize);
		const ImVec4 nameColor = Fade(Mix(_colors.slotName, _colors.slotNameHovered, hover), alpha);
		ImVec2 at = NameAt(a_slot);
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

	template <class Visit>
	void Painter::ForEachSlotKey(const Visit &a_visit) const
	{
		const auto &settings = _scene.settings;
		const ImVec2 side = PositionSide(static_cast<Config::SlotTextPosition>(settings.slotKeyPosition));
		const float size = TextPx(settings.slotKeyTextSize);
		for (int slot = 0; slot < Core::kSlotCount; ++slot)
		{
			const auto &key = _scene.content.Text(slot).key;
			if (!key.text.empty())
			{
				const ImVec2 at = _layout.SlotCenter(slot) + side * (SlotRadius(slot) * Layout::kSlotKeyInset);
				const float alpha = SlotAlpha(slot);
				a_visit(SlotKey{at, size, key, Fade(_colors.slotKey, alpha), alpha});
			}
		}
	}

	void Painter::DrawSlotKeys() const
	{
		if (const auto image = _scene.skin.Find(Skins::Part::kSlotKeyBackground))
		{
			Graphics::PremultipliedDraw premultiplied{_drawList};
			ForEachSlotKey([&](const SlotKey &a_key)
						   { Image(*image, a_key.at, a_key.size * 2.0f, Graphics::PremultipliedColor(a_key.alpha * _alpha)); });
		}
		else
		{
			const bool border = _colors.slotKeyBorder.w > 0.0f;
			ForEachSlotKey([&](const SlotKey &a_key)
						   {
				_drawList.AddCircleFilled(a_key.at, a_key.size, Color(_colors.slotKeyBackground, _alpha), kSlotKeySegments);
				if (border)
				{
					_drawList.AddCircle(a_key.at, a_key.size, Color(_colors.slotKeyBorder, a_key.alpha * _alpha), kSlotKeySegments, std::max(1.0f, Px(1.0f)));
				} });
		}
		ForEachSlotKey([&](const SlotKey &a_key)
					   { TextCentered(a_key.size, a_key.at, a_key.color, a_key.text); });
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
			const float nameSize = TextPx(_scene.settings.slotNameTextSize);
			const ImVec2 name = NameAt(a_slot);
			const float left = title.empty() ? -a_line.Width(a_size) * 0.5f : title.front().Width(nameSize) * 0.5f + Px(4.0f);
			at = {name.x + left, name.y + (nameSize - a_size) * 0.5f};
		}
		else
		{
			const float radius = SlotRadius(a_slot) - Px(kSlotInnerRingInset + kSlotTextMargin);
			at = TextInsideCircle(_layout.SlotCenter(a_slot), radius, position, {a_line.Width(a_size), a_size});
		}
		TextAt(a_size, at, Fade(a_color, SlotAlpha(a_slot)), a_line.text);
	}

	void Painter::DrawHands() const
	{
		const auto &settings = _scene.settings;
		const float size = TextPx(settings.handTextSize);
		for (int slot = 0; slot < Core::kSlotCount; ++slot)
		{
			DrawSlotText(slot, _scene.content.Text(slot).hand, settings.handPosition, size, _colors.hand);
		}
	}

	void Painter::DrawEquipped() const
	{
		const auto &settings = _scene.settings;
		const float size = TextPx(settings.equippedTextSize);
		for (int slot = 0; slot < Core::kSlotCount; ++slot)
		{
			DrawSlotText(slot, _scene.content.Text(slot).equipped, settings.equippedPosition, size, _colors.equipped);
		}
	}
}
