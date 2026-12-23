#include "UI/OrbitMenu/Content/Content.h"
#include "Items/Pages.h"
#include "Items/PagesAddAndRemove.h"

namespace Orbit::UI::OrbitMenu
{
	void Content::Refresh(ImFont &a_font, const Config::Settings &a_settings, bool a_settingsChanged, const Skins::Skin &a_skin, const MenuInput &a_input)
	{
		const Graphics::TextMeasure text{a_font};
		const bool refreshAll = a_settingsChanged || &a_font != _font;
		_font = &a_font;
		if (a_settingsChanged)
		{
			_colors = Palette::Make(a_settings);
		}

		const bool slotsChanged = a_input.open && DescribeSlots(a_settings, a_input.justOpened || a_settingsChanged);
		if (refreshAll || slotsChanged || a_skin.ChangeCount() != _seenSkinChanges)
		{
			_seenSkinChanges = a_skin.ChangeCount();
			RefreshSlots(text, a_settings, a_skin);
		}

		const bool modeChanged = a_input.gamepad != _gamepad || a_input.assign != _assign;
		if (refreshAll || modeChanged)
		{
			_gamepad = a_input.gamepad;
			_assign = a_input.assign;
			RefreshSlotKeys(text, a_settings);
		}

		const int page = a_settings.enablePages ? Items::Pages::Get().Current() : Core::kFirstPage;
		const auto pageChanges = Items::PagesAddAndRemove::Get().ChangeCount();
		if (refreshAll || modeChanged || page != _page || pageChanges != _seenPageChanges)
		{
			_page = page;
			_seenPageChanges = pageChanges;
			_slotCount = Items::Pages::Get().SlotCount(a_settings);
			_pageCount = Items::Pages::Get().PageCount(a_settings);
			RefreshControlsHint(text, a_settings);
		}
	}

	TextLine Content::Measure(const Graphics::TextMeasure &a_text, std::string a_line)
	{
		constexpr float kMeasureSize = 32.0f;
		const float width = a_text.Width(kMeasureSize, a_line);
		return {std::move(a_line), width / kMeasureSize};
	}
}
