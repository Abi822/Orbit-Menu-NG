#pragma once

#include "Config/Settings.h"
#include "Core/Pages.h"
#include "Core/SlotView.h"
#include "Core/Slots.h"
#include "Input/KeyBinds.h"
#include "UI/Graphics/TextMeasure.h"
#include "UI/OrbitMenu/MenuInput.h"
#include "UI/OrbitMenu/IconCache.h"
#include "UI/OrbitMenu/ItemDescriptionLayout.h"
#include "UI/OrbitMenu/Palette.h"
#include "UI/Skins/Skin.h"

namespace Orbit::UI::OrbitMenu
{
	struct TextLine
	{
		std::string text;
		float widthRatio = 0.0f;
		float Width(float a_size) const { return widthRatio * a_size; }
	};

	struct HintKey
	{
		std::uint32_t key = Input::kKeyBindNone;
		TextLine name;
	};

	struct HintAction
	{
		std::vector<HintKey> keys;
		TextLine label;
		bool secondLine = false;
	};

	struct SlotText
	{
		std::vector<TextLine> title;
		TextLine status;
		TextLine key;
		TextLine hand;
		TextLine equipped;
	};

	class Content
	{
	public:
		static constexpr float kStatusRatio = 0.8125f;
		static constexpr float kTitleWidthRatio = 10.625f;
		static constexpr float kTitleLineSpacing = 1.15f;
		void Refresh(ImFont &a_font, const Config::Settings &a_settings, bool a_settingsChanged, const Skins::Skin &a_skin, const MenuInput &a_input);
		void PreloadPageIcons(const Config::Settings &a_settings, const Skins::Skin &a_skin);
		const Core::SlotView &View(int a_slot) const { return _views[static_cast<std::size_t>(a_slot)]; }
		const SlotText &Text(int a_slot) const { return _text[static_cast<std::size_t>(a_slot)]; }
		const ItemDescriptionLayout &Description(int a_slot) const { return _descriptions[static_cast<std::size_t>(a_slot)]; }
		int SlotCount() const { return _slotCount; }
		int FirstFilledSlot() const;
		int LastEquippedSlot() const { return _lastEquippedSlot; }
		const TextLine &EmptyLabel() const { return _emptyLabel; }
		const TextLine &NoSlotsLabel() const { return _noSlotsLabel; }
		const Core::PerSlot<IconRequest> &IconRequests() const { return _iconRequests; }
		std::uint32_t IconChangeCount() const { return _iconChanges; }
		const std::vector<IconRequest> &PageIcons() const { return _pageIcons; }
		int Page() const { return _page; }
		int PageCount() const { return _pageCount; }
		const Palette &Colors() const { return _colors; }
		const std::vector<HintAction> &ControlsHint() const { return _controlsHint; }

	private:
		bool DescribeSlots(const Config::Settings &a_settings, bool a_force);
		void RefreshSlots(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings, const Skins::Skin &a_skin);
		void RefreshSlotText(std::size_t a_slot, const Graphics::TextMeasure &a_text, const Config::Settings &a_settings);
		void RefreshSlotKeys(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings);
		void RefreshControlsHint(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings);
		void AddHintAction(const Graphics::TextMeasure &a_text, std::initializer_list<std::uint32_t> a_keys, TextLine a_label, bool a_secondLine = false);
		TextLine PageLabel(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings) const;
		static TextLine Measure(const Graphics::TextMeasure &a_text, std::string a_line);
		const ImFont *_font = nullptr;
		bool _gamepad = false;
		bool _assign = false;
		int _page = Core::kFirstPage;
		int _slotCount = Core::kNoSlots;
		int _pageCount = Core::kOnePage;
		int _lastEquippedSlot = Core::kSlotNone;
		std::uint32_t _seenPageChanges = 0;
		std::uint32_t _seenSlotChanges = 0;
		std::uint32_t _seenEquipChanges = 0;
		std::uint32_t _seenSkinChanges = 0;
		std::uint32_t _iconChanges = 1;
		Core::PerSlot<Core::SlotView> _views{};
		Core::PerSlot<IconRequest> _iconRequests{};
		std::vector<IconRequest> _pageIcons;
		Core::PerSlot<SlotText> _text{};
		Core::PerSlot<ItemDescriptionLayout> _descriptions{};
		Palette _colors{};
		std::vector<HintAction> _controlsHint;
		TextLine _emptyLabel;
		TextLine _noSlotsLabel;
	};
}
