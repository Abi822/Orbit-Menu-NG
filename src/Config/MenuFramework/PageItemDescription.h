#pragma once

#include "Config/MenuFramework/MFBase.h"

namespace Orbit::Config::MenuFramework
{
	class PageItemDescription : public MFBase
	{
	public:
		explicit PageItemDescription(Settings &a_settings) : MFBase(a_settings) {}
		void Draw();
	};
}
