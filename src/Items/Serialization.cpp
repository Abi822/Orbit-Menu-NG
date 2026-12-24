#include "Items/Serialization.h"
#include "Items/EquipController.h"
#include "Items/ItemKind.h"
#include "Items/Pages.h"
#include "Items/PagesAddAndRemove.h"
#include "Items/ItemSlotStacking.h"
#include "Items/SlotStore.h"

namespace Orbit::Items::Serialization
{
	constexpr std::uint32_t kCoSaveID = 'ORBM';
	constexpr std::uint32_t kSlotsRecord = 'SLTS';
	constexpr std::uint32_t kSlotsVersion = 1;
	constexpr std::uint32_t kPagesRecord = 'PAGS';
	constexpr std::uint32_t kPagesVersion = 1;
	constexpr std::uint32_t kSlotAndPageCountRecord = 'SPCT';
	constexpr std::uint32_t kSlotAndPageCountVersion = 1;
	constexpr std::uint32_t kItemSlotStackingRecord = 'ISST';
	constexpr std::uint32_t kItemSlotStackingVersion = 1;
	constexpr std::size_t kMaxNameLength = 512;

	static bool IsEmptyPage(const SlotArray &a_slots, std::int32_t a_slotCount)
	{
		return std::ranges::all_of(a_slots.begin(), a_slots.begin() + a_slotCount, &AssignedItem::IsEmpty);
	}

	static bool WriteSlots(SKSE::SerializationInterface &a_serialization, const SlotArray &a_slots, std::int32_t a_slotCount)
	{
		bool written = a_serialization.WriteRecordData(static_cast<std::uint32_t>(a_slotCount));
		for (std::int32_t i = 0; i < a_slotCount; ++i)
		{
			const auto &slot = a_slots[static_cast<std::size_t>(i)];
			const auto length = static_cast<std::uint16_t>(std::min(slot.name.size(), kMaxNameLength));
			written = written && a_serialization.WriteRecordData(slot.formID) && a_serialization.WriteRecordData(length) &&
					  (length == 0 || a_serialization.WriteRecordData(slot.name.data(), length));
		}
		return written;
	}

	static bool ReadSlots(SKSE::SerializationInterface &a_serialization, SlotArray &a_slots)
	{
		std::uint32_t slotCount = Core::kNoSlots;
		if (a_serialization.ReadRecordData(slotCount) != sizeof(slotCount))
		{
			return false;
		}

		for (std::uint32_t i = 0; i < slotCount; ++i)
		{
			RE::FormID savedID = Core::kFormIDNone;
			std::uint16_t length = 0;
			if (a_serialization.ReadRecordData(savedID) != sizeof(savedID) || a_serialization.ReadRecordData(length) != sizeof(length) ||
				length > kMaxNameLength)
			{
				return false;
			}
			std::string name(length, '\0');
			if (length > 0 && a_serialization.ReadRecordData(name.data(), length) != length)
			{
				return false;
			}

			if (i >= a_slots.size() || savedID == Core::kFormIDNone)
			{
				continue;
			}

			RE::FormID formID = Core::kFormIDNone;
			const auto *form = a_serialization.ResolveFormID(savedID, formID) ? RE::TESForm::LookupByID(formID) : nullptr;
			if (GetItemKind(form) == ItemKind::kNone)
			{
				logger::warn("Serialization: Slot {} item {:08X} ({}) no longer exists, the slot is cleared!", i + 1, savedID, name);
				continue;
			}
			a_slots[i] = AssignedItem{formID, std::move(name)};
		}
		return true;
	}

	static void SaveFirstPage(SKSE::SerializationInterface &a_serialization, const SlotArray &a_slots, const Config::Settings &a_settings)
	{
		// If no slots assigned, nothing goes in the co-save (.skse).
		if (IsEmptyPage(a_slots, a_settings.numberOfSlots))
		{
			return;
		}
		if (!a_serialization.OpenRecord(kSlotsRecord, kSlotsVersion))
		{
			logger::error("Serialization: SKSE co-save could not open the slot record!");
			return;
		}
		if (!WriteSlots(a_serialization, a_slots, a_settings.numberOfSlots))
		{
			logger::error("Serialization: SKSE co-save writing the slots failed and will load with empty slots!");
		}
	}

