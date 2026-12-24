#include "Items/Pages.h"
#include "Items/PagesAddAndRemove.h"
#include "Translation/Translation.h"

namespace Orbit::Items
{
	Pages &Pages::Get()
	{
		static Pages instance;
		return instance;
	}

	int Pages::SlotCount(const Config::Settings &a_settings) const
	{
		return a_settings.enableSlotAndPageRemoval ? PagesAddAndRemove::Get().SlotCount(a_settings) : a_settings.numberOfSlots;
	}

	int Pages::PageCount(const Config::Settings &a_settings) const
	{
		return a_settings.enableSlotAndPageRemoval ? PagesAddAndRemove::Get().PageCount() : a_settings.numberOfPages;
	}

	void Pages::Turn(int a_step, const Config::Settings &a_settings)
	{
		if (!a_settings.enablePages)
		{
			return;
		}
		const int pageCount = PageCount(a_settings);
		std::scoped_lock lock{_lock};
		ShowLocked(((Current() + a_step) % pageCount + pageCount) % pageCount);
	}

	void Pages::Show(int a_page)
	{
		std::scoped_lock lock{_lock};
		ShowLocked(a_page);
	}

	void Pages::LeaveHiddenPage(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		if (!a_settings.enablePages || Current() >= a_settings.numberOfPages)
		{
			ShowLocked(Core::kFirstPage);
		}
	}

	void Pages::RemovePage(int a_page)
	{
		std::scoped_lock lock{_lock};
		if (a_page > Core::kFirstPage)
		{
			ShowLocked(a_page - 1);
		}
		std::shift_left(_pages.begin() + a_page, _pages.end(), 1);
		_pages.back() = {};
		if (a_page == Core::kFirstPage)
		{
			SlotStore::Get().ReplaceAll(std::exchange(_pages.front(), SlotArray{}));
		}
	}

	void Pages::ClearExtraPages()
	{
		std::scoped_lock lock{_lock};
		ShowLocked(Core::kFirstPage);
		_pages = {};
		logger::info("Pages: User cleared pages 2 and up");
	}

	std::string Pages::PageHint(const Config::Settings &a_settings, int a_page, int a_pageCount)
	{
		return a_settings.showPageIndicator ? Translation::Translate("Select Page") : Translation::Translate("Page {} of {}", a_page + 1, a_pageCount);
	}

	Pages::PageArray Pages::Snapshot() const
	{
		std::scoped_lock lock{_lock};
		PageArray pages = _pages;
		pages[static_cast<std::size_t>(Current())] = SlotStore::Get().Snapshot();
		return pages;
	}

	void Pages::Restore(PageArray a_pages)
	{
		std::scoped_lock lock{_lock};
		_pages = std::move(a_pages);
	}

	void Pages::Revert()
	{
		std::scoped_lock lock{_lock};
		_pages = {};
		_current = Core::kFirstPage;
	}

	void Pages::ShowLocked(int a_page)
	{
		const int current = Current();
		if (a_page == current)
		{
			return;
		}
		auto &shown = _pages[static_cast<std::size_t>(a_page)];
		_pages[static_cast<std::size_t>(current)] = SlotStore::Get().Exchange(std::exchange(shown, SlotArray{}));
		_current = a_page;
	}
}
