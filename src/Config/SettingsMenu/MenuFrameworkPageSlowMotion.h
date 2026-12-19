#pragma once

#include "Config/SettingsMenu/MenuFrameworkBase.h"

namespace Orbit::Config::SettingsMenu
{
	class MenuFrameworkPageSlowMotion : public MenuFrameworkBase
	{
	public:
		explicit MenuFrameworkPageSlowMotion(Settings &a_settings) : MenuFrameworkBase(a_settings) {}
		void Draw();
	};
}
