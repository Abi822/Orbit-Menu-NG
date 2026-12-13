#include "UI/OrbitMenu/Content.h"
#include "Items/EquipController.h"
#include "Items/Pages.h"
#include "Items/SlotStore.h"
#include "Items/SlotViewBuilder.h"
#include "Translation/Translation.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr std::size_t kTitleLines = 2;
	constexpr std::size_t kKeyLength = 3;
	constexpr auto kSeparator = "   |   ";

	static IconRequest IconFor(const Core::SlotView &a_view, const Skins::Skin &a_skin)
	{
		IconRequest request;
		if (a_view.state == Core::SlotState::kEmpty)
		{
			return request;
		}
		if (const auto *form = RE::TESForm::LookupByID(a_view.formID))
		{
			request.skinFile = a_skin.IconFile(*form, a_view.type);
		}
		if (request.skinFile.empty())
		{
			request.source = a_view.iconSource;
			request.label = a_view.iconLabel;
			request.tint = a_view.iconColor;
		}
		return request;
	}

	static std::string_view HandLabel(Core::HeldIn a_heldIn)
	{
		switch (a_heldIn)
		{
		case Core::HeldIn::kLeft:
			return Translation::Translate("L");
		case Core::HeldIn::kRight:
			return Translation::Translate("R");
		case Core::HeldIn::kBoth:
			return Translation::Translate("LR");
		default:
			return {};
		}
	}

	static std::string ShortKeyName(std::string a_name)
	{
		const auto name = SKSE::stl::utf8_to_utf16(a_name).value_or(std::wstring{});
		if (name.size() <= kKeyLength)
		{
			return a_name;
		}
		std::wstring letters;
		for (std::size_t i = 0; i < name.size(); ++i)
		{
			if (name[i] != L' ' && (i == 0 || name[i - 1] == L' '))
			{
				letters += name[i];
			}
		}
		const auto &text = letters.size() > 1 ? letters : name;
		return SKSE::stl::utf16_to_utf8(text.substr(0, kKeyLength)).value_or(std::string{});
	}

	void Content::Refresh(ImFont &a_font, const Config::Settings &a_settings, bool a_settingsChanged, const Skins::Skin &a_skin, const MenuInput &a_input)
	{
		const bool settingsChanged = a_settingsChanged || !_ready;
		const bool skinChanged = a_skin.ChangeCount() != _seenSkinChanges;
		const bool modeChanged = !_ready || a_input.gamepad != _gamepad || a_input.assign != _assign;
		const bool fontChanged = &a_font != _font;
		_font = &a_font;
		if (settingsChanged)
		{
			_colors = Palette::Make(a_settings);
		}

		const Graphics::TextMeasure text{a_font};
		const bool viewsChanged = a_input.open && DescribeSlots(a_settings, a_input.justOpened || settingsChanged);
		if (viewsChanged || settingsChanged || skinChanged || fontChanged)
		{
			_seenSkinChanges = a_skin.ChangeCount();
			LayoutSlots(text, a_settings, a_skin);
		}
		if (settingsChanged || modeChanged || fontChanged)
		{
			_gamepad = a_input.gamepad;
			_assign = a_input.assign;
			LayoutKeys(text, a_settings);
			LayoutControlsHint(text, a_settings);
		}
		const int page = a_settings.enablePages ? Items::Pages::Get().Current() : 0;
		if (settingsChanged || modeChanged || fontChanged || page != _page)
		{
			_page = page;
			_pageLine = a_settings.enablePages ? Measure(text, Items::Pages::Get().PageHint(a_settings, _gamepad)) : TextLine{};
			LayoutIconHint(text, a_settings);
		}
		_ready = true;
	}

	void Content::PreloadPageIcons(const Config::Settings &a_settings, const Skins::Skin &a_skin)
	{
		_pageIcons.clear();
		if (!a_settings.enablePages)
		{
			return;
		}
		auto settings = a_settings;
		settings.showItemDescription = false;
		const auto pages = Items::Pages::Get().Snapshot();
		for (std::size_t page = 0; page < static_cast<std::size_t>(a_settings.numberOfPages); ++page)
		{
			for (const auto &view : Items::SlotViewBuilder::DescribeAll(pages[page], settings))
			{
				auto icon = IconFor(view, a_skin);
				if (!icon.Empty())
				{
					_pageIcons.push_back(std::move(icon));
				}
			}
		}
	}

	int Content::FirstFilledSlot() const
	{
		const auto filled = std::ranges::find_if(_views, [](const Core::SlotView &a_view)
												 { return a_view.state != Core::SlotState::kEmpty; });
		return filled == _views.end() ? -1 : static_cast<int>(filled - _views.begin());
	}

	bool Content::DescribeSlots(const Config::Settings &a_settings, bool a_force)
	{
		const auto slotChanges = Items::SlotStore::Get().ChangeCount();
		const auto equipChanges = Items::EquipController::Get().ChangeCount();
		if (!a_force && slotChanges == _seenSlotChanges && equipChanges == _seenEquipChanges)
		{
			return false;
		}
		_seenSlotChanges = slotChanges;
		_seenEquipChanges = equipChanges;
		_lastEquippedSlot = Items::EquipController::Get().LastEquippedSlot();

		auto views = Items::SlotViewBuilder::DescribeAll(Items::SlotStore::Get().Snapshot(), a_settings);
		if (views == _views)
		{
			return false;
		}
		_views = std::move(views);
		return true;
	}

	void Content::LayoutSlots(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings, const Skins::Skin &a_skin)
	{
		const float nameSize = static_cast<float>(a_settings.slotNameTextSize);
		_empty = Measure(a_text, Translation::Translate("Empty"));

		auto icons = _icons;
		for (std::size_t i = 0; i < _views.size(); ++i)
		{
			const auto &view = _views[i];
			icons[i] = IconFor(view, a_skin);

			auto &text = _text[i];
			text.title.clear();
			if (a_settings.showSlotName)
			{
				for (auto &line : a_text.Wrap(nameSize, view.title, nameSize * kTitleWidthRatio, kTitleLines))
				{
					text.title.push_back(Measure(a_text, std::move(line)));
				}
			}
			text.status = view.state == Core::SlotState::kMissing ? Measure(a_text, view.status) : TextLine{};
			const auto hand = a_settings.showHand ? HandLabel(view.heldIn) : std::string_view{};
			text.hand = hand.empty() ? TextLine{} : Measure(a_text, std::string{hand});
			const bool equipped = a_settings.showEquipped && view.state == Core::SlotState::kEquipped && view.heldIn == Core::HeldIn::kNone;
			text.equipped = equipped ? Measure(a_text, Translation::Translate("EQ")) : TextLine{};

			if (!a_settings.showItemDescription)
			{
				_descriptions[i] = {};
			}
			else if (a_settings.staticItemDescription)
			{
				_descriptions[i] = ItemDescriptionLayout::ComputeStaticDescription(a_text, view.description, a_settings);
			}
			else
			{
				_descriptions[i] = ItemDescriptionLayout::ComputeDynamicDescription(a_text, view.description, static_cast<float>(a_settings.itemDescriptionTitleTextSize),
																					static_cast<float>(a_settings.itemDescriptionTextSize),
																					a_settings.showItemIconDescription && !icons[i].Empty() ? static_cast<float>(a_settings.itemIconDescriptionSize) : 0.0f,
																					static_cast<float>(a_settings.itemDescriptionBackgroundSize) * 0.5f);
			}
		}
		if (icons != _icons)
		{
			_icons = std::move(icons);
			++_iconChanges;
		}
	}

	void Content::LayoutKeys(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
	{
		const bool show = a_settings.showSlotKeys && (!_gamepad || a_settings.showSlotKeysOnController) && !a_settings.enableMoreSlots;
		for (std::size_t i = 0; i < _text.size(); ++i)
		{
			const auto key = show && i < a_settings.slotKeys.size() ? a_settings.slotKeys[i] : Input::kKeyBindNone;
			if (key == Input::kKeyBindNone)
			{
				_text[i].key = {};
				continue;
			}
			_text[i].key = Measure(a_text, ShortKeyName(Input::KeyName(key)));
		}
	}

	void Content::LayoutControlsHint(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
	{
		const auto &s = a_settings;
		ControlsHintKeys keys = _gamepad ? ControlsHintKeys{s.gamepadActivationKey, s.gamepadLeftHandKey, s.gamepadRightHandKey, s.gamepadSwapHandsKey}
										 : ControlsHintKeys{s.activationKey, s.leftHandKey, s.rightHandKey, s.swapHandsKey};
		keys.assign = _assign;
		keys.releaseToEquip = s.releaseToEquip;
		keys.toggle = s.toggleOrbitMenu;
		_controlsHint = Measure(a_text, BuildControlsHint(keys));
	}

	std::string Content::BuildControlsHint(const ControlsHintKeys &a_keys)
	{
		const bool equip = a_keys.releaseToEquip && !a_keys.assign;
		std::string controlsHint = a_keys.toggle ? Translation::Translate(equip ? "Press {} to equip" : "Press {} to close", Input::KeyName(a_keys.open))
												 : Translation::Translate(equip ? "Release {} to equip" : "Release {} to close", Input::KeyName(a_keys.open));
		const bool left = a_keys.left != Input::kKeyBindNone;
		const bool right = a_keys.right != Input::kKeyBindNone;
		if (a_keys.assign)
		{
			if (left && right)
			{
				controlsHint += kSeparator + Translation::Translate("Assign: {} or {}", Input::KeyName(a_keys.left), Input::KeyName(a_keys.right));
			}
			else if (left || right)
			{
				controlsHint += kSeparator + Translation::Translate("Assign: {}", Input::KeyName(left ? a_keys.left : a_keys.right));
			}
			return controlsHint;
		}
		if (left && right)
		{
			controlsHint += kSeparator + Translation::Translate("Equip in hand: {}, {} or both", Input::KeyName(a_keys.left), Input::KeyName(a_keys.right));
		}
		else if (left || right)
		{
			controlsHint += kSeparator + Translation::Translate(left ? "Left hand: {}" : "Right hand: {}", Input::KeyName(left ? a_keys.left : a_keys.right));
		}
		if (a_keys.swap != Input::kKeyBindNone && a_keys.swap != a_keys.open)
		{
			controlsHint += kSeparator + Translation::Translate("Swap hands: {}", Input::KeyName(a_keys.swap));
		}
		return controlsHint;
	}

	void Content::LayoutIconHint(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
	{
		_iconHint.clear();
		const auto &s = a_settings;
		if (!s.useImGuiIcons)
		{
			return;
		}
		const auto open = _gamepad ? s.gamepadActivationKey : s.activationKey;
		const auto left = _gamepad ? s.gamepadLeftHandKey : s.leftHandKey;
		const auto right = _gamepad ? s.gamepadRightHandKey : s.rightHandKey;
		const auto swap = _gamepad ? s.gamepadSwapHandsKey : s.swapHandsKey;
		const auto previousPage = _gamepad ? s.gamepadPreviousPageKey : s.previousPageKey;
		const auto nextPage = _gamepad ? s.gamepadNextPageKey : s.nextPageKey;
		AddHintAction(a_text, {open}, Translation::Translate(s.releaseToEquip && !_assign ? "Equip" : "Close"));
		AddHintAction(a_text, {left, right}, Translation::Translate(_assign ? "Assign" : "Equip in hand"));
		if (!_assign && swap != open)
		{
			AddHintAction(a_text, {swap}, Translation::Translate("Swap hands"));
		}
		if (s.enablePages)
		{
			AddHintAction(a_text, {previousPage, nextPage}, s.showPageIndicator ? Translation::Translate("Select Page") : Translation::Translate("Page {} of {}", _page + 1, s.numberOfPages));
		}
	}

	void Content::AddHintAction(const Graphics::TextMeasure &a_text, std::initializer_list<std::uint32_t> a_keys, std::string a_label)
	{
		HintAction action;
		for (const auto key : a_keys)
		{
			if (key != Input::kKeyBindNone)
			{
				action.keys.push_back({key, Measure(a_text, Input::KeyName(key))});
			}
		}
		if (!action.keys.empty())
		{
			action.label = Measure(a_text, std::move(a_label));
			_iconHint.push_back(std::move(action));
		}
	}

	TextLine Content::Measure(const Graphics::TextMeasure &a_text, std::string a_line)
	{
		constexpr float kMeasureSize = 32.0f;
		const float width = a_text.Width(kMeasureSize, a_line);
		return {std::move(a_line), width / kMeasureSize};
	}
}
