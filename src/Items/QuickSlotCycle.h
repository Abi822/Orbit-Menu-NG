#pragma once

#include "Config/Settings.h"
#include "Items/SlotStore.h"

namespace Orbit::Items
{
	class QuickSlotCycle
	{
	public:
		struct Cycle
		{
			std::vector<AssignedItem> others;
			int position = 0;
			int ItemCount() const { return static_cast<int>(others.size()) + 1; }
		};

		using CycleArray = std::array<Core::PerSlot<Cycle>, Config::Settings::kMaxNumberOfPages>;
		static QuickSlotCycle &Get();
		void AddItem(int a_slot);
		void RemoveItem(int a_slot);
		void NextItem(int a_slot);
		void PreviousItem(int a_slot);
		void RemoveSlot(int a_page, int a_slot, int a_slotCount);
		void RemovePage(int a_page);
		void ClearExtraPages();
		Core::PerSlot<Cycle> CurrentPage() const;
		CycleArray Snapshot() const;
		void Restore(CycleArray a_cycles);
		void Revert();

	private:
		QuickSlotCycle() = default;
		Cycle &CycleLocked(int a_slot);
		mutable std::mutex _lock;
		CycleArray _cycles{};
	};
}
