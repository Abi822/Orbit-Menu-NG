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
		Slider("Mouse Sensitivity##orbit", _settings.mouseSensitivity, Settings::kMinMouseSensitivity, Settings::kMaxMouseSensitivity, "%.2f");
		Slider("Item Description to Slot Distance##orbit", _settings.itemDescriptionToSlotDistance, Settings::kMinItemDescriptionToSlotDistance, Settings::kMaxItemDescriptionToSlotDistance,
			   "How far you have to move your mouse from the center of the Item Description before a Slot gets highlighted.\n");
		Slider("Slot to Slot Distance##orbit", _settings.slotToSlotDistance, Settings::kMinSlotToSlotDistance, Settings::kMaxSlotToSlotDistance,
			   "How far you have to move your mouse sideways to go from one Slot to the next Slot.\n");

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
			Check("Show Slot and Page Removal in Controls Hint##orbit", _settings.showSlotAndPageRemovalInControlsHint);
			TextDisabled("%s", Translation::Translate("To add a Slot, open the Inventory or Magic menu with nothing highlighted. Remove removes a Slot, Add Page adds a new page."));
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
		TextDisabled("%s", Translation::Translate("Hover over an item in Inventory menu or in Magic menu, then press on a Slot to assign it."));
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
			KeyButtons(i);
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
		Check("Release to equip##orbit", _settings.releaseToEquip, "Closing Orbit Menu key will equip the last highlighted Slot.\n"
																   "Off by default because opening Orbit to look could accidentally equip or use an item.");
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
				SetTooltip("%s", Translation::Translate("Inventory Interface Information Injector not installed."));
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
				SetTooltip("%s", Translation::Translate("ImGui Icons not installed."));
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
			defaults.CopyItemSlotStacking(_settings);
			defaults.CopySlowMotion(_settings);
			_settings = defaults;
			RequestSave();
		}
	}
}
