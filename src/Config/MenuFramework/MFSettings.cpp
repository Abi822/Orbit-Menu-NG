#include "Config/MenuFramework/MFSettings.h"
#include <SKSEMenuFramework.h>
#include "Config/MenuFramework/PageAnimation.h"
#include "Config/MenuFramework/PageControlsHint.h"
#include "Config/MenuFramework/PageDisplay.h"
#include "Config/MenuFramework/PageItemDescription.h"
#include "Config/MenuFramework/PageItemSlotStacking.h"
#include "Config/MenuFramework/PagePages.h"
#include "Config/MenuFramework/PagePointer.h"
#include "Config/MenuFramework/PageSettings.h"
#include "Config/MenuFramework/PageSlot.h"
#include "Config/MenuFramework/PageSlowMotion.h"
#include "Config/Settings.h"
#include "Input/InputManager.h"
#include "Items/PagesAddAndRemove.h"
#include "Translation/Translation.h"
#include "UI/OrbitMenu/OrbitRenderer.h"

namespace Orbit::Config::MenuFramework
{
	void __stdcall MFSettings::RenderSettings()
	{
		Get().Render<PageSettings>();
	}

	void __stdcall MFSettings::RenderDisplay()
	{
		Get().Render<PageDisplay>();
	}

	void __stdcall MFSettings::RenderSlot()
	{
		Get().Render<PageSlot>();
	}

	void __stdcall MFSettings::RenderItemDescription()
	{
		Get().Render<PageItemDescription>();
	}

	void __stdcall MFSettings::RenderPointer()
	{
		Get().Render<PagePointer>();
	}

	void __stdcall MFSettings::RenderControlsHint()
	{
		Get().Render<PageControlsHint>();
	}

	void __stdcall MFSettings::RenderPages()
	{
		Get().Render<PagePages>();
	}

	void __stdcall MFSettings::RenderItemSlotStacking()
	{
		Get().Render<PageItemSlotStacking>();
	}

	void __stdcall MFSettings::RenderSlowMotion()
	{
		Get().Render<PageSlowMotion>();
	}

	void __stdcall MFSettings::RenderAnimation()
	{
		Get().Render<PageAnimation>();
	}

	void MFSettings::OnMenuOpened()
	{
		const Settings settings = SettingsStore::Get().Snapshot();
		if (settings.enableSlotAndPageRemoval)
		{
			Items::PagesAddAndRemove::Get().LimitSlots(settings);
		}
	}

	void MFSettings::OnMenuClosed()
	{
		auto &self = Get();
		UI::OrbitMenu::OrbitRenderer::Get().SetPreview(false);
		Input::InputManager::Get().CancelKeyCapture();
		if (self._unsavedChanges.load())
		{
			self.SaveNow();
		}
	}

	MFSettings &MFSettings::Get()
	{
		static MFSettings instance;
		return instance;
	}

	template <class Page>
	void MFSettings::Render()
	{
		Settings settings = SettingsStore::Get().Snapshot();
		const Settings before = settings;
		Page page{settings};

		if (const auto captured = Input::InputManager::Get().TakeCapturedKey())
		{
			if (auto *key = MFBase::BoundKey(settings, {captured->binding, Input::IsGamepadBind(captured->code)}))
			{
				*key = captured->code;
				page.RequestSave();
			}
		}

		page.Draw();

		if (const auto status = Status(); !status.empty())
		{
			ImGuiMCP::TextDisabled("%s", status.c_str());
		}

		if (settings != before)
		{
			SettingsStore::Get().Set(settings);
			_unsavedChanges.store(true);
		}
		if (page.SaveRequested() && _unsavedChanges.load())
		{
			SaveNow();
		}
	}

	void MFSettings::SaveNow()
	{
		if (SettingsStore::Get().Save())
		{
			_unsavedChanges.store(false);
			SetStatus({});
		}
		else
		{
			SetStatus(Translation::Translate("Could not write the settings file - see OrbitMenu.log."));
		}
	}

	void MFSettings::SetStatus(std::string a_text)
	{
		std::scoped_lock lock{_statusLock};
		_status = std::move(a_text);
	}

	std::string MFSettings::Status() const
	{
		std::scoped_lock lock{_statusLock};
		return _status;
	}
}
