#pragma once

#include "Config/Settings.h"
#include "Core/SlotView.h"
#include "Items/SlotStore.h"

namespace Orbit::Items
{
	class ItemSlotStacking
	{
	public:
		struct Stack
		{
			std::vector<AssignedItem> items;
			int position = 0;
			AssignedItem &CurrentItem() { return items[static_cast<std::size_t>(position)]; }
			void RemoveCurrentItem();
		};

		using StackArray = std::array<Core::PerSlot<Stack>, Config::Settings::kMaxNumberOfPages>;
		static constexpr std::size_t kMinItems = 2;
		static constexpr std::size_t kMaxItems = 20;
		static ItemSlotStacking &Get();
		bool AddItem(int a_slot, const AssignedItem &a_item);
		void RemoveItem(int a_slot, const Config::Settings &a_settings);
		bool NextItem(int a_slot);
		bool PreviousItem(int a_slot);
		void RemoveSlot(int a_page, int a_slot, int a_slotCount);
		void RemovePage(int a_page);
		void ClearExtraPages();
		void AddStats(Core::PerSlot<Core::SlotView> &a_views) const;
		StackArray Snapshot() const;
		void Restore(StackArray a_stacks);
		void Revert();

	private:
		ItemSlotStacking() = default;
		Stack &StackLocked(int a_slot);
		mutable std::mutex _lock;
		StackArray _stacks{};
	};
}
