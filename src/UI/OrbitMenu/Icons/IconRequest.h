#pragma once

#include "Core/SlotView.h"
#include "UI/Skins/Skin.h"

namespace Orbit::UI::OrbitMenu
{
	struct IconRequest
	{
		std::filesystem::path skinFile;
		Core::ItemIcon icon;
		static IconRequest FindIcon(const Core::SlotView &a_view, const Skins::Skin &a_skin);
		bool IsEmpty() const { return skinFile.empty() && icon.label.empty(); }
		bool operator==(const IconRequest &) const = default;
	};
}
