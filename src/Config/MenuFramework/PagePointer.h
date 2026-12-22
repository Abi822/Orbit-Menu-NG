#pragma once

#include "Config/MenuFramework/MFBase.h"

namespace Orbit::Config::MenuFramework
{
	class PagePointer : public MFBase
	{
	public:
		explicit PagePointer(Settings &a_settings) : MFBase(a_settings) {}
		void Draw();
	};
}
