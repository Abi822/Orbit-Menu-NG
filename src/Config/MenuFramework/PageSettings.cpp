#include "Config/MenuFramework/PageSettings.h"
#include <SKSEMenuFramework.h>
#include "Input/InputManager.h"
#include "Integration/I4/Icons.h"
#include "Integration/ImGuiIcons/KeyIcons.h"
#include "Translation/Translation.h"

namespace Orbit::Config::MenuFramework
{
	void PageSettings::Draw()
	{
		using namespace ImGuiMCP;

		SeparatorText("Orbit Menu");
		KeyRow("Hold to open:", Input::kBindingActivation);
		KeyRow("Activate Orbit Menu with:", Input::kBindingActivationModifier);
		if (_settings.activationKey == Input::kKeyBindNone && _settings.gamepadActivationKey == Input::kKeyBindNone)
		{
			Text("%s", Translation::Translate("No key is bound, Orbit Menu can not be opened!"));
		}
		Check("Toggle Orbit Menu##orbit", _settings.toggleOrbitMenu);
		Check("Use Right Thumb Stick on Controller##orbit", _settings.useRightThumbStick);
		Slider("Mouse Sensitivity##orbit", _settings.mouseSensitivity, Settings::kMinMouseSensitivity, Settings::kMaxMouseSensitivity, "%.2f");
		Slider("Item Description to Slot Distance##orbit", _settings.itemDescriptionToSlotDistance, Settings::kMinItemDescriptionToSlotDistance, Settings::kMaxItemDescriptionToSlotDistance,
			   "How far you have to move your mouse from the center of the Item Description before a Slot gets highlighted.");
		Slider("Slot to Slot Distance##orbit", _settings.slotToSlotDistance, Settings::kMinSlotToSlotDistance, Settings::kMaxSlotToSlotDistance,
			   "How far you have to move your mouse sideways to go from one Slot to the next Slot.");

		NewLine();
		SeparatorText(Translation::Translate("Integrations"));
		if (Integration::I4::Icons::IsInstalled())
		{
			Check("Use I4 icons##orbit", _settings.useI4);
		}
		else
		{
			bool unavailable = false;
			BeginDisabled();
			Checkbox(Label("Use I4 icons##orbit"), &unavailable);
			EndDisabled();
			if (IsItemHovered(ImGuiMCP::ImGuiHoveredFlags_AllowWhenDisabled))
			{
				SetTooltip("%s", Translation::Translate("Inventory Interface Information Injector not installed."));
			}
		}

		if (Integration::ImGuiIcons::KeyIcons::IsInstalled(_settings.imGuiIconsPath))
		{
			Check("Use ImGui Icons##orbit", _settings.useImGuiIcons);
		}
		else
		{
			bool unavailable = false;
			BeginDisabled();
			Checkbox(Label("Use ImGui Icons##orbit"), &unavailable);
			EndDisabled();
			if (IsItemHovered(ImGuiMCP::ImGuiHoveredFlags_AllowWhenDisabled))
			{
				SetTooltip("%s", Translation::Translate("ImGui Icons not installed."));
			}
		}

		NewLine();
		SeparatorText(Translation::Translate("Messages"));
		Check("Show HUD messages##orbit", _settings.showHudMessages);

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Settings To Defaults##orbit")))
		{
			Input::InputManager::Get().CancelKeyCapture();
			_settings.CopySettings(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
