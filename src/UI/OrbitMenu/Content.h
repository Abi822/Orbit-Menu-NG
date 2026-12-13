#pragma once

#include "Config/Settings.h"
#include "Core/SlotView.h"
#include "Core/Slots.h"
#include "Input/KeyBinds.h"
#include "UI/Graphics/TextMeasure.h"
#include "UI/OrbitMenu/Animation.h"
#include "UI/OrbitMenu/IconCache.h"
#include "UI/OrbitMenu/ItemDescriptionLayout.h"
#include "UI/OrbitMenu/Palette.h"
#include "UI/Skins/Skin.h"

namespace Orbit::UI::OrbitMenu
{
	struct TextLine
	{
		std::string text;
		float widthPerPixel = 0.0f;
		float Width(float a_size) const { return widthPerPixel * a_size; }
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
		const Core::PerSlot<IconRequest> &IconRequests() const { return _icons; }
		std::uint32_t IconChangeCount() const { return _iconChanges; }
		const std::vector<IconRequest> &PageIcons() const { return _pageIcons; }
		const Palette &Colors() const { return _colors; }
		const TextLine &ControlsHint() const { return _controlsHint; }
		const TextLine &PageLine() const { return _pageLine; }
		const std::vector<HintAction> &IconHint() const { return _iconHint; }
		int Page() const { return _page; }
		int LastEquippedSlot() const { return _lastEquippedSlot; }
		const TextLine &EmptyLabel() const { return _empty; }
		int FirstFilledSlot() const;

	private:
		struct ControlsHintKeys
		{
			std::uint32_t open = Input::kKeyBindNone;
			std::uint32_t left = Input::kKeyBindNone;
			std::uint32_t right = Input::kKeyBindNone;
			std::uint32_t swap = Input::kKeyBindNone;
			bool assign = false;
			bool releaseToEquip = false;
			bool toggle = false;
		};

		bool DescribeSlots(const Config::Settings &a_settings, bool a_force);
		void LayoutSlots(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings, const Skins::Skin &a_skin);
		void LayoutKeys(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings);
		void LayoutControlsHint(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings);
		static std::string BuildControlsHint(const ControlsHintKeys &a_keys);
		void LayoutIconHint(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings);
		void AddHintAction(const Graphics::TextMeasure &a_text, std::initializer_list<std::uint32_t> a_keys, std::string a_label);
		static TextLine Measure(const Graphics::TextMeasure &a_text, std::string a_line);
		const ImFont *_font = nullptr;
		bool _ready = false;
		bool _gamepad = false;
		bool _assign = false;
		int _page = 0;
		int _lastEquippedSlot = -1;
		std::uint32_t _seenSlotChanges = 0;
		std::uint32_t _seenEquipChanges = 0;
		std::uint32_t _seenSkinChanges = 0;
		std::uint32_t _iconChanges = 1;
		Core::PerSlot<Core::SlotView> _views{};
		Core::PerSlot<IconRequest> _icons{};
		std::vector<IconRequest> _pageIcons;
		Core::PerSlot<SlotText> _text{};
		Core::PerSlot<ItemDescriptionLayout> _descriptions{};
		Palette _colors{};
		TextLine _controlsHint;
		TextLine _pageLine;
		std::vector<HintAction> _iconHint;
		TextLine _empty;
	};
}
