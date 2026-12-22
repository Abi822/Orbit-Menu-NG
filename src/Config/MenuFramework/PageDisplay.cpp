#include "Config/MenuFramework/PageDisplay.h"
#include <SKSEMenuFramework.h>
#include "Translation/Translation.h"
#include "UI/OrbitMenu/OrbitRenderer.h"

namespace Orbit::Config::MenuFramework
{
	void PageDisplay::Draw()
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
			   "Set to 0 to turn Animation off.");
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

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Display To Defaults##orbit")))
		{
			_settings.CopyDisplay(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
