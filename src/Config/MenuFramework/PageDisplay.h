#pragma once

#include "Config/MenuFramework/MFBase.h"

namespace Orbit::Config::MenuFramework
{
	class PageDisplay : public MFBase
	{
	public:
		explicit PageDisplay(Settings &a_settings) : MFBase(a_settings) {}
		void Draw();
	};
}
