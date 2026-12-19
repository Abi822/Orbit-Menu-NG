#pragma once

#include "Config/SettingsMenu/MenuFrameworkBase.h"

namespace Orbit::Config::SettingsMenu
{
	class MenuFrameworkPageQuickSlotCycle : public MenuFrameworkBase
	{
	public:
		explicit MenuFrameworkPageQuickSlotCycle(Settings &a_settings) : MenuFrameworkBase(a_settings) {}
		void Draw();
	};
}
