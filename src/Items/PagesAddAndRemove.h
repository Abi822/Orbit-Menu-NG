#pragma once

#include "Config/Settings.h"
#include "Core/Pages.h"

namespace Orbit::Items
{
	class PagesAddAndRemove
	{
	public:
		struct Counts
		{
			std::int32_t pageCount = Core::kOnePage;
			std::array<std::int32_t, Config::Settings::kMaxNumberOfPages> slotCounts{};
		};

		static PagesAddAndRemove &Get();
		int SlotCount(const Config::Settings &a_settings) const;
		int PageCount(const Config::Settings &a_settings) const;
		std::uint32_t ChangeCount() const { return _changes; }
		void AddSlot(const Config::Settings &a_settings);
		void Remove(int a_slot, const Config::Settings &a_settings);
		void RemoveAllSlots();
		void AddPage(const Config::Settings &a_settings);
		void SetPageCount(int a_pageCount, const Config::Settings &a_settings);
		void LimitSlots(const Config::Settings &a_settings);
		void Reset(const Config::Settings &a_settings);
		Counts Snapshot() const;
		void Restore(Counts a_counts);

	private:
		PagesAddAndRemove() = default;
		int SlotCountLocked(const Config::Settings &a_settings, int a_page) const;
		void RemovePageLocked(int a_page);
		mutable std::mutex _lock;
		Counts _counts;
		std::atomic<std::uint32_t> _changes{0};
	};
}
