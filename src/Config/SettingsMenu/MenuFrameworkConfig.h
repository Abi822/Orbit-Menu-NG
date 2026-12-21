#pragma once

namespace Orbit::Config::SettingsMenu
{
	class MenuFrameworkConfig
	{
	public:
		static void __stdcall RenderSettings();
		static void __stdcall RenderDisplay();
		static void __stdcall RenderPages();
		static void __stdcall RenderItemSlotStacking();
		static void __stdcall RenderSlowMotion();
		static void OnMenuClosed();

	private:
		MenuFrameworkConfig() = default;
		static MenuFrameworkConfig &Get();
		template <class Page>
		void Render();
		void SaveNow();
		void SetStatus(std::string a_text);
		std::string Status() const;
		std::atomic<bool> _unsavedChanges{false};
		mutable std::mutex _statusLock;
		std::string _status;
	};
}
