#pragma once

#include "Config/MenuFramework/MFBase.h"

namespace Orbit::Config::MenuFramework
{
	class PagePages : public MFBase
	{
	public:
		explicit PagePages(Settings &a_settings) : MFBase(a_settings) {}
		void Draw();
	};
}