	static void SaveExtraPages(SKSE::SerializationInterface &a_serialization, const Pages::PageArray &a_pages, const Config::Settings &a_settings)
	{
		if (!a_settings.enablePages)
		{
			return;
		}
		std::vector<SlotArray> pages(a_pages.begin() + 1, a_pages.begin() + a_settings.numberOfPages);
		while (!pages.empty() && IsEmptyPage(pages.back(), a_settings.numberOfSlots))
		{
			pages.pop_back();
		}
		if (pages.empty())
		{
			return;
		}
		if (!a_serialization.OpenRecord(kPagesRecord, kPagesVersion))
		{
			logger::error("Serialization: SKSE co-save could not open the pages record!");
			return;
		}
		bool written = a_serialization.WriteRecordData(static_cast<std::uint32_t>(pages.size()));
		for (const auto &slots : pages)
		{
			written = written && WriteSlots(a_serialization, slots, a_settings.numberOfSlots);
		}
		if (!written)
		{
			logger::error("Serialization: SKSE co-save writing pages 2 and up failed and will load empty!");
		}
	}

	static void LoadExtraPages(SKSE::SerializationInterface &a_serialization, const Config::Settings &a_settings)
	{
		if (!a_settings.enablePages)
		{
			logger::info("Serialization: SKSE co-save Pages is off, so pages 2 and up in this save are not used");
			return;
		}
		Pages::PageArray pages{};
		std::uint32_t pageCount = 0;
		bool read = a_serialization.ReadRecordData(pageCount) == sizeof(pageCount);
		for (std::uint32_t i = 0; read && i < pageCount; ++i)
		{
			SlotArray slots{};
			read = ReadSlots(a_serialization, slots);
			if (read && i + 1 < pages.size())
			{
				pages[i + 1] = std::move(slots);
			}
		}
		if (!read)
		{
			logger::error("Serialization: SKSE co-save pages record is damaged, pages 2 and up are left empty!");
			return;
		}
		Pages::Get().Restore(std::move(pages));
		if (a_settings.enableSlotAndPageRemoval)
		{
			Config::SettingsStore::Get().SetNumberOfPages(std::max(a_settings.numberOfPages, static_cast<std::int32_t>(pageCount) + 1));
		}
		logger::info("Serialization: SKSE co-save pages 1 to {} loaded", pageCount + 1);
	}

	static void SaveSlotAndPageCounts(SKSE::SerializationInterface &a_serialization, const Config::Settings &a_settings)
	{
		if (!a_settings.enableSlotAndPageRemoval)
		{
			return;
		}
		if (!a_serialization.OpenRecord(kSlotAndPageCountRecord, kSlotAndPageCountVersion))
		{
			logger::error("Serialization: SKSE co-save could not open the slot and page count record!");
			return;
		}
		bool written = a_serialization.WriteRecordData(a_settings.numberOfPages);
		for (const auto slotCount : PagesAddAndRemove::Get().Snapshot())
		{
			written = written && a_serialization.WriteRecordData(slotCount);
		}
		if (!written)
		{
			logger::error("Serialization: SKSE co-save writing the slot and page counts failed and will load with Number of Pages and Number of Slots!");
		}
	}

	static void LoadSlotAndPageCounts(SKSE::SerializationInterface &a_serialization, const Config::Settings &a_settings)
	{
		if (!a_settings.enableSlotAndPageRemoval)
		{
			return;
		}
		std::int32_t pageCount = 0;
		PagesAddAndRemove::SlotCountArray slotCounts{};
		bool read = a_serialization.ReadRecordData(pageCount) == sizeof(pageCount);
		for (auto &slotCount : slotCounts)
		{
			read = read && a_serialization.ReadRecordData(slotCount) == sizeof(slotCount);
			slotCount = std::max(slotCount, Core::kNoSlots);
		}
		if (!read)
		{
			logger::error("Serialization: SKSE co-save slot and page count record is damaged, Number of Pages and Number of Slots are used!");
			return;
		}
		Config::SettingsStore::Get().SetNumberOfPages(pageCount);
		PagesAddAndRemove::Get().Restore(slotCounts);
		logger::info("Serialization: SKSE co-save slot and page counts loaded, {} page(s)", pageCount);
	}

	static void SaveItemSlotStacking(SKSE::SerializationInterface &a_serialization, const Config::Settings &a_settings)
	{
		if (!a_settings.enableItemSlotStacking)
		{
			return;
		}
		if (!a_serialization.OpenRecord(kItemSlotStackingRecord, kItemSlotStackingVersion))
		{
			logger::error("Serialization: SKSE co-save could not open the Item Slot Stacking record!");
			return;
		}
		const auto stacks = ItemSlotStacking::Get().Snapshot();
		const int pageCount = a_settings.enablePages ? a_settings.numberOfPages : Core::kOnePage;
		const int slotCount = a_settings.numberOfSlots;
		bool written = a_serialization.WriteRecordData(static_cast<std::uint32_t>(pageCount)) && a_serialization.WriteRecordData(static_cast<std::uint32_t>(slotCount));
		for (int page = 0; page < pageCount; ++page)
		{
			for (int slot = 0; slot < slotCount; ++slot)
			{
				const auto &stack = stacks[static_cast<std::size_t>(page)][static_cast<std::size_t>(slot)];
				SlotArray items{};
				std::ranges::copy(stack.items, items.begin());
				written = written && a_serialization.WriteRecordData(static_cast<std::uint32_t>(stack.position)) &&
						  WriteSlots(a_serialization, items, static_cast<std::int32_t>(stack.items.size()));
			}
		}
		if (!written)
		{
			logger::error("Serialization: SKSE co-save writing the Item Slot Stacking items failed and will load without them!");
		}
	}

