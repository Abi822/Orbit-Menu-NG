#include "Items/Assignment.h"
#include "Game/GameState.h"
#include "Input/InputManager.h"
#include "Items/ItemKind.h"
#include "Items/ItemSlotStacking.h"
#include "Translation/Translation.h"

namespace Orbit::Items
{
	static std::optional<AssignedItem> ReadHighlightedRow(RE::IMenu &a_menu)
	{
		if (!a_menu.uiMovie)
		{
			return std::nullopt;
		}

		RE::GFxValue entry;
		RE::GFxValue formID;
		if (!a_menu.uiMovie->GetVariable(&entry, "_root.Menu_mc.inventoryLists.itemList.selectedEntry") || !entry.IsObject() ||
			!entry.GetMember("formId", &formID) || !formID.IsNumber())
		{
			return std::nullopt;
		}
		AssignedItem row{static_cast<RE::FormID>(formID.GetNumber()), {}};
		if (RE::GFxValue text; entry.GetMember("text", &text) && text.IsString() && text.GetString())
		{
			row.name = text.GetString();
		}
		return row;
	}

	void Assignment::OnHighlightChanged(std::string_view a_menuName)
	{
		std::optional<AssignedItem> row;
		auto *ui = RE::UI::GetSingleton();
		if (const auto menu = ui ? ui->GetMenu(a_menuName) : nullptr)
		{
			row = ReadHighlightedRow(*menu);
		}
		std::scoped_lock lock{_lock};
		_highlighted = std::move(row);
	}

	bool Assignment::AssignHighlighted(int a_slot)
	{
		if (!Game::IsInItemMenu())
		{
			return false;
		}

		const int slotNumber = a_slot + 1;
		std::optional<AssignedItem> row;
		{
			std::scoped_lock lock{_lock};
			row = _highlighted;
		}
		if (!row)
		{
			logger::info("Assignment: Slot {}: no highlighted row", slotNumber);
			return true;
		}

		auto *form = RE::TESForm::LookupByID(row->formID);
		if (GetItemKind(form) == ItemKind::kNone)
		{
			logger::info("Assignment: Slot {}: '{}' ({:08X}) can't go on the Orbit Menu", slotNumber, row->name, row->formID);
			Game::ShowHudMessage(Translation::Translate("{} can't go on the Orbit Menu", row->name));
			return true;
		}

		const AssignedItem chosen{form->GetFormID(), row->name.empty() ? form->GetName() : row->name};
		const bool fromSlotKey = !Input::InputManager::Get().IsOrbitMenuOpen();
		const auto settings = Config::SettingsStore::Get().Snapshot();
		auto &store = SlotStore::Get();
		if (store.Slot(a_slot) == chosen)
		{
			ItemSlotStacking::Get().RemoveItem(a_slot, settings);
			logger::info("Assignment: Slot {} cleared: ({})", slotNumber, chosen.name);
			if (fromSlotKey)
			{
				Game::ShowHudMessage(Translation::Translate("{} removed from slot {}", chosen.name, slotNumber));
			}
			return true;
		}

		if (const auto previous = store.Find(chosen); previous && *previous != a_slot)
		{
			ItemSlotStacking::Get().RemoveItem(*previous, settings);
		}
		if (!settings.enableItemSlotStacking || store.Slot(a_slot).IsEmpty())
		{
			store.Assign(a_slot, chosen);
		}
		else if (!ItemSlotStacking::Get().AddItem(a_slot, chosen))
		{
			return true;
		}
		logger::info("Assignment: Slot {} assigned: {} ({:08X})", slotNumber, chosen.name, chosen.formID);
		if (fromSlotKey)
		{
			Game::ShowHudMessage(Translation::Translate("{} assigned to slot {}", chosen.name, slotNumber));
		}
		return true;
	}
}
