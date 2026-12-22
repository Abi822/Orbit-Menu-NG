#include "Config/SettingsMenu/MenuFrameworkPageSlowMotion.h"
#include <SKSEMenuFramework.h>
#include "Translation/Translation.h"

namespace Orbit::Config::SettingsMenu
{
	void MenuFrameworkPageSlowMotion::Draw()
	{
		using namespace ImGuiMCP;
		SeparatorText(Translation::Translate("Slow Motion"));
		Check("Enable Slow Motion##orbit", _settings.enableSlowMotion);
		Slider("Time Speed##orbit", _settings.slowMotionTimeSpeed, Settings::kMinSlowMotionTimeSpeed, Settings::kMaxSlowMotionTimeSpeed, "%.2f",
			   "I do not recommend lower than 0.30, it can mess up physics and mods like HDT-SMP.");
		Slider("Fade In##orbit", _settings.slowMotionFadeIn, Settings::kMinSlowMotionFade, Settings::kMaxSlowMotionFade, "%.2f s", "0 is off");
		Slider("Fade Out##orbit", _settings.slowMotionFadeOut, Settings::kMinSlowMotionFade, Settings::kMaxSlowMotionFade, "%.2f s", "0 is off");

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Slow Motion To Defaults##orbit")))
		{
			_settings.CopySlowMotion(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
