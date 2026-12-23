#include "UI/OrbitMenu/Content/Content.h"
#include "Items/Pages.h"
#include "Translation/Translation.h"

namespace Orbit::UI::OrbitMenu
{
	void Content::RefreshControlsHint(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
	{
		const auto open = _gamepad ? a_settings.gamepadActivationKey : a_settings.activationKey;
		auto left = _gamepad ? a_settings.gamepadLeftHandKey : a_settings.leftHandKey;
		auto right = _gamepad ? a_settings.gamepadRightHandKey : a_settings.rightHandKey;
		const auto swap = _gamepad ? a_settings.gamepadSwapHandsKey : a_settings.swapHandsKey;
		const auto add = _gamepad ? a_settings.gamepadAddKey : a_settings.addKey;
		const auto remove = _gamepad ? a_settings.gamepadRemoveKey : a_settings.removeKey;
		const auto addPage = _gamepad ? a_settings.gamepadAddPageKey : a_settings.addPageKey;
		const auto previousPage = _gamepad ? a_settings.gamepadPreviousPageKey : a_settings.previousPageKey;
		const auto nextPage = _gamepad ? a_settings.gamepadNextPageKey : a_settings.nextPageKey;
		const auto nextItem = _gamepad ? a_settings.gamepadNextItemKey : a_settings.nextItemKey;
		const auto previousItem = _gamepad ? a_settings.gamepadPreviousItemKey : a_settings.previousItemKey;
		const bool addAndRemove = _assign && a_settings.enableSlotAndPageRemoval;
		if (addAndRemove && left == remove)
		{
			left = Input::kKeyBindNone;
		}
		if (addAndRemove && right == remove)
		{
			right = Input::kKeyBindNone;
		}

		_controlsHint.clear();
		AddHintAction(a_text, {open}, Measure(a_text, Translation::Translate(a_settings.releaseToEquip && !_assign ? "Equip" : "Close")));
		if (_assign && a_settings.enableItemSlotStacking)
		{
			AddHintAction(a_text, {left}, Measure(a_text, Translation::Translate("Assign")));
			AddHintAction(a_text, {right}, Measure(a_text, Translation::Translate("Remove")));
		}
		else
		{
			AddHintAction(a_text, {left, right}, Measure(a_text, Translation::Translate(_assign ? "Assign" : "Equip in hand")));
		}
		if (!_assign && swap != open)
		{
			AddHintAction(a_text, {swap}, Measure(a_text, Translation::Translate("Swap hands")));
		}
		if (addAndRemove && a_settings.showSlotAndPageRemovalInControlsHint)
		{
			AddHintAction(a_text, {add}, Measure(a_text, Translation::Translate("Add")), true);
			AddHintAction(a_text, {remove}, Measure(a_text, Translation::Translate("Remove")), true);
			if (a_settings.enablePages)
			{
				AddHintAction(a_text, {addPage}, Measure(a_text, Translation::Translate("Add Page")), true);
			}
		}
		if (a_settings.enableItemSlotStacking && a_settings.showItemSlotStackingInControlsHint)
		{
			AddHintAction(a_text, {previousItem, nextItem}, Measure(a_text, Translation::Translate("Switch Item")), true);
		}
		if (a_settings.enablePages && a_settings.showPagesInControlsHint)
		{
			AddHintAction(a_text, {previousPage, nextPage}, PageLabel(a_text, a_settings), true);
		}
	}

	void Content::AddHintAction(const Graphics::TextMeasure &a_text, std::initializer_list<std::uint32_t> a_keys, TextLine a_label, bool a_secondLine)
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
			action.label = std::move(a_label);
			action.secondLine = a_secondLine;
			_controlsHint.push_back(std::move(action));
		}
	}

	TextLine Content::PageLabel(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings) const
	{
		auto label = Measure(a_text, Items::Pages::PageHint(a_settings, _page, _pageCount));
		for (int page = 0; page < _pageCount; ++page)
		{
			const auto other = Measure(a_text, Items::Pages::PageHint(a_settings, page, _pageCount));
			label.widthRatio = std::max(label.widthRatio, other.widthRatio);
		}
		return label;
	}
}
