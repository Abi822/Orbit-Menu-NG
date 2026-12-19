#include "Config/SettingsMenu/MenuFrameworkPageSettings.h"
#include <SKSEMenuFramework.h>
#include "Input/InputManager.h"
#include "Integration/I4/Icons.h"
#include "Integration/ImGuiIcons/KeyIcons.h"
#include "Items/PagesAddAndRemove.h"
#include "Items/SlotStore.h"
#include "Translation/Translation.h"

namespace Orbit::Config::SettingsMenu
{
	void MenuFrameworkPageSettings::Draw()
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
		Check("Use Right Stick on Controller##orbit", _settings.useRightStick);
		Slider("Mouse Sensitivity##orbit", _settings.mouseSensitivity, Settings::kMinSensitivity, Settings::kMaxSensitivity, "%.2f",
			   "The lower it is, the more you have to move the mouse sideways to swing over to the next slot.");
		Slider("Mouse DPI##orbit", _settings.mouseDPI, Settings::kMinMouseDPI, Settings::kMaxMouseDPI,
			   "Mouse DPI, also known as deadzone, is how far the mouse has to move from the middle before the first slot is highlighted.\n"
			   "Makes sure a small bump when you press the key doesn't highlight anything.\n"
			   "The lower it is, the more you have to move the mouse, so slots are less likely to be highlighted by accident.");

		NewLine();
		SeparatorText(Translation::Translate("Slots"));
		const bool enabled = _settings.enableSlotAndPageRemoval;
		Check("Enable Slot and Page Removal##orbit", _settings.enableSlotAndPageRemoval);
		if (_settings.enableSlotAndPageRemoval && !enabled)
		{
			Items::PagesAddAndRemove::Get().Reset(_settings);
		}
		if (_settings.enableSlotAndPageRemoval)
		{
			TextDisabled("%s", Translation::Translate("To add a slot, make sure nothing is highlighted. Remove takes away a slot, and Add Page adds a new page."));
			KeyRow("Add:", Input::kBindingAdd);
			KeyRow("Remove:", Input::kBindingRemove);
			KeyRow("Add Page:", Input::kBindingAddPage);
			Check("Empty Pages by Default##orbit", _settings.emptyPagesByDefault);
		}
		Check("Enable More Slots##orbit", _settings.enableMoreSlots);
		if (_settings.enableMoreSlots)
		{
			Number("Number of Slots##orbit", _settings.numberOfSlots, Settings::kMinNumberOfSlots, Settings::kMaxNumberOfSlots);
		}
		else
		{
			TextDisabled("%s", Translation::Translate("Hover over an item in the Inventory menu or a spell in the Magic menu, then press a slot key to assign it."));
		}
		const float fontSize = GetFontSize();
		const auto slots = Items::SlotStore::Get().Snapshot();
		const int slotCount = Items::PagesAddAndRemove::Get().SlotCount(_settings);
		for (int i = 0; i < slotCount; ++i)
		{
			const auto &slot = slots[static_cast<std::size_t>(i)];
			Text("%s %d", Translation::Translate("Slot"), i + 1);
			SameLine(fontSize * 4.0f);
			if (slot.IsEmpty())
			{
				TextDisabled("%s", Translation::Translate("Empty"));
			}
			else
			{
				Text("%s", slot.name.c_str());
			}
			SameLine(fontSize * 18.0f);
			if (_settings.enableMoreSlots)
			{
				Dummy({0.0f, GetFrameHeight()});
			}
			else
			{
				KeyButtons(i);
			}
			if (!slot.IsEmpty())
			{
				SameLine();
				if (Button(std::format("{}##orbit_clear_{}", Translation::Translate("Clear"), i).c_str()))
				{
					Items::SlotStore::Get().Clear(i);
				}
			}
		}
		if (Button(Label("Clear All##orbit")))
		{
			Items::SlotStore::Get().ReplaceAll({});
		}

		NewLine();
		SeparatorText(Translation::Translate("Slot Controls"));
		Check("Release to equip##orbit", _settings.releaseToEquip, "Letting go of the Orbit Menu key will equip the last highlighted slot.\n"
																   "It's off by default because just opening the menu to look could accidentally equip or use something.");
		KeyRow("Equip in left hand:", Input::kBindingLeftHand);
		KeyRow("Equip in right hand:", Input::kBindingRightHand);
		KeyRow("Swap hands:", Input::kBindingSwapHands);

		NewLine();
		SeparatorText("I4 (Inventory Interface Information Injector)");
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
				SetTooltip("%s", Translation::Translate("Inventory Interface Information Injector not installed!"));
			}
		}

		SeparatorText("ImGui Icons");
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
				SetTooltip("%s", Translation::Translate("ImGui Icons not installed!"));
			}
		}

		SeparatorText(Translation::Translate("Messages"));
		Check("Show HUD messages##orbit", _settings.showHudMessages);

		SeparatorText("");
		Spacing();
		if (Button(Label("Reset Settings To Defaults##orbit")))
		{
			Input::InputManager::Get().CancelKeyCapture();
			Settings defaults = SettingsStore::Get().Defaults();
			defaults.CopyDisplay(_settings);
			defaults.CopyPages(_settings);
			defaults.CopyQuickSlotCycle(_settings);
			defaults.CopySlowMotion(_settings);
			_settings = defaults;
			RequestSave();
		}
	}
}
