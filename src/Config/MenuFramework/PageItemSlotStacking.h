#pragma once

#include "Config/MenuFramework/MFBase.h"

namespace Orbit::Config::MenuFramework
{
	class PageItemSlotStacking : public MFBase
	{
	public:
		explicit PageItemSlotStacking(Settings &a_settings) : MFBase(a_settings) {}
		void Draw();
	};
}
