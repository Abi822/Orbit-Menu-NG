#pragma once

#include "Core/Slots.h"

namespace Orbit::UI::OrbitMenu
{
	struct MenuInput
	{
		bool open = false;
		bool justOpened = false;
		bool justClosed = false;
		bool choseSlotOnClose = false;
		bool previewing = false;
		bool gamepad = false;
		bool assign = false;
		int hoveredSlot = Core::kSlotNone;
	};
}
