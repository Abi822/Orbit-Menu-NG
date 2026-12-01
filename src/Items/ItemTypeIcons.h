#pragma once

#include "Core/ItemType.h"

namespace Orbit::Items::Icons
{
	struct SkyUIIcon
	{
		std::string_view label;
		std::optional<std::uint32_t> color;
	};

	Core::ItemType ItemTypeOf(const RE::TESForm &a_form);
	SkyUIIcon SkyUIIconFor(const Core::ItemType &a_type);
	std::uint32_t BodyPartFromMask(std::uint32_t a_slotMask);
}
