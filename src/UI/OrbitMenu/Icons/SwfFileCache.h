#pragma once

namespace Orbit::UI::OrbitMenu
{
	class SwfFileCache
	{
	public:
		RE::GFxMovieDef *LoadOnce(const std::string &a_source);
		void ReportMissingIcon(const std::string &a_source, const std::string &a_label);

	private:
		std::map<std::string, RE::GPtr<RE::GFxMovieDef>> _files;
		std::set<std::string> _missingIcons;
	};
}
