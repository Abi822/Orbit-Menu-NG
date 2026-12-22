#pragma once

#include "Config/MenuFramework/MFBase.h"

namespace Orbit::Config::MenuFramework
{
	class PageSlot : public MFBase
	{
	public:
		explicit PageSlot(Settings &a_settings) : MFBase(a_settings) {}
		void Draw();
	};
}
