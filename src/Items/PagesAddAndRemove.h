#pragma once

#include "Config/Settings.h"

namespace Orbit::Items
{
	class PagesAddAndRemove
	{
	public:
		using SlotCountArray = std::array<std::int32_t, Config::Settings::kMaxNumberOfPages>;
		static PagesAddAndRemove &Get();
		int SlotCount(const Config::Settings &a_settings) const;
		std::uint32_t ChangeCount() const { return _changes; }
		void AddSlot(const Config::Settings &a_settings);
		void Remove(int a_slot, const Config::Settings &a_settings);
		void RemoveAllSlots();
		void AddPage(const Config::Settings &a_settings);
		void SetNewPageSlotCounts(int a_firstNewPage, const Config::Settings &a_settings);
		void LimitSlots(const Config::Settings &a_settings);
		void Reset(const Config::Settings &a_settings);
		SlotCountArray Snapshot() const;
		void Restore(const SlotCountArray &a_slotCounts);

	private:
		PagesAddAndRemove() = default;
		int SlotCountLocked(const Config::Settings &a_settings, int a_page) const;
		void RemovePageLocked(int a_page, const Config::Settings &a_settings);
		mutable std::mutex _lock;
		SlotCountArray _slotCounts{};
		std::atomic<std::uint32_t> _changes{0};
	};
}
