#include "Items/PagesAddAndRemove.h"
#include "Items/Pages.h"
#include "Items/QuickSlotCycle.h"
#include "Items/SlotStore.h"

namespace Orbit::Items
{
	PagesAddAndRemove &PagesAddAndRemove::Get()
	{
		static PagesAddAndRemove instance;
		return instance;
	}

	int PagesAddAndRemove::SlotCount(const Config::Settings &a_settings) const
	{
		if (!a_settings.enableSlotAndPageRemoval)
		{
			return a_settings.SlotCount();
		}
		std::scoped_lock lock{_lock};
		return SlotCountLocked(a_settings, Pages::Get().Current());
	}

	int PagesAddAndRemove::PageCount(const Config::Settings &a_settings) const
	{
		if (!a_settings.enableSlotAndPageRemoval)
		{
			return a_settings.numberOfPages;
		}
		std::scoped_lock lock{_lock};
		return _counts.pages;
	}

	void PagesAddAndRemove::AddSlot(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		const int page = Pages::Get().Current();
		const int slotCount = SlotCountLocked(a_settings, page);
		if (slotCount >= a_settings.SlotCount())
		{
			return;
		}
		_counts.slots[static_cast<std::size_t>(page)] = slotCount + 1;
		++_changes;
		logger::info("Pages Add And Remove: Page {} slot {} added", page + 1, slotCount + 1);
	}

	void PagesAddAndRemove::Remove(int a_slot, const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		const int page = Pages::Get().Current();
		const int slotCount = SlotCountLocked(a_settings, page);
		if (a_slot < 0 && slotCount == 0 && a_settings.enablePages && _counts.pages > 1)
		{
			RemovePageLocked(page);
			return;
		}
		if (a_slot < 0 || a_slot >= slotCount)
		{
			return;
		}
		auto slots = SlotStore::Get().Snapshot();
		const auto &item = slots[static_cast<std::size_t>(a_slot)];
		if (!item.IsEmpty())
		{
			logger::info("Pages Add And Remove: Page {} slot {} cleared: {}", page + 1, a_slot + 1, item.name);
			SlotStore::Get().Clear(a_slot);
			return;
		}
		std::shift_left(slots.begin() + a_slot, slots.begin() + slotCount, 1);
		slots[static_cast<std::size_t>(slotCount - 1)] = AssignedItem{};
		SlotStore::Get().ReplaceAll(std::move(slots));
		QuickSlotCycle::Get().RemoveSlot(page, a_slot, slotCount);
		_counts.slots[static_cast<std::size_t>(page)] = slotCount - 1;
		++_changes;
		logger::info("Pages Add And Remove: Page {} slot {} removed, {} slot(s) left", page + 1, a_slot + 1, slotCount - 1);
	}

	void PagesAddAndRemove::AddPage(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		if (!a_settings.enablePages || _counts.pages >= Config::Settings::kMaxNumberOfPages)
		{
			return;
		}
		_counts.slots[static_cast<std::size_t>(_counts.pages)] = a_settings.SlotCount();
		++_counts.pages;
		++_changes;
		Pages::Get().Show(_counts.pages - 1);
		logger::info("Pages Add And Remove: Page {} added", _counts.pages);
	}

	void PagesAddAndRemove::TurnPage(int a_step)
	{
		const auto settings = Config::SettingsStore::Get().Snapshot();
		if (!settings.enableSlotAndPageRemoval)
		{
			Pages::Get().Turn(a_step);
			return;
		}
		if (!settings.enablePages)
		{
			return;
		}
		std::scoped_lock lock{_lock};
		const int pages = _counts.pages;
		Pages::Get().Show(((Pages::Get().Current() + a_step) % pages + pages) % pages);
	}

	void PagesAddAndRemove::SetPageCount(int a_pages, const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		if (a_pages == _counts.pages)
		{
			return;
		}
		for (int page = _counts.pages; page < a_pages; ++page)
		{
			_counts.slots[static_cast<std::size_t>(page)] = a_settings.SlotCount();
		}
		_counts.pages = a_pages;
		++_changes;
		if (Pages::Get().Current() >= a_pages)
		{
			Pages::Get().Show(0);
		}
		logger::info("Pages Add And Remove: Number of Pages set to {}", a_pages);
	}

	void PagesAddAndRemove::Reset(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		_counts = {};
		_counts.slots.fill(a_settings.SlotCount());
		++_changes;
		Pages::Get().Show(0);
	}

	PagesAddAndRemove::Counts PagesAddAndRemove::Snapshot() const
	{
		std::scoped_lock lock{_lock};
		return _counts;
	}

	void PagesAddAndRemove::Restore(Counts a_counts)
	{
		std::scoped_lock lock{_lock};
		_counts = a_counts;
		++_changes;
	}

	int PagesAddAndRemove::SlotCountLocked(const Config::Settings &a_settings, int a_page) const
	{
		return std::min(_counts.slots[static_cast<std::size_t>(a_page)], a_settings.SlotCount());
	}

	void PagesAddAndRemove::RemovePageLocked(int a_page)
	{
		if (a_page > 0)
		{
			Pages::Get().Show(a_page - 1);
		}
		auto pages = Pages::Get().Snapshot();
		std::shift_left(pages.begin() + a_page, pages.end(), 1);
		pages.back() = SlotArray{};
		if (a_page == 0)
		{
			SlotStore::Get().ReplaceAll(pages[0]);
		}
		Pages::Get().Restore(std::move(pages));
		QuickSlotCycle::Get().RemovePage(a_page);
		std::shift_left(_counts.slots.begin() + a_page, _counts.slots.end(), 1);
		--_counts.pages;
		++_changes;
		logger::info("Pages Add And Remove: Page {} removed", a_page + 1);
	}
}
