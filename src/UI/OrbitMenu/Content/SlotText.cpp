#include "UI/OrbitMenu/Content/Content.h"
#include "Translation/Translation.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr std::size_t kTitleLines = 2;
	constexpr float kTitleWidthRatio = 10.625f;
	constexpr std::size_t kKeyLength = 3;

	static const char *HandLabel(Core::HeldIn a_heldIn)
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
			return "";
		}
	}

	static std::string ShortKeyName(const std::string &a_name)
	{
		const auto name = SKSE::stl::utf8_to_utf16(a_name).value_or(std::wstring{});
		if (name.size() <= kKeyLength)
		{
			return a_name;
		}
		std::wstring initials;
		wchar_t previous = L' ';
		for (const wchar_t letter : name)
		{
			if (letter != L' ' && previous == L' ')
			{
				initials += letter;
			}
			previous = letter;
		}
		const auto &shortName = initials.size() > 1 ? initials : name;
		return SKSE::stl::utf16_to_utf8(shortName.substr(0, kKeyLength)).value_or(std::string{});
	}

	static std::string SlotKeyText(const Config::Settings &a_settings, std::size_t a_slot)
	{
		if (a_settings.slotKeys[a_slot] == Input::kKeyBindNone)
		{
			return std::to_string(a_slot + 1);
		}
		return ShortKeyName(Input::KeyName(a_settings.slotKeys[a_slot]));
	}

	void Content::RefreshSlotText(std::size_t a_slot, const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
	{
		const auto &view = _views[a_slot];
		auto &text = _text[a_slot];
		text.title.clear();
		text.status = {};
		text.hand = {};
		text.equipped = {};
		if (a_settings.showSlotName)
		{
			const auto size = static_cast<float>(a_settings.slotNameTextSize);
			for (auto &line : a_text.Wrap(size, view.title, size * kTitleWidthRatio, kTitleLines))
			{
				text.title.push_back(Measure(a_text, std::move(line)));
			}
		}
		if (view.state == Core::SlotState::kMissing)
		{
			text.status = Measure(a_text, view.status);
		}
		if (a_settings.showHand)
		{
			text.hand = Measure(a_text, HandLabel(view.heldIn));
		}
		if (a_settings.showEquipped && view.state == Core::SlotState::kEquipped && view.heldIn == Core::HeldIn::kNone)
		{
			text.equipped = Measure(a_text, Translation::Translate("EQ"));
		}
	}

	void Content::RefreshSlotKeys(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
	{
		const bool show = a_settings.showSlotKeys && (!_gamepad || a_settings.showSlotKeysOnController);
		for (std::size_t i = 0; i < _text.size(); ++i)
		{
			_text[i].key = show ? Measure(a_text, SlotKeyText(a_settings, i)) : TextLine{};
		}
	}
}
