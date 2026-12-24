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
		std::scoped_lock lock{_lock};
		return SlotCountLocked(a_settings, Pages::Get().Current());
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
		_slotCounts[static_cast<std::size_t>(page)] = slotCount + 1;
		++_changes;
		logger::info("Pages Add And Remove: Page {} Slot {} added", page + 1, slotCount + 1);
	}

	void PagesAddAndRemove::Remove(int a_slot, const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		const int page = Pages::Get().Current();
		const int slotCount = SlotCountLocked(a_settings, page);
		if (a_slot == Core::kSlotNone && slotCount == Core::kNoSlots && a_settings.enablePages && a_settings.numberOfPages > Config::Settings::kMinNumberOfPages)
		{
			RemovePageLocked(page, a_settings);
			return;
		}
		if (a_slot < 0 || a_slot >= slotCount)
		{
			return;
		}
		const auto item = SlotStore::Get().Slot(a_slot);
		if (!item.IsEmpty())
		{
			logger::info("Pages Add And Remove: Page {} Slot {} cleared: {}", page + 1, a_slot + 1, item.name);
			ItemSlotStacking::Get().RemoveItem(a_slot, a_settings);
			return;
		}
		SlotStore::Get().RemoveSlot(a_slot, slotCount);
		ItemSlotStacking::Get().RemoveSlot(page, a_slot, slotCount);
		_slotCounts[static_cast<std::size_t>(page)] = slotCount - 1;
		++_changes;
		logger::info("Pages Add And Remove: Page {} Slot {} removed, {} Slot(s) left", page + 1, a_slot + 1, slotCount - 1);
	}

	void PagesAddAndRemove::RemoveAllSlots()
	{
		std::scoped_lock lock{_lock};
		SlotStore::Get().ReplaceAll({});
		Pages::Get().Revert();
		ItemSlotStacking::Get().Revert();
		_slotCounts.fill(Core::kNoSlots);
		++_changes;
		logger::info("Pages Add And Remove: All Slots removed");
	}

	void PagesAddAndRemove::AddPage(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		const int page = a_settings.numberOfPages;
		if (!a_settings.enablePages || page >= Config::Settings::kMaxNumberOfPages)
		{
			return;
		}
		_slotCounts[static_cast<std::size_t>(page)] = NewPageSlotCount(a_settings);
		++_changes;
		Config::SettingsStore::Get().SetNumberOfPages(page + 1);
		Pages::Get().Show(page);
		logger::info("Pages Add And Remove: Page {} added", page + 1);
	}

	void PagesAddAndRemove::SetNewPageSlotCounts(int a_firstNewPage, const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		for (int page = a_firstNewPage; page < a_settings.numberOfPages; ++page)
		{
			_slotCounts[static_cast<std::size_t>(page)] = NewPageSlotCount(a_settings);
		}
		++_changes;
	}

	void PagesAddAndRemove::LimitSlots(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		for (auto &slotCount : _slotCounts)
		{
			slotCount = std::min(slotCount, a_settings.numberOfSlots);
		}
	}

	void PagesAddAndRemove::Reset(const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		_slotCounts.fill(a_settings.numberOfSlots);
		++_changes;
	}

	PagesAddAndRemove::SlotCountArray PagesAddAndRemove::Snapshot() const
	{
		std::scoped_lock lock{_lock};
		return _slotCounts;
	}

	void PagesAddAndRemove::Restore(const SlotCountArray &a_slotCounts)
	{
		std::scoped_lock lock{_lock};
		_slotCounts = a_slotCounts;
		++_changes;
	}

	int PagesAddAndRemove::SlotCountLocked(const Config::Settings &a_settings, int a_page) const
	{
		return std::min(_slotCounts[static_cast<std::size_t>(a_page)], a_settings.numberOfSlots);
	}

	void PagesAddAndRemove::RemovePageLocked(int a_page, const Config::Settings &a_settings)
	{
		Pages::Get().RemovePage(a_page);
		ItemSlotStacking::Get().RemovePage(a_page);
		std::shift_left(_slotCounts.begin() + a_page, _slotCounts.end(), 1);
		++_changes;
		Config::SettingsStore::Get().SetNumberOfPages(a_settings.numberOfPages - 1);
		logger::info("Pages Add And Remove: Page {} removed", a_page + 1);
	}
}
