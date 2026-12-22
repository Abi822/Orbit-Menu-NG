#pragma once

#include "Config/MenuFramework/MFBase.h"

namespace Orbit::Config::MenuFramework
{
	class PageSettings : public MFBase
	{
	public:
		explicit PageSettings(Settings &a_settings) : MFBase(a_settings) {}
		void Draw();
	};
}
