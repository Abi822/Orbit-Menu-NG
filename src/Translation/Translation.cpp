#include "Translation/Translation.h"
#include <fstream>
#include <glaze/json.hpp>
#include <map>

namespace Orbit::Translation
{
	static std::map<std::string, std::string, std::less<>> translations;

	static void LoadFile(const std::filesystem::path &a_file)
	{
		const auto name = SKSE::stl::utf16_to_utf8(a_file.filename().native()).value_or(std::string{});
		std::ifstream stream{a_file};
		std::string text{std::istreambuf_iterator<char>{stream}, {}};
		if (text.starts_with("\xEF\xBB\xBF"))
		{
			text.erase(0, 3);
		}
		glz::generic_sorted::object_t root;
		if (glz::read<glz::opts{.comments = true}>(root, text))
		{
			logger::warn("Translation: Could not read {}", name);
			return;
		}
		std::size_t textCount = 0;
		for (const auto &[english, value] : root)
		{
			const auto *translated = value.get_if<std::string>();
			if (translated && !translated->empty() && *translated != english && translations.emplace(english, *translated).second)
			{
				++textCount;
			}
		}
		logger::info("Translation: {} translated text(s) loaded from {}", textCount, name);
	}

	void LoadTranslation(std::string_view a_path)
	{
		const std::filesystem::path path{std::u8string{a_path.begin(), a_path.end()}};
		if (path.has_root_name() || path.relative_path().empty())
		{
			return;
		}
		std::error_code error;
		for (std::filesystem::directory_iterator it{std::filesystem::path{"Data"} / path.relative_path(), error}, end; !error && it != end; it.increment(error))
		{
			std::error_code fileError;
			if (it->is_regular_file(fileError) && _wcsicmp(it->path().extension().c_str(), L".json") == 0)
			{
				LoadFile(it->path());
			}
		}
	}

	std::string_view Translate(std::string_view a_english)
	{
		if (translations.empty())
		{
			return a_english;
		}
		const auto found = translations.find(a_english);
		return found == translations.end() ? a_english : std::string_view{found->second};
	}

	const char *Translate(const char *a_english)
	{
		if (translations.empty())
		{
			return a_english;
		}
		const auto found = translations.find(std::string_view{a_english});
		return found == translations.end() ? a_english : found->second.c_str();
	}
}
