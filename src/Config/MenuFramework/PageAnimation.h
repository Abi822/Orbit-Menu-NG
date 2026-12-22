#pragma once

#include "Config/MenuFramework/MFBase.h"

namespace Orbit::Config::MenuFramework
{
	class PageAnimation : public MFBase
	{
	public:
		explicit PageAnimation(Settings &a_settings) : MFBase(a_settings) {}
		void Draw();
	};
}
