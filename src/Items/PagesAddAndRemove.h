#pragma once

#include "Config/Settings.h"

namespace Orbit::Items
{
	class PagesAddAndRemove
	{
	public:
		struct Counts
		{
			std::int32_t pages = 1;
			std::array<std::int32_t, Config::Settings::kMaxNumberOfPages> removedSlots{};
			bool operator==(const Counts &) const = default;
		};

		static PagesAddAndRemove &Get();
		int SlotCount(const Config::Settings &a_settings) const;
		int PageCount(const Config::Settings &a_settings) const;
		std::uint32_t ChangeCount() const { return _changes; }
		void AddSlot(const Config::Settings &a_settings);
		void Remove(int a_slot, const Config::Settings &a_settings);
		void AddPage(const Config::Settings &a_settings);
		void SetPageCount(int a_pages);
		void TurnPage(int a_step);
		Counts Snapshot() const;
		void Restore(Counts a_counts);

	private:
		PagesAddAndRemove() = default;
		void RemovePageLocked(int a_page);
		int SlotCountLocked(const Config::Settings &a_settings, int a_page) const;
		mutable std::mutex _lock;
		Counts _counts;
		std::atomic<std::uint32_t> _changes{0};
	};
}
