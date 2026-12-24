#include "Config/MenuFramework/PageSlot.h"
#include <SKSEMenuFramework.h>
#include "Input/InputManager.h"
#include "Items/Pages.h"
#include "Items/PagesAddAndRemove.h"
#include "Items/SlotStore.h"
#include "Translation/Translation.h"

namespace Orbit::Config::MenuFramework
{
	void PageSlot::Draw()
	{
		using namespace ImGuiMCP;
		SeparatorText(Translation::Translate("Default Slot Limit"));
		Number("Number of Slots##orbit", _settings.numberOfSlots, Settings::kMinNumberOfSlots, Settings::kMaxNumberOfSlots);
		NewLine();

		SeparatorText(Translation::Translate("Slots"));
		TextDisabled("%s", Translation::Translate("Hover over an item in Inventory menu or in Magic menu, then press on a Slot to assign it."));
		const float fontSize = GetFontSize();
		const auto slots = Items::SlotStore::Get().Snapshot();
		const int slotCount = Items::Pages::Get().SlotCount(_settings);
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
		KeyRow("Equip in right hand:", Input::kBindingRightHand);
		KeyRow("Swap hands:", Input::kBindingSwapHands);

		NewLine();
		SeparatorText(Translation::Translate("Slot and Page Removal"));
		const bool enabled = _settings.enableSlotAndPageRemoval;
		Check("Enable Slot and Page Removal##orbit", _settings.enableSlotAndPageRemoval, "Enabling this setting Default Slot Limit will no longer add/remove slots");
		if (_settings.enableSlotAndPageRemoval && !enabled)
		{
			Items::PagesAddAndRemove::Get().Reset(_settings);
		}
		if (_settings.enableSlotAndPageRemoval)
		{
			Check("Show Slot and Page Removal in Controls Hint##orbit", _settings.showSlotAndPageRemovalInControlsHint);
			Check("Show Empty Pages by Default##orbit", _settings.showEmptyPagesByDefault);
			TextDisabled("%s", Translation::Translate("To add a Slot, open the Inventory or Magic menu with nothing highlighted. Remove removes a Slot, Add Page adds a new page."));
			KeyRow("Add:", Input::kBindingAdd);
			KeyRow("Remove:", Input::kBindingRemove);
			KeyRow("Add Page:", Input::kBindingAddPage);
			if (Button(Label("Remove All Slots##orbit")))
			{
				Items::PagesAddAndRemove::Get().RemoveAllSlots();
			}
		}

		NewLine();
		SeparatorText(Translation::Translate("Automatically Equip Highlighted Slot on Release"));
		Check("Release To Equip##orbit", _settings.releaseToEquip, "Closing Orbit Menu will equip the last highlighted Slot.");

		NewLine();
		SeparatorText(Translation::Translate("Slot"));
		Check("Show Slot Name##orbit", _settings.showSlotName);
		Check("Show Slot Key##orbit", _settings.showSlotKeys);
		Check("Show Slot Key if a controller is detected##orbit", _settings.showSlotKeysOnController);
		Check("Show Hand##orbit", _settings.showHand);
		Check("Show Equipped##orbit", _settings.showEquipped);
		Check("Show Slot Empty##orbit", _settings.showSlotEmpty);
		Check("Show Slot Glow##orbit", _settings.showSlotGlow);
		Check("Show Slot Background##orbit", _settings.showSlotBackground);
		Color("Slot Color##orbit", _settings.slotColor);
		Color("Slot Key Background Color##orbit", _settings.slotKeyBackgroundColor);
		Color("Slot Glow Color##orbit", _settings.slotGlowColor);
		Number("Slot Size##orbit", _settings.slotSize, Settings::kMinSlotSize, Settings::kMaxSlotSize, 2);
		Number("Slot Icon Size##orbit", _settings.slotIconSize, Settings::kMinSlotIconSize, Settings::kMaxSlotIconSize, 2);
		Text("%s", Translation::Translate("Slot Icon Position"));
		Number("X##orbit_slot_icon_x", _settings.slotIconX, Settings::kMinSlotPosition, Settings::kMaxSlotPosition);
		Number("Y##orbit_slot_icon_y", _settings.slotIconY, Settings::kMinSlotPosition, Settings::kMaxSlotPosition);
		Text("%s", Translation::Translate("Slot Name Position"));
		Number("X##orbit_slot_name_x", _settings.slotNameX, Settings::kMinSlotPosition, Settings::kMaxSlotPosition);
		Number("Y##orbit_slot_name_y", _settings.slotNameY, Settings::kMinSlotPosition, Settings::kMaxSlotPosition);
		Number("Slot Distance##orbit", _settings.slotDistance, Settings::kMinSlotDistance, Settings::kMaxSlotDistance, 5);
		Choice("Slot Key Position##orbit", _settings.slotKeyPosition, Settings::kLastSlotKeyPosition);
		Choice("Hand Position##orbit", _settings.handPosition, Settings::kLastHandPosition);
		Choice("Equipped Position##orbit", _settings.equippedPosition, Settings::kLastEquippedPosition);

		NewLine();
		SeparatorText(Translation::Translate("Text"));
		Text("%s", Translation::Translate("Slot Name"));
		Number("##orbit_slot_name_size", _settings.slotNameTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Color("##orbit_slot_name_color", _settings.slotNameColor);
		Spacing();
		Text("%s", Translation::Translate("Slot Empty"));
		Number("##orbit_slot_empty_size", _settings.slotEmptyTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Color("##orbit_slot_empty_color", _settings.slotEmptyColor);
		Spacing();
		Text("%s", Translation::Translate("No Slots"));
		Number("##orbit_no_slots_size", _settings.noSlotsTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Color("##orbit_no_slots_color", _settings.noSlotsColor);
		Spacing();
		Text("%s", Translation::Translate("Slot Key"));
		Number("##orbit_slot_key_size", _settings.slotKeyTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Color("##orbit_slot_key_color", _settings.slotKeyColor);
		Spacing();
		Text("%s", Translation::Translate("Hand"));
		Number("##orbit_hand_size", _settings.handTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Color("##orbit_hand_color", _settings.handColor);
		Spacing();
		Text("%s", Translation::Translate("Equipped"));
		Number("##orbit_equipped_size", _settings.equippedTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Color("##orbit_equipped_color", _settings.equippedColor);

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Slot To Defaults##orbit")))
		{
			Input::InputManager::Get().CancelKeyCapture();
			_settings.CopySlot(SettingsStore::Get().Defaults());
			RequestSave();
		}

		if (!_settings.enableSlotAndPageRemoval && enabled)
		{
			Items::Pages::Get().LeaveHiddenPage(_settings);
		}
	}
}
