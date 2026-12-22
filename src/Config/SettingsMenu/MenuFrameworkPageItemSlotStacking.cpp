#include "Config/SettingsMenu/MenuFrameworkPageItemSlotStacking.h"
#include <SKSEMenuFramework.h>
#include "Input/InputManager.h"
#include "Translation/Translation.h"

namespace Orbit::Config::SettingsMenu
{
	void MenuFrameworkPageItemSlotStacking::Draw()
	{
		using namespace ImGuiMCP;
		SeparatorText(Translation::Translate("Item Slot Stacking"));
		Check("Enable Item Slot Stacking##orbit", _settings.enableItemSlotStacking, "A max of 20 items can be put into each Slot.");
		Check("Show Item Slot Stacking in Controls Hint##orbit", _settings.showItemSlotStackingInControlsHint);
		TextDisabled("%s", Translation::Translate("Assigning an item to a Slot that already has an item stacks it in that Slot. Next Item and Previous Item switch between a Slot's items."));
		KeyRow("Next Item:", Input::kBindingNextItem);
		KeyRow("Previous Item:", Input::kBindingPreviousItem);

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Item Slot Stacking To Defaults##orbit")))
		{
			Input::InputManager::Get().CancelKeyCapture();
			_settings.CopyItemSlotStacking(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
