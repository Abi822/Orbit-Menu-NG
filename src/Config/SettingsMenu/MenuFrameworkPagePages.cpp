#include "Config/SettingsMenu/MenuFrameworkPagePages.h"
#include <SKSEMenuFramework.h>
#include "Input/InputManager.h"
#include "Items/Pages.h"
#include "Items/PagesAddAndRemove.h"
#include "Items/ItemSlotStacking.h"
#include "Translation/Translation.h"

namespace Orbit::Config::SettingsMenu
{
	void MenuFrameworkPagePages::Draw()
	{
		using namespace ImGuiMCP;
		const bool enabled = _settings.enablePages;
		const auto numberOfPages = _settings.numberOfPages;

		SeparatorText(Translation::Translate("Pages"));
		Check("Enable Pages##orbit", _settings.enablePages, "Page 2 and beyond are not saved while Pages is off or decreased.");
		Check("Show Pages in Controls Hint##orbit", _settings.showPagesInControlsHint);
		if (_settings.enableSlotAndPageRemoval)
		{
			int pageCount = Items::PagesAddAndRemove::Get().PageCount(_settings);
			Number("Number of Pages##orbit", pageCount, Core::kOnePage, Settings::kMaxNumberOfPages);
			Items::PagesAddAndRemove::Get().SetPageCount(pageCount, _settings);
		}
		else
		{
			Number("Number of Pages##orbit", _settings.numberOfPages, Settings::kMinNumberOfPages, Settings::kMaxNumberOfPages);
		}
		KeyRow("Next Page:", Input::kBindingNextPage);
		KeyRow("Previous Page:", Input::kBindingPreviousPage);

		NewLine();
		SeparatorText(Translation::Translate("Page Indicator"));
		Check("Show Page Indicator##orbit", _settings.showPageIndicator);
		Text("%s", Translation::Translate("Position"));
		Number("X##orbit_page_indicator_x", _settings.pageIndicatorX, Settings::kMinPosition, Settings::kMaxPosition, 5);
		Number("Y##orbit_page_indicator_y", _settings.pageIndicatorY, Settings::kMinPosition, Settings::kMaxPosition, 5);
		Slider("Rotation##orbit_page_indicator_rotation", _settings.pageIndicatorRotation, Settings::kMinPageIndicatorRotation, Settings::kMaxPageIndicatorRotation);
		Number("Columns##orbit_page_indicator_columns", _settings.pageIndicatorColumns, Settings::kMinPageIndicatorColumns, Settings::kMaxNumberOfPages);
		Number("Spacing##orbit_page_indicator_spacing", _settings.pageIndicatorSpacing, Settings::kMinPageIndicatorSpacing, Settings::kMaxPageIndicatorSpacing);
		Number("Size##orbit_page_indicator_size", _settings.pageIndicatorSize, Settings::kMinPageIndicatorSize, Settings::kMaxPageIndicatorSize);
		Color("Active Color##orbit_page_indicator_active_color", _settings.pageIndicatorActiveColor);
		Color("Inactive Color##orbit_page_indicator_inactive_color", _settings.pageIndicatorInactiveColor);

		Spacing();
		SeparatorText("");
		if (Button(Label("Clear All Pages##orbit")))
		{
			Items::Pages::Get().ClearExtraPages();
			Items::ItemSlotStacking::Get().ClearExtraPages();
		}
		Tooltip("Only clears from page 2 and beyond. Page 1 is kept.");
		Spacing();
		if (Button(Label("Reset Pages To Defaults##orbit")))
		{
			Input::InputManager::Get().CancelKeyCapture();
			_settings.CopyPages(SettingsStore::Get().Defaults());
			RequestSave();
		}
		Tooltip("Page 2 and beyond are not saved while Pages is off or decreased.");

		if (_settings.enablePages != enabled || _settings.numberOfPages != numberOfPages)
		{
			Items::Pages::Get().LeaveHiddenPage(_settings);
		}
	}
}
