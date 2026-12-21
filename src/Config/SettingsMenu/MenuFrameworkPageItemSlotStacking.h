#pragma once

#include "Config/SettingsMenu/MenuFrameworkBase.h"

namespace Orbit::Config::SettingsMenu
{
	class MenuFrameworkPageItemSlotStacking : public MenuFrameworkBase
	{
	public:
		explicit MenuFrameworkPageItemSlotStacking(Settings &a_settings) : MenuFrameworkBase(a_settings) {}
		void Draw();
	};
}
