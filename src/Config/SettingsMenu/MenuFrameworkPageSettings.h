#pragma once

#include "Config/SettingsMenu/MenuFrameworkBase.h"

namespace Orbit::Config::SettingsMenu
{
	class MenuFrameworkPageSettings : public MenuFrameworkBase
	{
	public:
		explicit MenuFrameworkPageSettings(Settings &a_settings) : MenuFrameworkBase(a_settings) {}
		void Draw();
	};
}
