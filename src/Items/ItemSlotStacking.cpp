#include "Items/ItemSlotStacking.h"
#include "Game/GameState.h"
#include "Items/Pages.h"
#include "Translation/Translation.h"

namespace Orbit::Items
{
	static void ShowItem(int a_slot, ItemSlotStacking::Stack &a_stack)
	{
		SlotStore::Get().Assign(a_slot, a_stack.CurrentItem());
		if (a_stack.items.size() < ItemSlotStacking::kMinItems)
		{
			a_stack = {};
		}
	}

	void ItemSlotStacking::Stack::RemoveCurrentItem()
	{
		items.erase(items.begin() + position);
		position %= static_cast<int>(items.size());
	}

	ItemSlotStacking &ItemSlotStacking::Get()
	{
		static ItemSlotStacking instance;
		return instance;
	}

	bool ItemSlotStacking::AddItem(int a_slot, const AssignedItem &a_item)
	{
		std::scoped_lock lock{_lock};
		auto &stack = StackLocked(a_slot);
		if (stack.items.empty())
		{
			stack.items.push_back(SlotStore::Get().Slot(a_slot));
		}
		if (stack.items.size() >= kMaxItems)
		{
			logger::info("Item Slot Stacking: Slot {} already has {} items", a_slot + 1, kMaxItems);
			Game::ShowHudMessage(Translation::Translate("No more items can be stacked!"));
			return false;
		}
		++stack.position;
		stack.items.insert(stack.items.begin() + stack.position, a_item);
		logger::info("Item Slot Stacking: Slot {} item {} of {} added: {}", a_slot + 1, stack.position + 1, stack.items.size(), a_item.name);
		ShowItem(a_slot, stack);
		return true;
	}

	void ItemSlotStacking::RemoveItem(int a_slot, const Config::Settings &a_settings)
	{
		std::scoped_lock lock{_lock};
		auto &stack = StackLocked(a_slot);
		if (!a_settings.enableItemSlotStacking || stack.items.empty())
		{
			stack = {};
			SlotStore::Get().Clear(a_slot);
			return;
		}
		stack.RemoveCurrentItem();
		logger::info("Item Slot Stacking: Slot {} item removed, {} item(s) left", a_slot + 1, stack.items.size());
		ShowItem(a_slot, stack);
	}

	bool ItemSlotStacking::NextItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &stack = StackLocked(a_slot);
		if (stack.items.empty())
		{
			return false;
		}
		if (stack.CurrentItem().IsEmpty())
		{
			stack.RemoveCurrentItem();
		}
		else
		{
			stack.position = (stack.position + 1) % static_cast<int>(stack.items.size());
		}
		ShowItem(a_slot, stack);
		return true;
	}

	bool ItemSlotStacking::PreviousItem(int a_slot)
	{
		std::scoped_lock lock{_lock};
		auto &stack = StackLocked(a_slot);
		if (stack.items.empty())
		{
			return false;
		}
		if (stack.CurrentItem().IsEmpty())
		{
			stack.RemoveCurrentItem();
		}
		const auto itemCount = static_cast<int>(stack.items.size());
		stack.position = (stack.position + itemCount - 1) % itemCount;
		ShowItem(a_slot, stack);
		return true;
	}

	void ItemSlotStacking::RemoveSlot(int a_page, int a_slot, int a_slotCount)
	{
		std::scoped_lock lock{_lock};
		auto &pageStacks = _stacks[static_cast<std::size_t>(a_page)];
		std::shift_left(pageStacks.begin() + a_slot, pageStacks.begin() + a_slotCount, 1);
		pageStacks[static_cast<std::size_t>(a_slotCount - 1)] = {};
	}

	void ItemSlotStacking::RemovePage(int a_page)
	{
		std::scoped_lock lock{_lock};
		std::shift_left(_stacks.begin() + a_page, _stacks.end(), 1);
		_stacks.back() = {};
	}

	void ItemSlotStacking::ClearExtraPages()
	{
		std::scoped_lock lock{_lock};
		std::fill(_stacks.begin() + 1, _stacks.end(), Core::PerSlot<Stack>{});
	}

	void ItemSlotStacking::AddStats(Core::PerSlot<Core::SlotView> &a_views) const
	{
		std::scoped_lock lock{_lock};
		const auto &stacks = _stacks[static_cast<std::size_t>(Pages::Get().Current())];
		for (std::size_t slot = 0; slot < a_views.size(); ++slot)
		{
			const auto &stack = stacks[slot];
			auto &view = a_views[slot];
			if (view.state == Core::SlotState::kEmpty || stack.items.empty())
			{
				continue;
			}
			view.description.footer.insert(view.description.footer.begin(), {Translation::Translate("Stacked Item"), std::to_string(stack.position + 1), Translation::Translate("of {}", stack.items.size())});
		}
	}

	ItemSlotStacking::StackArray ItemSlotStacking::Snapshot() const
	{
		std::scoped_lock lock{_lock};
		return _stacks;
	}

	void ItemSlotStacking::Restore(StackArray a_stacks)
	{
		std::scoped_lock lock{_lock};
		_stacks = std::move(a_stacks);
	}

	void ItemSlotStacking::Revert()
	{
		std::scoped_lock lock{_lock};
		_stacks = {};
	}

	ItemSlotStacking::Stack &ItemSlotStacking::StackLocked(int a_slot)
	{
		auto &stack = _stacks[static_cast<std::size_t>(Pages::Get().Current())][static_cast<std::size_t>(a_slot)];
		if (!stack.items.empty())
		{
			stack.CurrentItem() = SlotStore::Get().Slot(a_slot);
		}
		return stack;
	}
}
