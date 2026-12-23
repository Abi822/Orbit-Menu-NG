#include "Config/MenuFramework/PageAnimation.h"
#include <SKSEMenuFramework.h>
#include "Translation/Translation.h"

namespace Orbit::Config::MenuFramework
{
	void PageAnimation::Draw()
	{
		using namespace ImGuiMCP;
		SeparatorText(Translation::Translate("Animation"));
		Slider("Animation Speed##orbit", _settings.animationSpeed, Settings::kMinAnimationSpeed, Settings::kMaxAnimationSpeed, "%.2f",
			   "Set to 0 to turn Animation off.");

		NewLine();
		SeparatorText(Translation::Translate("Opening and Closing"));
		Slider("Opening Time##orbit", _settings.openingTime, Settings::kMinAnimationTime, Settings::kMaxAnimationTime, "%.2f s");
		Slider("Menu Size When Opening##orbit", _settings.menuSizeWhenOpening, Settings::kMinAnimationSize, Settings::kMaxAnimationSize, "%.2f");
		Slider("Closing Time##orbit", _settings.closingTime, Settings::kMinAnimationTime, Settings::kMaxAnimationTime, "%.2f s");
		Slider("Menu Size When Closing##orbit", _settings.menuSizeWhenClosing, Settings::kMinAnimationSize, Settings::kMaxAnimationSize, "%.2f");

		NewLine();
		SeparatorText(Translation::Translate("Highlight"));
		Slider("Highlight Speed##orbit", _settings.highlightSpeed, Settings::kMinHighlightSpeed, Settings::kMaxHighlightSpeed, "%.1f");
		Slider("Highlighted Slot Size##orbit", _settings.highlightedSlotSize, Settings::kMinHighlightedSlotSize, Settings::kMaxHighlightedSlotSize, "%.2f");
		Number("Highlighted Slot Offset X##orbit", _settings.highlightedSlotOffsetX, Settings::kMinSlotPosition, Settings::kMaxSlotPosition);
		Number("Highlighted Slot Offset Y##orbit", _settings.highlightedSlotOffsetY, Settings::kMinSlotPosition, Settings::kMaxSlotPosition);
		Number("Highlighted Slot Border Width##orbit", _settings.highlightedSlotBorderWidth, Settings::kMinHighlightedSlotBorderWidth, Settings::kMaxHighlightedSlotBorderWidth);
		Slider("Slot Icon Brightness##orbit", _settings.slotIconBrightness, Settings::kMinSlotIconBrightness, Settings::kMaxSlotIconBrightness, "%.2f");
		Number("Release To Equip Highlight##orbit", _settings.releaseToEquipHighlight, Settings::kMinReleaseToEquipHighlight, Settings::kMaxReleaseToEquipHighlight);

		NewLine();
		SeparatorText(Translation::Translate("Smooth Animation"));
		Check("Enable Smooth Animation##orbit", _settings.enableSmoothAnimation, "Does a little work every frame while it's on.");
		Slider("Smooth Animation Time##orbit", _settings.smoothAnimationTime, Settings::kMinAnimationTime, Settings::kMaxAnimationTime, "%.2f s");
		Slider("Smooth Animation Spread##orbit", _settings.smoothAnimationSpread, Settings::kMinSmoothAnimationSpread, Settings::kMaxSmoothAnimationSpread, "%.2f");

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Animation To Defaults##orbit")))
		{
			_settings.CopyAnimation(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
