#include "UI/OrbitMenu/Icons/SwfFileCache.h"

namespace Orbit::UI::OrbitMenu
{
	static RE::GPtr<RE::GFxMovieDef> LoadFile(const std::string &a_source)
	{
		std::string path = "Interface/" + a_source;
		std::ranges::replace(path, '\\', '/');

		RE::GPtr<RE::GFxMovieDef> file;
		auto *manager = RE::BSScaleformManager::GetSingleton();
		if (manager && manager->loader && RE::BSScaleformManager::FileExists(path.c_str()))
		{
			const auto flags = static_cast<RE::GFxLoader::LoadConstants>(RE::GFxLoader::kLoadKeepBindData | RE::GFxLoader::kLoadWaitCompletion);
			file.reset(manager->loader->CreateMovie(path.c_str(), flags));
		}
		if (!file)
		{
			logger::warn("Swf File Cache: Icon file {} could not be loaded! Slots using it will show no icon!", path);
			return nullptr;
		}
		file->Release();
		logger::info("Swf File Cache: Icon file {} loaded", path);
		return file;
	}

	RE::GFxMovieDef *SwfFileCache::LoadOnce(const std::string &a_source)
	{
		if (!_files.contains(a_source))
		{
			_files[a_source] = LoadFile(a_source);
		}
		return _files[a_source].get();
	}

	void SwfFileCache::ReportMissingIcon(const std::string &a_source, const std::string &a_label)
	{
		if (_missingIcons.insert(a_source + '|' + a_label).second)
		{
			logger::warn("Swf File Cache: Icon {} not found in {}! Slot shows no icon!", a_label, a_source);
		}
	}
}
