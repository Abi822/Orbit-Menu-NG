#include "UI/OrbitMenu/Content.h"
#include "Items/EquipController.h"
#include "Items/Pages.h"
#include "Items/PagesAddAndRemove.h"
#include "Items/ItemSlotStacking.h"
#include "Items/SlotStore.h"
#include "Items/SlotViewBuilder.h"
#include "Translation/Translation.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr std::size_t kTitleLines = 2;
	constexpr std::size_t kKeyLength = 3;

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

	static TextLine Measure(const Graphics::TextMeasure &a_text, std::string a_line)
	{
		constexpr float kMeasureSize = 32.0f;
		const float width = a_text.Width(kMeasureSize, a_line);
		return {std::move(a_line), width / kMeasureSize};
	}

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

	static void AddItemSlotStackingStats(Core::PerSlot<Core::SlotView> &a_views)
	{
		const auto stacks = Items::ItemSlotStacking::Get().CurrentPage();
		for (std::size_t slot = 0; slot < a_views.size(); ++slot)
		{
			const auto &stack = stacks[slot];
			auto &view = a_views[slot];
			if (view.state == Core::SlotState::kEmpty || stack.items.empty())
			{
				continue;
			}
			view.description.footer.insert(view.description.footer.begin(), {Translation::Translate("Stacked Item"), std::to_string(stack.position + 1), Translation::Translate("of {}", stack.items.size())});
		}
	}

	static ItemDescriptionLayout DescriptionFor(const Core::ItemDescription &a_description, bool a_hasIcon, const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
	{
		if (!a_settings.showItemDescription)
		{
			return {};
		}
		if (a_settings.staticItemDescription)
		{
			return ItemDescriptionLayout::ComputeStaticDescription(a_text, a_description, a_settings);
		}
		return ItemDescriptionLayout::ComputeDynamicDescription(a_text, a_description, a_settings, a_hasIcon);
	}

	void Content::Refresh(ImFont &a_font, const Config::Settings &a_settings, bool a_settingsChanged, const Skins::Skin &a_skin, const MenuInput &a_input)
	{
		const Graphics::TextMeasure text{a_font};
		const bool redoAll = a_settingsChanged || &a_font != _font;
		_font = &a_font;
		if (a_settingsChanged)
		{
			_colors = Palette::Make(a_settings);
		}

		const bool slotsChanged = a_input.open && DescribeSlots(a_settings, a_input.justOpened || a_settingsChanged);
		if (redoAll || slotsChanged || a_skin.ChangeCount() != _seenSkinChanges)
		{
			_seenSkinChanges = a_skin.ChangeCount();
			LayoutSlots(text, a_settings, a_skin);
		}

		const bool modeChanged = a_input.gamepad != _gamepad || a_input.assign != _assign;
		if (redoAll || modeChanged)
		{
			_gamepad = a_input.gamepad;
			_assign = a_input.assign;
			LayoutKeys(text, a_settings);
		}

		const int page = a_settings.enablePages ? Items::Pages::Get().Current() : Core::kFirstPage;
		const auto pageChanges = Items::PagesAddAndRemove::Get().ChangeCount();
		if (redoAll || modeChanged || page != _page || pageChanges != _seenPageChanges)
		{
			_page = page;
			_seenPageChanges = pageChanges;
			_slotCount = Items::PagesAddAndRemove::Get().SlotCount(a_settings);
			_pageCount = Items::PagesAddAndRemove::Get().PageCount(a_settings);
			LayoutControlsHint(text, a_settings);
		}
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
		const auto pageCount = static_cast<std::size_t>(Items::PagesAddAndRemove::Get().PageCount(a_settings));
		for (std::size_t page = 0; page < pageCount; ++page)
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
		for (int slot = 0; slot < Core::kMaxSlots; ++slot)
		{
			if (View(slot).state != Core::SlotState::kEmpty)
			{
				return slot;
			}
		}
		return Core::kSlotNone;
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
		if (a_settings.enableItemSlotStacking)
		{
			AddItemSlotStackingStats(views);
		}
		if (views == _views)
		{
			return false;
		}
		_views = std::move(views);
		return true;
	}

	void Content::LayoutSlots(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings, const Skins::Skin &a_skin)
	{
		_emptyLabel = Measure(a_text, Translation::Translate("Empty"));
		_noSlotsLabel = Measure(a_text, Translation::Translate("No Slots"));
		Core::PerSlot<IconRequest> icons;
		for (std::size_t i = 0; i < _views.size(); ++i)
		{
			icons[i] = IconFor(_views[i], a_skin);
			_descriptions[i] = DescriptionFor(_views[i].description, !icons[i].Empty(), a_text, a_settings);
			LayoutSlotText(i, a_text, a_settings);
		}
		if (icons != _iconRequests)
		{
			_iconRequests = std::move(icons);
			++_iconChanges;
		}
	}

	void Content::LayoutSlotText(std::size_t a_slot, const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
	{
		const auto &view = _views[a_slot];
		auto &text = _text[a_slot];
		text.title.clear();
		text.status = {};
		text.hand = {};
		text.equipped = {};
		if (a_settings.showSlotName)
		{
			const float size = static_cast<float>(a_settings.slotNameTextSize);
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

	void Content::LayoutKeys(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
	{
		const bool show = a_settings.showSlotKeys && (!_gamepad || a_settings.showSlotKeysOnController);
		for (std::size_t i = 0; i < _text.size(); ++i)
		{
			_text[i].key = show ? Measure(a_text, SlotKeyText(a_settings, i)) : TextLine{};
		}
	}

	void Content::LayoutControlsHint(const Graphics::TextMeasure &a_text, const Config::Settings &a_settings)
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
			label.widthPerPixel = std::max(label.widthPerPixel, other.widthPerPixel);
		}
		return label;
	}
}
