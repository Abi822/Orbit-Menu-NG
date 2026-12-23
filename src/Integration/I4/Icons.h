#pragma once

#include "Core/SlotView.h"
#include "Integration/I4/Rules.h"

namespace Orbit::Integration::I4
{
	class Icons
	{
	public:
		static Icons &Get();
		static bool IsInstalled();
		void Load(std::string_view a_path);
		Core::ItemType ChangeType(Values &a_itemData, const Core::ItemType &a_type) const;
		Core::ItemIcon ChangeIcon(Values a_itemData, Core::ItemIcon a_icon) const;

	private:
		Icons() = default;
		bool LoadFile(const std::filesystem::path &a_path);
		std::vector<Rule> _rules;
	};
}
