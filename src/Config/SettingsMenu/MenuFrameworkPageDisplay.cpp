#include "Config/SettingsMenu/MenuFrameworkPageDisplay.h"
#include <SKSEMenuFramework.h>
#include "Translation/Translation.h"
#include "UI/OrbitMenu/OrbitRenderer.h"

namespace Orbit::Config::SettingsMenu
{
	void MenuFrameworkPageDisplay::Draw()
	{
		using namespace ImGuiMCP;
		const bool preview = UI::OrbitMenu::OrbitRenderer::Get().IsPreviewing();
		if (RadioButton(Label("Show Orbit Menu in Background##orbit"), preview))
		{
			UI::OrbitMenu::OrbitRenderer::Get().SetPreview(!preview);
		}

		SeparatorText(Translation::Translate("Display"));
		Slider("Menu Size##orbit", _settings.orbitMenuScale, Settings::kMinOrbitMenuScale, Settings::kMaxOrbitMenuScale, "%.2f");
		Text("%s", Translation::Translate("Position"));
		Number("X##orbit_position_x", _settings.positionX, Settings::kMinPosition, Settings::kMaxPosition, 10);
		Number("Y##orbit_position_y", _settings.positionY, Settings::kMinPosition, Settings::kMaxPosition, 10);
		Number("Curve##orbit_curve", _settings.curve, Settings::kMinCurve, Settings::kMaxCurve, 5);
		Slider("Animation Speed##orbit", _settings.animationSpeed, Settings::kMinAnimationSpeed, Settings::kMaxAnimationSpeed, "%.2f",
			   "0 to turn off animations.");
		Color("Background Color##orbit", _settings.backgroundColor);
		if (_settings.advancedHighlightColors)
		{
			Color("Highlighted Slot Border Color##orbit", _settings.showSlotHighlightBorder, _settings.slotHighlightBorderColor);
			Color("Equipped Slot Ring Color##orbit", _settings.showSlotEquippedRing, _settings.slotEquippedRingColor);
			Color("Slot Border Color##orbit", _settings.showSlotBorder, _settings.slotBorderColor);
			Color("Slot Inner Ring Color##orbit", _settings.showSlotInnerRing, _settings.slotInnerRingColor);
			Color("Slot Key Border Color##orbit", _settings.showSlotKeyBorder, _settings.slotKeyBorderColor);
			Color("Item Description Highlight Color##orbit", _settings.showItemDescriptionHighlight, _settings.itemDescriptionHighlightColor);
			Color("Item Description Border Color##orbit", _settings.showItemDescriptionBorder, _settings.itemDescriptionBorderColor);
			Color("Item Description Inner Border Color##orbit", _settings.showItemDescriptionInnerBorder, _settings.itemDescriptionInnerBorderColor);
		}
		else
		{
			Color("Color##orbit", _settings.highlightColor);
		}
		Check("Advanced Colors##orbit", _settings.advancedHighlightColors);
		if (!_settings.advancedHighlightColors)
		{
			Check("Show Color##orbit", _settings.showHighlightColor);
		}
		Check("Show Background##orbit", _settings.showBackground);
		Check("Show the Controls Hint##orbit", _settings.showControlsHint);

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
		Check("Static Item Description##orbit", _settings.staticItemDescription);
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
		SeparatorText(Translation::Translate("Pointer"));
		Check("Show Pointer##orbit", _settings.showPointer);
		Color("Pointer Color##orbit", _settings.pointerColor);
		Number("Pointer Size##orbit", _settings.pointerSize, Settings::kMinPointerSize, Settings::kMaxPointerSize);
		Number("Pointer Distance##orbit", _settings.pointerDistance, Settings::kMinPointerDistance, Settings::kMaxPointerDistance);
		Slider("Pointer Rotation##orbit", _settings.pointerRotation, Settings::kMinPointerRotation, Settings::kMaxPointerRotation);

		NewLine();
		SeparatorText(Translation::Translate("Controls Hint"));
		Text("%s", Translation::Translate("Controls Hint Position"));
		Number("X##orbit_controls_hint_x", _settings.controlsHintX, Settings::kMinPosition, Settings::kMaxPosition, 5);
		Number("Y##orbit_controls_hint_y", _settings.controlsHintY, Settings::kMinPosition, Settings::kMaxPosition, 5);
		Number("Controls Hint Overflow Width##orbit", _settings.controlsHintOverflowWidth, Settings::kMinControlsHintOverflowWidth, Settings::kMaxControlsHintOverflowWidth, 10);
		Check("Show Controls Hint Background Color##orbit", _settings.showControlsHintBackgroundColor);
		Check("Show Controls Hint Button Color##orbit", _settings.showControlsHintButtonColor);
		Check("Show Controls Hint Icon Color##orbit", _settings.showControlsHintIconColor);
		Check("Show Controls Hint Inner Border##orbit", _settings.showControlsHintInnerBorder);
		Check("Use Controls Hint Border##orbit", _settings.useControlsHintBorder);
		Check("Use Controls Hint Rounded Background##orbit", _settings.useControlsHintRoundedBackground);
		Color("Controls Hint Background Color##orbit", _settings.controlsHintBackgroundColor);
		Color("Controls Hint Button Color##orbit", _settings.controlsHintButtonColor);
		Color("Controls Hint Icon Color##orbit", _settings.controlsHintIconColor);
		Color("Controls Hint Inner Border Color##orbit", _settings.controlsHintInnerBorderColor);
		Color("Controls Hint Border Color##orbit", _settings.controlsHintBorderColor);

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
		Text("%s", Translation::Translate("Item Description"));
		Number("Title##orbit_item_title_size", _settings.itemDescriptionTitleTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Number("Description##orbit_item_description_size", _settings.itemDescriptionTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Color("##orbit_item_description_color", _settings.itemDescriptionColor);
		Spacing();
		Text("%s", Translation::Translate("Controls Hint"));
		Number("##orbit_controls_hint_size", _settings.controlsHintTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Color("##orbit_controls_hint_color", _settings.controlsHintColor);

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Display To Defaults##orbit")))
		{
			_settings.CopyDisplay(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
