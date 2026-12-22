#include "Config/MenuFramework/PageItemDescription.h"
#include <SKSEMenuFramework.h>
#include "Translation/Translation.h"

namespace Orbit::Config::MenuFramework
{
	void PageItemDescription::Draw()
	{
		using namespace ImGuiMCP;
		SeparatorText(Translation::Translate("Item Description"));
		Check("Show Last Equipped Item##orbit", _settings.showLastEquippedItem);
		Check("Show Item Description##orbit", _settings.showItemDescription);
		Check("Show Item Icon Description##orbit", _settings.showItemIconDescription);
		Check("Show Item Description Background##orbit", _settings.showItemDescriptionBackground);
		Check("Show Item Description Background Only Highlighted##orbit", _settings.showItemDescriptionBackgroundOnHighlight);
		if (_settings.showLastEquippedItem && _settings.showItemDescriptionBackground && _settings.showItemDescriptionBackgroundOnHighlight)
		{
			Check("Show Last Equipped Item Background##orbit", _settings.showLastEquippedItemBackground);
		}
		Color("Item Description Background Color##orbit", _settings.itemDescriptionBackgroundColor);
		Number("Item Description Background Size##orbit", _settings.itemDescriptionBackgroundSize, Settings::kMinItemDescriptionBackgroundSize, Settings::kMaxItemDescriptionBackgroundSize, 2);
		Number("Item Icon Description Size##orbit", _settings.itemIconDescriptionSize, Settings::kMinItemIconDescriptionSize, Settings::kMaxItemIconDescriptionSize);

		NewLine();
		SeparatorText(Translation::Translate("Static Item Description"));
		Check("Use Static Item Description##orbit", _settings.staticItemDescription);
		if (_settings.staticItemDescription)
		{
			Text("%s", Translation::Translate("Icon"));
			Number("X##orbit_icon_x", _settings.itemIconDescriptionX, Settings::kMinItemDescriptionPosition, Settings::kMaxItemDescriptionPosition);
			Number("Y##orbit_icon_y", _settings.itemIconDescriptionY, Settings::kMinItemDescriptionPosition, Settings::kMaxItemDescriptionPosition);
			Text("%s", Translation::Translate("Title"));
			Number("X##orbit_title_x", _settings.itemDescriptionTitleX, Settings::kMinItemDescriptionPosition, Settings::kMaxItemDescriptionPosition);
			Number("Y##orbit_title_y", _settings.itemDescriptionTitleY, Settings::kMinItemDescriptionPosition, Settings::kMaxItemDescriptionPosition);
			Number("Width##orbit_title_width", _settings.itemDescriptionTitleWidth, Settings::kMinItemDescriptionWidth, Settings::kMaxItemDescriptionWidth, 2);
			Text("%s", Translation::Translate("Description"));
			Number("X##orbit_description_x", _settings.itemDescriptionTextX, Settings::kMinItemDescriptionPosition, Settings::kMaxItemDescriptionPosition);
			Number("Y##orbit_description_y", _settings.itemDescriptionTextY, Settings::kMinItemDescriptionPosition, Settings::kMaxItemDescriptionPosition);
			Number("Width##orbit_description_width", _settings.itemDescriptionWidth, Settings::kMinItemDescriptionWidth, Settings::kMaxItemDescriptionWidth, 2);
			Slider("Line Spacing##orbit_description_line_spacing", _settings.itemDescriptionLineSpacing, Settings::kMinItemDescriptionLineSpacing, Settings::kMaxItemDescriptionLineSpacing, "%.2f");
			Check("Follow Title##orbit_description_follow_title", _settings.itemDescriptionTextFollowsTitle, "When the title is too wide to fit on a single line, the description moves down so they don't overlap.");
		}

		NewLine();
		SeparatorText(Translation::Translate("Text"));
		Text("%s", Translation::Translate("Item Description"));
		Number("Title##orbit_item_title_size", _settings.itemDescriptionTitleTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Number("Description##orbit_item_description_size", _settings.itemDescriptionTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Color("##orbit_item_description_color", _settings.itemDescriptionColor);

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Item Description To Defaults##orbit")))
		{
			_settings.CopyItemDescription(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
