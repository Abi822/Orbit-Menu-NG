#include "Config/SettingsMenu/MenuFrameworkConfig.h"
#include <SKSEMenuFramework.h>
#include "Config/Settings.h"
#include "Config/SettingsMenu/MenuFrameworkPageDisplay.h"
#include "Config/SettingsMenu/MenuFrameworkPagePages.h"
#include "Config/SettingsMenu/MenuFrameworkPageQuickSlotCycle.h"
#include "Config/SettingsMenu/MenuFrameworkPageSettings.h"
#include "Config/SettingsMenu/MenuFrameworkPageSlowMotion.h"
#include "Input/InputManager.h"
#include "Translation/Translation.h"
#include "UI/OrbitMenu/OrbitRenderer.h"

namespace Orbit::Config::SettingsMenu
{
	MenuFrameworkConfig &MenuFrameworkConfig::Get()
	{
		static MenuFrameworkConfig instance;
		return instance;
	}

	template <class Page>
	void MenuFrameworkConfig::Render()
	{
		auto &store = SettingsStore::Get();
		auto &input = Input::InputManager::Get();
		Settings settings = store.Snapshot();
		const Settings before = settings;
		Page page{settings};

		if (const auto captured = input.TakeCapturedKey())
		{
			if (auto *key = MenuFrameworkBase::BoundKey(settings, {captured->binding, Input::IsGamepadBind(captured->code)}))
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
			store.Set(settings);
			_unsavedChanges.store(true);
		}
		if (page.SaveRequested() && _unsavedChanges.load())
		{
			SaveNow();
		}
	}

	void __stdcall MenuFrameworkConfig::RenderSettings()
	{
		Get().Render<MenuFrameworkPageSettings>();
	}

	void __stdcall MenuFrameworkConfig::RenderDisplay()
	{
		Get().Render<MenuFrameworkPageDisplay>();
	}

	void __stdcall MenuFrameworkConfig::RenderPages()
	{
		Get().Render<MenuFrameworkPagePages>();
	}

	void __stdcall MenuFrameworkConfig::RenderQuickSlotCycle()
	{
		Get().Render<MenuFrameworkPageQuickSlotCycle>();
	}

	void __stdcall MenuFrameworkConfig::RenderSlowMotion()
	{
		Get().Render<MenuFrameworkPageSlowMotion>();
	}

	void MenuFrameworkConfig::OnMenuClosed()
	{
		auto &self = Get();
		UI::OrbitMenu::OrbitRenderer::Get().SetPreview(false);
		Input::InputManager::Get().CancelKeyCapture();
		if (self._unsavedChanges.load())
		{
			self.SaveNow();
		}
	}

	void MenuFrameworkConfig::SaveNow()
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

	void MenuFrameworkConfig::SetStatus(std::string a_text)
	{
		std::scoped_lock lock{_statusLock};
		_status = std::move(a_text);
	}

	std::string MenuFrameworkConfig::Status() const
	{
		std::scoped_lock lock{_statusLock};
		return _status;
	}
}
