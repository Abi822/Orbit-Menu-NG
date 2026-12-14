#pragma once

#include "Integration/I4/Rules.h"
#include "Items/ItemTypeIcons.h"

namespace Orbit::Integration::I4
{
	class Icons
	{
	public:
		struct Look
		{
			std::string iconSource;
			std::string iconLabel;
			std::optional<std::uint32_t> iconColor;
		};

		static Icons &Get();
		static bool IsInstalled();
		void Load(std::string_view a_path);
		Core::ItemType ChangeType(Values &a_itemData, const Core::ItemType &a_type) const;
		Look ChangeIcon(Values a_itemData, const Items::Icons::SkyUIIcon &a_icon) const;

	private:
		Icons() = default;
		bool LoadFile(const std::filesystem::path &a_path);
		std::vector<Rule> _rules;
	};
}
