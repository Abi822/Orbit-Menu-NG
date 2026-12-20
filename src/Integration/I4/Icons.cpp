#include "Integration/I4/Icons.h"
#include "Integration/I4/ItemData.h"
#include "Integration/I4/RuleParser.h"
#include <fstream>
#include <glaze/json.hpp>

namespace Orbit::Integration::I4
{
	struct RuleFile
	{
		std::vector<glz::raw_json> rules;
	};

	struct ReadOptions : glz::opts
	{
		bool validate_utf8 = false;
	};

	constexpr ReadOptions kReadOptions{{.comments = true, .error_on_unknown_keys = false}};

	Icons &Icons::Get()
	{
		static Icons instance;
		return instance;
	}

	bool Icons::IsInstalled()
	{
		return GetModuleHandleW(L"InventoryInjector.dll") != nullptr;
	}

	void Icons::Load(std::string_view a_path)
	{
		_rules.clear();
		if (!IsInstalled())
		{
			logger::info("I4 Icons: I4 is not installed.");
			return;
		}
		const std::filesystem::path folder{std::u8string{a_path.begin(), a_path.end()}};
		if (folder.has_root_name() || folder.relative_path().empty())
		{
			logger::warn("I4 Icons: {} is not a folder inside Data", a_path);
			return;
		}
		auto *data = RE::TESDataHandler::GetSingleton();
		if (!data)
		{
			return;
		}

		std::size_t fileCount = 0;
		for (const auto *file : data->files)
		{
			if (!file || file->recordFlags.none(RE::TESFile::RecordFlag::kChecked))
			{
				continue;
			}
			if (LoadFile(std::filesystem::path{"Data"} / folder.relative_path() / std::filesystem::path{file->fileName}.replace_extension(".json")))
			{
				++fileCount;
			}
		}
		logger::info("I4 Icons: {} icon mapping(s) from {} rule file(s)", _rules.size(), fileCount);
	}

	Core::ItemType Icons::ChangeType(Values &a_itemData, const Core::ItemType &a_type) const
	{
		for (const auto &rule : _rules)
		{
			if (rule.Matches(a_itemData))
			{
				for (const auto &[name, value] : rule.info)
				{
					a_itemData[name] = value;
				}
			}
		}
		return ItemTypeIn(a_itemData, a_type);
	}

	Icons::Look Icons::ChangeIcon(Values a_itemData, const Items::Icons::SkyUIIcon &a_icon) const
	{
		Look look{.iconLabel = std::string{a_icon.label}, .iconColor = a_icon.color};
		a_itemData["iconLabel"] = look.iconLabel;
		if (look.iconColor)
		{
			a_itemData["iconColor"] = static_cast<double>(*look.iconColor);
		}
		for (const auto &rule : _rules)
		{
			if (rule.Matches(a_itemData))
			{
				for (const auto &[name, value] : rule.icon)
				{
					a_itemData[name] = value;
				}
			}
		}

		if (const auto source = a_itemData.find("iconSource"); source != a_itemData.end())
		{
			const auto *path = std::get_if<std::string>(&source->second);
			look.iconSource = path ? *path : std::string{};
		}
		if (const auto *label = std::get_if<std::string>(&a_itemData["iconLabel"]))
		{
			look.iconLabel = *label;
		}
		const auto *color = std::get_if<double>(&a_itemData["iconColor"]);
		look.iconColor = color ? std::optional{static_cast<std::uint32_t>(*color)} : std::nullopt;
		return look;
	}

	bool Icons::LoadFile(const std::filesystem::path &a_path)
	{
		std::ifstream stream{a_path};
		if (!stream)
		{
			return false;
		}
		std::string text{std::istreambuf_iterator<char>{stream}, {}};
		if (text.starts_with("\xEF\xBB\xBF"))
		{
			text.erase(0, 3);
		}

		const auto name = SKSE::stl::utf16_to_utf8(a_path.native()).value_or(std::string{});
		RuleFile file;
		bool broken = static_cast<bool>(glz::read<kReadOptions>(file, text));
		if (broken && file.rules.empty())
		{
			logger::warn("I4 Icons: Could not read {}", name);
			return false;
		}
		const auto rulesBefore = _rules.size();
		for (const auto &json : file.rules)
		{
			glz::generic_sorted::object_t rule;
			if (glz::read<kReadOptions>(rule, json.str))
			{
				broken = true;
			}
			else if (auto parsed = ParseRule(rule))
			{
				_rules.push_back(std::move(*parsed));
			}
		}
		if (broken)
		{
			logger::warn("I4 Icons: {} has errors, {} rule(s) could be read", name, _rules.size() - rulesBefore);
		}
		return true;
	}
}
