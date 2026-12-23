#include "UI/Skins/Skin.h"
#include "UI/Skins/SkinTypeIcons.h"
#include <charconv>

namespace Orbit::UI::Skins
{
	struct PartName
	{
		std::string_view name;
		Part part;
	};

	constexpr std::array kPartNames{PartName{"orbit_background", Part::kItemDescriptionBackground},
									PartName{"wheel_background", Part::kItemDescriptionBackground},
									PartName{"slot_background", Part::kSlot},
									PartName{"slot_highlighted_background", Part::kSlotHovered},
									PartName{"slot_active_background", Part::kSlotEquipped},
									PartName{"orbit_slot_glow", Part::kSlotGlow},
									PartName{"orbit_pointer", Part::kPointer},
									PartName{"slot_key_background", Part::kSlotKeyBackground},
									PartName{"orbit_indicator_active", Part::kPageIndicatorActive},
									PartName{"wheel_indicator_active", Part::kPageIndicatorActive},
									PartName{"orbit_indicator_inactive", Part::kPageIndicatorInactive},
									PartName{"wheel_indicator_inactive", Part::kPageIndicatorInactive},
									PartName{"controls_hint_background", Part::kControlsHintBackground}};

	static std::filesystem::path SkinFolder(std::string_view a_path)
	{
		while (!a_path.empty() && (a_path.front() == '\\' || a_path.front() == '/'))
		{
			a_path.remove_prefix(1);
		}
		const std::filesystem::path path{std::u8string{a_path.begin(), a_path.end()}};
		if (path.empty() || path.has_root_name())
		{
			return {};
		}
		return std::filesystem::path{"Data"} / path;
	}

	static std::vector<std::filesystem::path> SkinFiles(const std::filesystem::path &a_folder)
	{
		std::vector<std::filesystem::path> files;
		std::error_code error;
		for (std::filesystem::recursive_directory_iterator it{a_folder, error}, end; !error && it != end; it.increment(error))
		{
			std::error_code fileError;
			if (it->is_regular_file(fileError) && _wcsicmp(it->path().extension().c_str(), L".svg") == 0)
			{
				files.push_back(it->path());
			}
		}
		return files;
	}

	static RE::FormID ItemFormID(RE::TESDataHandler &a_data, std::string_view a_name)
	{
		auto separator = a_name.rfind("_0x");
		if (separator == std::string_view::npos)
		{
			separator = a_name.rfind("_0X");
		}
		if (separator == std::string_view::npos)
		{
			return Core::kFormIDNone;
		}
		const auto digits = a_name.substr(separator + 3);
		RE::FormID localID = Core::kFormIDNone;
		const auto [end, error] = std::from_chars(digits.data(), digits.data() + digits.size(), localID, 16);
		if (error != std::errc{} || end != digits.data() + digits.size())
		{
			return Core::kFormIDNone;
		}
		const auto *form = a_data.LookupForm(localID, a_name.substr(0, separator));
		return form ? form->GetFormID() : Core::kFormIDNone;
	}

	void Skin::Load(const std::string &a_path)
	{
		++_changes;
		const auto folder = SkinFolder(a_path);
		if (folder.empty())
		{
			logger::info("Skin: {} is not a folder, using the built-in look", a_path);
			return;
		}
		AddFiles(folder);

		const auto folderName = SKSE::stl::utf16_to_utf8(folder.native()).value_or(std::string{});
		const auto imageCount = std::ranges::count_if(_parts, [](const std::filesystem::path &a_file)
													  { return !a_file.empty(); });
		if (imageCount == 0 && _typeIcons.empty() && _keywordIcons.empty() && _itemIcons.empty())
		{
			logger::info("Skin: Using the built-in look (no skin files in {})", folderName);
			return;
		}
		logger::info("Skin: Found {}: {} menu image(s), {} type icon(s), {} item icon(s), {} keyword icon(s)", folderName, imageCount,
					 _typeIcons.size(), _itemIcons.size(), _keywordIcons.size());
	}

	void Skin::Clear()
	{
		_parts = {};
		_itemIcons.clear();
		_keywordIcons.clear();
		_typeIcons.clear();
		++_changes;
		logger::info("Skin: Using the built-in look");
	}

	const std::filesystem::path &Skin::PartFile(Part a_part) const
	{
		return _parts[static_cast<std::size_t>(a_part)];
	}

	std::filesystem::path Skin::IconFile(const RE::TESForm &a_form, const Core::ItemType &a_type) const
	{
		if (const auto item = _itemIcons.find(a_form.GetFormID()); item != _itemIcons.end())
		{
			return item->second;
		}
		if (auto icon = KeywordIcon(a_form); !icon.empty())
		{
			return icon;
		}
		if (const auto type = _typeIcons.find(TypeIconName(a_type)); type != _typeIcons.end())
		{
			return type->second;
		}
		return {};
	}

	void Skin::AddFiles(const std::filesystem::path &a_folder)
	{
		auto *data = RE::TESDataHandler::GetSingleton();
		std::array<std::size_t, kPartCount> partRanks{};
		partRanks.fill(kPartNames.size());
		for (const auto &file : SkinFiles(a_folder))
		{
			const auto name = SKSE::stl::utf16_to_utf8(file.stem().native()).value_or(std::string{});
			if (const auto entry = std::ranges::find(kPartNames, name, &PartName::name); entry != kPartNames.end())
			{
				const auto rank = static_cast<std::size_t>(entry - kPartNames.begin());
				const auto part = static_cast<std::size_t>(entry->part);
				if (rank < partRanks[part])
				{
					partRanks[part] = rank;
					_parts[part] = file;
				}
			}
			else if (name.starts_with("FID_"))
			{
				if (const auto formID = data ? ItemFormID(*data, name.substr(4)) : Core::kFormIDNone; formID != Core::kFormIDNone)
				{
					_itemIcons.emplace(formID, file);
				}
			}
			else if (name.starts_with("KWD_"))
			{
				_keywordIcons.emplace(name.substr(4), file);
			}
			else
			{
				_typeIcons.emplace(name, file);
			}
		}
	}

	std::filesystem::path Skin::KeywordIcon(const RE::TESForm &a_form) const
	{
		const auto *keywords = a_form.As<RE::BGSKeywordForm>();
		if (!keywords || _keywordIcons.empty())
		{
			return {};
		}
		auto best = _keywordIcons.end();
		for (std::uint32_t i = 0; i < keywords->numKeywords; ++i)
		{
			const auto *keyword = keywords->keywords[i];
			const char *name = keyword ? keyword->GetFormEditorID() : nullptr;
			if (!name)
			{
				continue;
			}
			const auto found = _keywordIcons.find(std::string_view{name});
			if (found != _keywordIcons.end() && (best == _keywordIcons.end() || found->first < best->first))
			{
				best = found;
			}
		}
		return best != _keywordIcons.end() ? best->second : std::filesystem::path{};
	}
}
