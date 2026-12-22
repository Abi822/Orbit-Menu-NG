#include "Integration/MenuFramework/Bridge.h"
#include <SKSEMenuFramework.h>
#include "Config/MenuFramework/MFSettings.h"
#include "Input/InputManager.h"
#include "Translation/Translation.h"

namespace Orbit::Integration::MenuFramework
{
	static bool __stdcall OnInputEvent(RE::InputEvent *a_event)
	{
		return Input::InputManager::Get().ProcessCaptureEvent(a_event);
	}

	static void __stdcall OnFrameworkEvent(SKSEMenuFramework::Model::EventType a_type)
	{
		if (a_type == SKSEMenuFramework::Model::EventType::kOpenMenu)
		{
			Config::MenuFramework::MFSettings::OnMenuOpened();
		}
		else if (a_type == SKSEMenuFramework::Model::EventType::kCloseMenu)
		{
			Config::MenuFramework::MFSettings::OnMenuClosed();
		}
	}

	void Install()
	{
		if (!GetMenuFrameworkModule())
		{
			logger::warn("SKSE Menu Framework is not installed.");
			return;
		}

		logger::info("SKSE Menu Framework found version {}", SKSEMenuFramework::GetMenuFrameworkVersion());
		SKSEMenuFramework::SetSection("Orbit Menu");
		SKSEMenuFramework::AddSectionItem(Translation::Translate("Settings"), Config::MenuFramework::MFSettings::RenderSettings);
		SKSEMenuFramework::AddSectionItem(Translation::Translate("Display"), Config::MenuFramework::MFSettings::RenderDisplay);
		SKSEMenuFramework::AddSectionItem(Translation::Translate("Slot"), Config::MenuFramework::MFSettings::RenderSlot);
		SKSEMenuFramework::AddSectionItem(Translation::Translate("Item Description"), Config::MenuFramework::MFSettings::RenderItemDescription);
		SKSEMenuFramework::AddSectionItem(Translation::Translate("Pointer"), Config::MenuFramework::MFSettings::RenderPointer);
		SKSEMenuFramework::AddSectionItem(Translation::Translate("Controls Hint"), Config::MenuFramework::MFSettings::RenderControlsHint);
		SKSEMenuFramework::AddSectionItem(Translation::Translate("Pages"), Config::MenuFramework::MFSettings::RenderPages);
		SKSEMenuFramework::AddSectionItem(Translation::Translate("Item Slot Stacking"), Config::MenuFramework::MFSettings::RenderItemSlotStacking);
		SKSEMenuFramework::AddSectionItem(Translation::Translate("Slow Motion"), Config::MenuFramework::MFSettings::RenderSlowMotion);
		SKSEMenuFramework::AddSectionItem(Translation::Translate("Animation"), Config::MenuFramework::MFSettings::RenderAnimation);
		SKSEMenuFramework::AddInputEvent(OnInputEvent);
		SKSEMenuFramework::AddEvent(OnFrameworkEvent, 0.0f);
	}

	bool IsBlockingWindowOpen()
	{
		return SKSEMenuFramework::IsAnyBlockingWindowOpened();
	}
}
