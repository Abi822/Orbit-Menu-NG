#pragma once

#include "Core/ItemType.h"
#include "Core/Slots.h"

namespace Orbit::Items
{
	struct AssignedItem
	{
		RE::FormID formID = Core::kFormIDNone;
		std::string name;
		bool IsEmpty() const { return formID == Core::kFormIDNone; }
		bool operator==(const AssignedItem &) const = default;
	};

	using SlotArray = Core::PerSlot<AssignedItem>;

	class SlotStore
	{
	public:
		static SlotStore &Get();
		AssignedItem Slot(int a_slot) const;
		SlotArray Snapshot() const;
		std::optional<int> Find(const AssignedItem &a_item) const;
		std::uint32_t ChangeCount() const { return _changes; }
		void Assign(int a_slot, AssignedItem a_item);
		void Clear(int a_slot);
		void RemoveSlot(int a_slot, int a_slotCount);
		void ReplaceAll(SlotArray a_slots);
		SlotArray Exchange(SlotArray a_slots);

	private:
		SlotStore() = default;
		mutable std::mutex _lock;
		SlotArray _slots{};
		std::atomic<std::uint32_t> _changes{0};
	};
}
