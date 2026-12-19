#include "Config/SettingsMenu/MenuFrameworkPageQuickSlotCycle.h"
#include <SKSEMenuFramework.h>
#include "Input/InputManager.h"
#include "Translation/Translation.h"

namespace Orbit::Config::SettingsMenu
{
	void MenuFrameworkPageQuickSlotCycle::Draw()
	{
		using namespace ImGuiMCP;
		SeparatorText(Translation::Translate("Quick Slot Cycle"));
		Check("Enable Quick Slot Cycle##orbit", _settings.enableQuickSlotCycle, "A max of 20 items can be put into each slot.");
		TextDisabled("%s", Translation::Translate("In the Inventory or Magic menu, Next Item adds an item to the highlighted slot and Previous Item removes it. In game they switch between the slot's items."));
		KeyRow("Next Item:", Input::kBindingNextItem);
		KeyRow("Previous Item:", Input::kBindingPreviousItem);

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Quick Slot Cycle To Defaults##orbit")))
		{
			Input::InputManager::Get().CancelKeyCapture();
			_settings.CopyQuickSlotCycle(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