	static void LoadItemSlotStacking(SKSE::SerializationInterface &a_serialization)
	{
		ItemSlotStacking::StackArray stacks{};
		std::uint32_t pageCount = 0;
		std::uint32_t slotCount = Core::kNoSlots;
		bool read = a_serialization.ReadRecordData(pageCount) == sizeof(pageCount) && a_serialization.ReadRecordData(slotCount) == sizeof(slotCount);
		for (std::uint32_t page = 0; read && page < pageCount; ++page)
		{
			for (std::uint32_t slot = 0; read && slot < slotCount; ++slot)
			{
				std::uint32_t position = 0;
				SlotArray items{};
				read = a_serialization.ReadRecordData(position) == sizeof(position) && ReadSlots(a_serialization, items);
				if (read && page < stacks.size() && slot < stacks[page].size())
				{
					auto &stack = stacks[page][slot];
					for (std::size_t i = 0; i < items.size(); ++i)
					{
						if (i == position)
						{
							stack.position = static_cast<int>(stack.items.size());
						}
						if (i == position || !items[i].IsEmpty())
						{
							stack.items.push_back(std::move(items[i]));
						}
					}
					if (stack.items.size() < ItemSlotStacking::kMinItems)
					{
						stack = {};
					}
				}
			}
		}
		if (!read)
		{
			logger::error("Serialization: SKSE co-save Item Slot Stacking record is damaged, the slots keep only the item showen!");
			return;
		}
		ItemSlotStacking::Get().Restore(std::move(stacks));
		logger::info("Serialization: SKSE co-save Item Slot Stacking items loaded");
	}

	static void OnSave(SKSE::SerializationInterface *a_serialization)
	{
		const auto settings = Config::SettingsStore::Get().Snapshot();
		const auto pages = Pages::Get().Snapshot();
		SaveFirstPage(*a_serialization, pages[Core::kFirstPage], settings);
		SaveExtraPages(*a_serialization, pages, settings);
		SaveSlotAndPageCounts(*a_serialization, settings);
		SaveItemSlotStacking(*a_serialization, settings);
	}

	static void OnLoad(SKSE::SerializationInterface *a_serialization)
	{
		const auto settings = Config::SettingsStore::Get().Snapshot();
		SlotArray slots{};
		std::uint32_t type = 0;
		std::uint32_t version = 0;
		std::uint32_t length = 0;
		while (a_serialization->GetNextRecordInfo(type, version, length))
		{
			if (type == kSlotsRecord && version == kSlotsVersion)
			{
				if (!ReadSlots(*a_serialization, slots))
				{
					logger::error("Serialization: SKSE co-save slot record is damaged, the slots are left empty!");
					slots = {};
				}
			}
			else if (type == kPagesRecord && version == kPagesVersion)
			{
				LoadExtraPages(*a_serialization, settings);
			}
			else if (type == kSlotAndPageCountRecord && version == kSlotAndPageCountVersion)
			{
				LoadSlotAndPageCounts(*a_serialization, settings);
			}
			else if (type == kItemSlotStackingRecord && version == kItemSlotStackingVersion)
			{
				LoadItemSlotStacking(*a_serialization);
			}
			else
			{
				logger::warn("Serialization: SKSE co-save skipped unknown record {:08X} version {}", type, version);
			}
		}

		SlotStore::Get().ReplaceAll(slots);
		logger::info("Serialization: SKSE co-save {} slot(s) loaded", std::ranges::count_if(slots, [](const AssignedItem &a_slot)
																							{ return !a_slot.IsEmpty(); }));
	}

	static void OnRevert(SKSE::SerializationInterface *)
	{
		SlotStore::Get().ReplaceAll({});
		Pages::Get().Revert();
		PagesAddAndRemove::Get().Reset(Config::SettingsStore::Get().Snapshot());
		ItemSlotStacking::Get().Revert();
		EquipController::Get().Revert();
	}

	void Register()
	{
		const auto *serialization = SKSE::GetSerializationInterface();
		if (!serialization)
		{
			logger::error("Serialization: SKSE serialization is unavailable, the slots will not be saved!");
			return;
		}
		serialization->SetUniqueID(kCoSaveID);
		serialization->SetSaveCallback(OnSave);
		serialization->SetLoadCallback(OnLoad);
		serialization->SetRevertCallback(OnRevert);
	}
}
