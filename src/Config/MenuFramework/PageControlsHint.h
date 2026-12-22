#pragma once

#include "Config/MenuFramework/MFBase.h"

namespace Orbit::Config::MenuFramework
{
	class PageControlsHint : public MFBase
	{
	public:
		explicit PageControlsHint(Settings &a_settings) : MFBase(a_settings) {}
		void Draw();
	};
}
