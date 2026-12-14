#pragma once

#include "Core/ItemType.h"
#include <map>
#include <unordered_map>

namespace Orbit::UI::Skins
{
	enum class Part
	{
		kItemDescriptionBackground,
		kSlot,
		kSlotHovered,
		kSlotEquipped,
		kSlotGlow,
		kPointer,
		kSlotKeyBackground,
		kPageIndicatorActive,
		kPageIndicatorInactive,
		kControlsHintBackground
	};

	inline constexpr std::size_t kPartCount = 10;

	class Skin
	{
	public:
		void Load(const std::string &a_path);
		std::uint32_t ChangeCount() const { return _changes; }
		const std::filesystem::path &PartFile(Part a_part) const;
		std::filesystem::path IconFile(const RE::TESForm &a_form, const Core::ItemType &a_type) const;

	private:
		void Index(const std::filesystem::path &a_folder);
		std::filesystem::path KeywordIcon(const RE::TESForm &a_form) const;
		std::string _path;
		bool _loaded = false;
		std::uint32_t _changes = 0;
		std::array<std::filesystem::path, kPartCount> _parts{};
		std::unordered_map<RE::FormID, std::filesystem::path> _itemIcons;
		std::map<std::string, std::filesystem::path, std::less<>> _keywordIcons;
		std::map<std::string, std::filesystem::path, std::less<>> _typeIcons;
	};
}
