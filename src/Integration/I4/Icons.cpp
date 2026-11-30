#include "Integration/I4/Icons.h"
#include "Integration/I4/ItemData.h"
#include "Integration/I4/RuleParser.h"
#include <fstream>
#include <nlohmann/json.hpp>

namespace Orbit::Integration::I4
{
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
			logger::info("Icons: I4 is not installed.");
			return;
		}
		const std::filesystem::path folder{std::u8string{a_path.begin(), a_path.end()}};
		if (folder.has_root_name() || folder.relative_path().empty())
		{
			logger::warn("Icons: {} is not a folder inside Data", a_path);
			return;
		}
		auto *data = RE::TESDataHandler::GetSingleton();
		if (!data)
		{
			return;
		}

		std::size_t files = 0;
		for (const auto *file : data->files)
		{
			if (!file || file->recordFlags.none(RE::TESFile::RecordFlag::kChecked))
			{
				continue;
			}
			const auto path = std::filesystem::path{"Data"} / folder.relative_path() / std::filesystem::path{file->fileName}.replace_extension(".json");
			std::ifstream stream{path};
			if (!stream)
			{
				continue;
			}
			const auto root = nlohmann::json::parse(stream, nullptr, false, true);
			if (root.is_discarded() || !root.contains("rules") || !root["rules"].is_array())
			{
				logger::warn("Icons: could not read {}", SKSE::stl::utf16_to_utf8(path.native()).value_or(std::string{}));
				continue;
			}
			++files;
			for (const auto &rule : root["rules"])
			{
				if (auto parsed = ParseRule(rule))
				{
					_rules.push_back(std::move(*parsed));
				}
			}
		}
		logger::info("Icons: {} icon mapping(s) from {} rule file(s)", _rules.size(), files);
	}

	Icons::Look Icons::Evaluate(const RE::TESForm &a_form, bool a_equipped, Look a_look) const
	{
		auto itemData = ItemDataFor(a_form, a_equipped);
		itemData["iconLabel"] = a_look.iconLabel;
		if (a_look.iconColor)
		{
			itemData["iconColor"] = static_cast<double>(*a_look.iconColor);
		}

		for (const auto &rule : _rules)
		{
			if (rule.Matches(itemData))
			{
				for (const auto &[name, value] : rule.info)
				{
					itemData[name] = value;
				}
			}
		}
		for (const auto &rule : _rules)
		{
			if (rule.Matches(itemData))
			{
				for (const auto &[name, value] : rule.icon)
				{
					itemData[name] = value;
				}
			}
		}

		if (const auto source = itemData.find("iconSource"); source != itemData.end())
		{
			const auto *path = std::get_if<std::string>(&source->second);
			a_look.iconSource = path ? *path : std::string{};
		}
		if (const auto *label = std::get_if<std::string>(&itemData["iconLabel"]))
		{
			a_look.iconLabel = *label;
		}
		const auto *color = std::get_if<double>(&itemData["iconColor"]);
		a_look.iconColor = color ? std::optional{static_cast<std::uint32_t>(*color)} : std::nullopt;
		return a_look;
	}
}
