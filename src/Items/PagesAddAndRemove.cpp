#include "Items/PagesAddAndRemove.h"
#include "Items/Pages.h"
#include "Items/ItemSlotStacking.h"
#include "Items/SlotStore.h"

namespace Orbit::Items
{
	static int NewPageSlotCount(const Config::Settings &a_settings)
	{
		return a_settings.showEmptyPagesByDefault ? Core::kNoSlots : a_settings.numberOfSlots;
	}

	PagesAddAndRemove &PagesAddAndRemove::Get()
	{
		static PagesAddAndRemove instance;
		return instance;
	}

	int PagesAddAndRemove::SlotCount(const Config::Settings &a_settings) const
	{
		if (!a_settings.enableSlotAndPageRemoval)
		{
			return a_settings.numberOfSlots;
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
		return _counts.pageCount;
	}

	void PagesAddAndRemove::AddSlot(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		const int page = Pages::Get().Current();
		const int slotCount = SlotCountLocked(a_settings, page);
		if (slotCount >= a_settings.numberOfSlots)
		{
			return;
		}
		_counts.slotCounts[static_cast<std::size_t>(page)] = slotCount + 1;
		++_changes;
		logger::info("Pages Add And Remove: Page {} slot {} added", page + 1, slotCount + 1);
	}

	void PagesAddAndRemove::Remove(int a_slot, const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		const int page = Pages::Get().Current();
		const int slotCount = SlotCountLocked(a_settings, page);
		if (a_slot == Core::kSlotNone && slotCount == Core::kNoSlots && a_settings.enablePages && _counts.pageCount > Core::kOnePage)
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
			ItemSlotStacking::Get().RemoveItem(a_slot, a_settings);
			return;
		}
		std::shift_left(slots.begin() + a_slot, slots.begin() + slotCount, 1);
		slots[static_cast<std::size_t>(slotCount - 1)] = AssignedItem{};
		SlotStore::Get().ReplaceAll(std::move(slots));
		ItemSlotStacking::Get().RemoveSlot(page, a_slot, slotCount);
		_counts.slotCounts[static_cast<std::size_t>(page)] = slotCount - 1;
		++_changes;
		logger::info("Pages Add And Remove: Page {} slot {} removed, {} slot(s) left", page + 1, a_slot + 1, slotCount - 1);
	}

	void PagesAddAndRemove::RemoveAllSlots()
	{
		std::scoped_lock lock{_lock};
		SlotStore::Get().ReplaceAll({});
		Pages::Get().Revert();
		ItemSlotStacking::Get().Revert();
		_counts.slotCounts.fill(Core::kNoSlots);
		++_changes;
		logger::info("Pages Add And Remove: All slots removed");
	}

	void PagesAddAndRemove::AddPage(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		if (!a_settings.enablePages || _counts.pageCount >= Config::Settings::kMaxNumberOfPages)
		{
			return;
		}
		_counts.slotCounts[static_cast<std::size_t>(_counts.pageCount)] = NewPageSlotCount(a_settings);
		++_counts.pageCount;
		++_changes;
		Pages::Get().Show(_counts.pageCount - 1);
		logger::info("Pages Add And Remove: Page {} added", _counts.pageCount);
	}

	void PagesAddAndRemove::SetPageCount(int a_pageCount, const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		if (a_pageCount == _counts.pageCount)
		{
			return;
		}
		for (int page = _counts.pageCount; page < a_pageCount; ++page)
		{
			_counts.slotCounts[static_cast<std::size_t>(page)] = NewPageSlotCount(a_settings);
		}
		_counts.pageCount = a_pageCount;
		++_changes;
		if (Pages::Get().Current() >= a_pageCount)
		{
			Pages::Get().Show(Core::kFirstPage);
		}
		logger::info("Pages Add And Remove: Number of Pages set to {}", a_pageCount);
	}

	void PagesAddAndRemove::LimitSlots(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		for (auto &slotCount : _counts.slotCounts)
		{
			slotCount = std::min(slotCount, a_settings.numberOfSlots);
		}
	}

	void PagesAddAndRemove::Reset(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		_counts.pageCount = a_settings.enablePages ? a_settings.numberOfPages : Core::kOnePage;
		_counts.slotCounts.fill(a_settings.numberOfSlots);
		++_changes;
		Pages::Get().Show(Core::kFirstPage);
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
		return std::min(_counts.slotCounts[static_cast<std::size_t>(a_page)], a_settings.numberOfSlots);
	}

	void PagesAddAndRemove::RemovePageLocked(int a_page)
	{
		if (a_page > Core::kFirstPage)
		{
			Pages::Get().Show(a_page - 1);
		}
		auto pages = Pages::Get().Snapshot();
		std::shift_left(pages.begin() + a_page, pages.end(), 1);
		pages.back() = SlotArray{};
		if (a_page == Core::kFirstPage)
		{
			SlotStore::Get().ReplaceAll(pages[Core::kFirstPage]);
		}
		Pages::Get().Restore(std::move(pages));
		ItemSlotStacking::Get().RemovePage(a_page);
		std::shift_left(_counts.slotCounts.begin() + a_page, _counts.slotCounts.end(), 1);
		--_counts.pageCount;
		++_changes;
		logger::info("Pages Add And Remove: Page {} removed", a_page + 1);
	}
}
