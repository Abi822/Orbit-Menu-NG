#pragma once

#include "Config/MenuFramework/MFBase.h"

namespace Orbit::Config::MenuFramework
{
	class PageSlowMotion : public MFBase
	{
	public:
		explicit PageSlowMotion(Settings &a_settings) : MFBase(a_settings) {}
		void Draw();
	};
}
