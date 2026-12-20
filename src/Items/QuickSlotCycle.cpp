#include "Items/QuickSlotCycle.h"
#include "Game/GameState.h"
#include "Items/Pages.h"
#include "Translation/Translation.h"

namespace Orbit::Items
{
	constexpr std::size_t kMaxItems = 20;

	static void ShowItem(int a_slot, QuickSlotCycle::Cycle &a_cycle)
	{
		SlotStore::Get().Assign(a_slot, a_cycle.items[static_cast<std::size_t>(a_cycle.position)]);
		if (a_cycle.items.size() == 1)
		{
			a_cycle = {};
		}
	}

	QuickSlotCycle &QuickSlotCycle::Get()
	{
		static QuickSlotCycle instance;
		return instance;
	}

	bool QuickSlotCycle::AddItem(int a_slot, const AssignedItem &a_item)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.items.empty())
		{
			cycle.items.push_back(SlotStore::Get().Slot(a_slot));
		}
		if (cycle.items.size() >= kMaxItems)
		{
			logger::info("Quick Slot Cycle: Slot {} already has {} items", a_slot + 1, kMaxItems);
			Game::ShowHudMessage(Translation::Translate("No more Quick Slots can be added"));
			return false;
		}
		++cycle.position;
		cycle.items.insert(cycle.items.begin() + cycle.position, a_item);
		logger::info("Quick Slot Cycle: Slot {} item {} of {} added: {}", a_slot + 1, cycle.position + 1, cycle.items.size(), a_item.name);
		ShowItem(a_slot, cycle);
		return true;
	}

	void QuickSlotCycle::RemoveItem(int a_slot, const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (!a_settings.enableQuickSlotCycle || cycle.items.empty())
		{
			cycle = {};
			SlotStore::Get().Clear(a_slot);
			return;
		}
		cycle.items.erase(cycle.items.begin() + cycle.position);
		cycle.position %= static_cast<int>(cycle.items.size());
		logger::info("Quick Slot Cycle: Slot {} item removed, {} item(s) left", a_slot + 1, cycle.items.size());
		ShowItem(a_slot, cycle);
	}

	void QuickSlotCycle::NextItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.items.empty())
		{
			return;
		}
		if (cycle.items[static_cast<std::size_t>(cycle.position)].IsEmpty())
		{
			cycle.items.erase(cycle.items.begin() + cycle.position);
		}
		else
		{
			++cycle.position;
		}
		cycle.position %= static_cast<int>(cycle.items.size());
		ShowItem(a_slot, cycle);
	}

	void QuickSlotCycle::PreviousItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &cycle = CycleLocked(a_slot);
		if (cycle.items.empty())
		{
			return;
		}
		if (cycle.items[static_cast<std::size_t>(cycle.position)].IsEmpty())
		{
			cycle.items.erase(cycle.items.begin() + cycle.position);
		}
		const int itemCount = static_cast<int>(cycle.items.size());
		cycle.position = (cycle.position + itemCount - 1) % itemCount;
		ShowItem(a_slot, cycle);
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
		auto &cycle = _cycles[static_cast<std::size_t>(Pages::Get().Current())][static_cast<std::size_t>(a_slot)];
		if (!cycle.items.empty())
		{
			cycle.items[static_cast<std::size_t>(cycle.position)] = SlotStore::Get().Slot(a_slot);
		}
		return cycle;
	}
}
