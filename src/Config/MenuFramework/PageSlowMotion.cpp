#include "Config/MenuFramework/PageSlowMotion.h"
#include <SKSEMenuFramework.h>
#include "Translation/Translation.h"

namespace Orbit::Config::MenuFramework
{
	void PageSlowMotion::Draw()
	{
		using namespace ImGuiMCP;
		SeparatorText(Translation::Translate("Slow Motion"));
		Check("Enable Slow Motion##orbit", _settings.enableSlowMotion);
		Slider("Time Speed##orbit", _settings.slowMotionTimeSpeed, Settings::kMinSlowMotionTimeSpeed, Settings::kMaxSlowMotionTimeSpeed, "%.2f",
			   "Lower than 0.30 Is not recommend, can mess up physics and mods like HDT-SMP.");
		Slider("Fade In##orbit", _settings.slowMotionFadeIn, Settings::kMinSlowMotionFade, Settings::kMaxSlowMotionFade, "%.2f s");
		Slider("Fade Out##orbit", _settings.slowMotionFadeOut, Settings::kMinSlowMotionFade, Settings::kMaxSlowMotionFade, "%.2f s");

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Slow Motion To Defaults##orbit")))
		{
			_settings.CopySlowMotion(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
