#pragma once

#include "Config/SettingsMenu/MenuFrameworkBase.h"

namespace Orbit::Config::SettingsMenu
{
	class MenuFrameworkPagePages : public MenuFrameworkBase
	{
	public:
		explicit MenuFrameworkPagePages(Settings &a_settings) : MenuFrameworkBase(a_settings) {}
		void Draw();
	};
}
