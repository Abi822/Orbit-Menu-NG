#pragma once

#include "Config/Settings.h"
#include "Core/Pages.h"
#include "Items/SlotStore.h"

namespace Orbit::Items
{
	class Pages
	{
	public:
		using PageArray = std::array<SlotArray, Config::Settings::kMaxNumberOfPages>;
		static Pages &Get();
		int Current() const { return _current; }
		int SlotCount(const Config::Settings &a_settings) const;
		int PageCount(const Config::Settings &a_settings) const;
		void Turn(int a_step, const Config::Settings &a_settings);
		void Show(int a_page);
		void LeaveHiddenPage(const Config::Settings &a_settings);
		void RemovePage(int a_page);
		void ClearExtraPages();
		static std::string PageHint(const Config::Settings &a_settings, int a_page, int a_pageCount);
		PageArray Snapshot() const;
		void Restore(PageArray a_pages);
		void Revert();

	private:
		Pages() = default;
		void ShowLocked(int a_page);
		mutable std::mutex _lock;
		PageArray _pages{};
		std::atomic<int> _current{Core::kFirstPage};
	};
}
