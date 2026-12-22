#include "Config/MenuFramework/PageControlsHint.h"
#include <SKSEMenuFramework.h>
#include "Translation/Translation.h"

namespace Orbit::Config::MenuFramework
{
	void PageControlsHint::Draw()
	{
		using namespace ImGuiMCP;
		SeparatorText(Translation::Translate("Controls Hint"));
		Check("Show the Controls Hint##orbit", _settings.showControlsHint);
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
		Text("%s", Translation::Translate("Controls Hint"));
		Number("##orbit_controls_hint_size", _settings.controlsHintTextSize, Settings::kMinTextSize, Settings::kMaxTextSize);
		Color("##orbit_controls_hint_color", _settings.controlsHintColor);

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Controls Hint To Defaults##orbit")))
		{
			_settings.CopyControlsHint(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
