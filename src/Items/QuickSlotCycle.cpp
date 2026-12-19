#include "Items/QuickSlotCycle.h"
#include "Game/GameState.h"
#include "Items/Pages.h"
#include "Translation/Translation.h"

namespace Orbit::Items
{
	constexpr std::size_t kMaxItems = 20;

	QuickSlotCycle &QuickSlotCycle::Get()
	{
		static QuickSlotCycle instance;
		return instance;
	}

	void QuickSlotCycle::AddItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.size() + 1 >= kMaxItems)
		{
			logger::info("Quick Slot Cycle: Slot {} already has {} items", a_slot + 1, kMaxItems);
			Game::ShowHudMessage(Translation::Translate("No more items can be added to slot {}", a_slot + 1));
			return;
		}
		cycle.push_back(SlotStore::Get().Slot(a_slot));
		SlotStore::Get().Clear(a_slot);
		logger::info("Quick Slot Cycle: Slot {} item added, {} item(s)", a_slot + 1, cycle.size() + 1);
	}

	void QuickSlotCycle::RemoveItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.empty())
		{
			SlotStore::Get().Clear(a_slot);
			return;
		}
		SlotStore::Get().Assign(a_slot, cycle.front());
		cycle.erase(cycle.begin());
		logger::info("Quick Slot Cycle: Slot {} item removed, {} item(s) left", a_slot + 1, cycle.size() + 1);
	}

	void QuickSlotCycle::NextItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.empty())
		{
			return;
		}
		cycle.push_back(SlotStore::Get().Slot(a_slot));
		SlotStore::Get().Assign(a_slot, cycle.front());
		cycle.erase(cycle.begin());
	}

	void QuickSlotCycle::PreviousItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.empty())
		{
			return;
		}
		cycle.insert(cycle.begin(), SlotStore::Get().Slot(a_slot));
		SlotStore::Get().Assign(a_slot, cycle.back());
		cycle.pop_back();
	}

	void QuickSlotCycle::RemoveSlot(int a_page, int a_slot, int a_slotCount)
	{
		std::scoped_lock lock{_lock};
		auto &pageCycles = _cycles[static_cast<std::size_t>(a_page)];
		std::shift_left(pageCycles.begin() + a_slot, pageCycles.begin() + a_slotCount, 1);
		pageCycles[static_cast<std::size_t>(a_slotCount - 1)].clear();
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
