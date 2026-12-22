#include "Config/MenuFramework/PagePointer.h"
#include <SKSEMenuFramework.h>
#include "Translation/Translation.h"

namespace Orbit::Config::MenuFramework
{
	void PagePointer::Draw()
	{
		using namespace ImGuiMCP;
		SeparatorText(Translation::Translate("Pointer"));
		Check("Show Pointer##orbit", _settings.showPointer);
		Color("Pointer Color##orbit", _settings.pointerColor);
		Number("Pointer Size##orbit", _settings.pointerSize, Settings::kMinPointerSize, Settings::kMaxPointerSize);
		Number("Pointer Distance##orbit", _settings.pointerDistance, Settings::kMinPointerDistance, Settings::kMaxPointerDistance);
		Slider("Pointer Rotation##orbit", _settings.pointerRotation, Settings::kMinPointerRotation, Settings::kMaxPointerRotation);

		Spacing();
		SeparatorText("");
		if (Button(Label("Reset Pointer To Defaults##orbit")))
		{
			_settings.CopyPointer(SettingsStore::Get().Defaults());
			RequestSave();
		}
	}
}
