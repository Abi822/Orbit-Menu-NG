#include "Items/QuickSlotCycle.h"
#include "Game/GameState.h"
#include "Items/Pages.h"
#include "Translation/Translation.h"

namespace Orbit::Items
{
	constexpr int kMaxItems = 20;

	QuickSlotCycle &QuickSlotCycle::Get()
	{
		static QuickSlotCycle instance;
		return instance;
	}

	void QuickSlotCycle::AddItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.ItemCount() >= kMaxItems)
		{
			logger::info("Quick Slot Cycle: Slot {} already has {} items", a_slot + 1, kMaxItems);
			Game::ShowHudMessage(Translation::Translate("No more Quick Slots can be added"));
			return;
		}
		cycle.others.push_back(SlotStore::Get().Slot(a_slot));
		++cycle.position;
		SlotStore::Get().Clear(a_slot);
		logger::info("Quick Slot Cycle: Slot {} item added, {} item(s)", a_slot + 1, cycle.ItemCount());
	}

	void QuickSlotCycle::RemoveItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.others.empty())
		{
			logger::info("Quick Slot Cycle: Slot {} has no more items to remove", a_slot + 1);
			Game::ShowHudMessage(Translation::Translate("No more Quick Slots can be removed"));
			return;
		}
		if (cycle.position == cycle.ItemCount() - 1)
		{
			cycle.position = 0;
		}
		SlotStore::Get().Assign(a_slot, cycle.others.front());
		cycle.others.erase(cycle.others.begin());
		logger::info("Quick Slot Cycle: Slot {} item removed, {} item(s) left", a_slot + 1, cycle.ItemCount());
	}

	void QuickSlotCycle::NextItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.others.empty())
		{
			return;
		}
		cycle.position = (cycle.position + 1) % cycle.ItemCount();
		cycle.others.push_back(SlotStore::Get().Slot(a_slot));
		SlotStore::Get().Assign(a_slot, cycle.others.front());
		cycle.others.erase(cycle.others.begin());
	}

	void QuickSlotCycle::PreviousItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.others.empty())
		{
			return;
		}
		cycle.position = (cycle.position + cycle.ItemCount() - 1) % cycle.ItemCount();
		cycle.others.insert(cycle.others.begin(), SlotStore::Get().Slot(a_slot));
		SlotStore::Get().Assign(a_slot, cycle.others.back());
		cycle.others.pop_back();
	}

	void QuickSlotCycle::RemoveSlot(int a_page, int a_slot, int a_slotCount)
	{
		std::scoped_lock lock{_lock};
		auto &pageCycles = _cycles[static_cast<std::size_t>(a_page)];
		std::shift_left(pageCycles.begin() + a_slot, pageCycles.begin() + a_slotCount, 1);
		pageCycles[static_cast<std::size_t>(a_slotCount - 1)] = {};
	}

	void QuickSlotCycle::RemovePage(int a_page)
	{
		std::scoped_lock lock{_lock};
		std::shift_left(_cycles.begin() + a_page, _cycles.end(), 1);
		_cycles.back() = {};
	}

	void QuickSlotCycle::ClearExtraPages()
	{
		std::scoped_lock lock{_lock};
		std::fill(_cycles.begin() + 1, _cycles.end(), Core::PerSlot<Cycle>{});
	}

	Core::PerSlot<QuickSlotCycle::Cycle> QuickSlotCycle::CurrentPage() const
	{
		std::scoped_lock lock{_lock};
		return _cycles[static_cast<std::size_t>(Pages::Get().Current())];
	}

	QuickSlotCycle::CycleArray QuickSlotCycle::Snapshot() const
	{
		std::scoped_lock lock{_lock};
		return _cycles;
	}

	void QuickSlotCycle::Restore(CycleArray a_cycles)
	{
		std::scoped_lock lock{_lock};
		_cycles = std::move(a_cycles);
	}

	void QuickSlotCycle::Revert()
	{
		std::scoped_lock lock{_lock};
		_cycles = {};
	}

	QuickSlotCycle::Cycle &QuickSlotCycle::CycleLocked(int a_slot)
	{
		return _cycles[static_cast<std::size_t>(Pages::Get().Current())][static_cast<std::size_t>(a_slot)];
	}
}
