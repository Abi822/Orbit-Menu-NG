#pragma once

#include "Config/SettingsMenu/MenuFrameworkBase.h"

namespace Orbit::Config::SettingsMenu
{
	class MenuFrameworkPageDisplay : public MenuFrameworkBase
	{
	public:
		explicit MenuFrameworkPageDisplay(Settings &a_settings) : MenuFrameworkBase(a_settings) {}
		void Draw();
	};
}
