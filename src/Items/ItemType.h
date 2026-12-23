#pragma once

#include "Core/ItemType.h"

namespace Orbit::Items
{
	Core::ItemType GetItemType(const RE::TESForm &a_form);
	std::uint32_t BodyPartFromMask(std::uint32_t a_slotMask);
}
