#pragma once

#include "Config/Settings.h"
#include "UI/OrbitMenu/Icons/IconRequest.h"
#include "UI/Skins/Skin.h"

namespace Orbit::UI::OrbitMenu
{
	class IconPreload
	{
	public:
		void FindPageIcons(const Config::Settings &a_settings, const Skins::Skin &a_skin);
		const std::vector<IconRequest> &PageIcons() const { return _pageIcons; }

	private:
		std::vector<IconRequest> _pageIcons;
	};
}
