#pragma once

namespace Orbit::Config::MenuFramework
{
	class MFSettings
	{
	public:
		static void __stdcall RenderSettings();
		static void __stdcall RenderDisplay();
		static void __stdcall RenderSlot();
		static void __stdcall RenderItemDescription();
		static void __stdcall RenderPointer();
		static void __stdcall RenderControlsHint();
		static void __stdcall RenderPages();
		static void __stdcall RenderItemSlotStacking();
		static void __stdcall RenderSlowMotion();
		static void __stdcall RenderAnimation();
		static void OnMenuOpened();
		static void OnMenuClosed();

	private:
		MFSettings() = default;
		static MFSettings &Get();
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
