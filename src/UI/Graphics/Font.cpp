#include "UI/Graphics/Font.h"
#include "JostMedium.h"
#include <imgui.h>

namespace Orbit::UI::Graphics
{
	constexpr float kFontSize = 32.0f;

	static std::filesystem::path FontFolder(std::string_view a_path)
	{
		const std::filesystem::path path{std::u8string{a_path.begin(), a_path.end()}};
		if (path.has_root_name() || path.relative_path().empty())
		{
			return {};
		}
		return std::filesystem::path{"Data"} / path.relative_path();
	}

	static std::filesystem::path FirstFont(const std::filesystem::path &a_folder)
	{
		std::filesystem::path font;
		std::error_code error;
		for (std::filesystem::directory_iterator it{a_folder, error}, end; !error && it != end; it.increment(error))
		{
			std::error_code fileError;
			const auto extension = it->path().extension();
			const bool isFont = _wcsicmp(extension.c_str(), L".ttf") == 0 || _wcsicmp(extension.c_str(), L".otf") == 0;
			if (!isFont || !it->is_regular_file(fileError))
			{
				continue;
			}
			if (font.empty() || _wcsicmp(it->path().filename().c_str(), font.filename().c_str()) < 0)
			{
				font = it->path();
			}
		}
		return font;
	}

	static std::filesystem::path FindFont(const Config::Settings &a_settings)
	{
		if (auto font = FirstFont(FontFolder(a_settings.fontTranslationPriority)); !font.empty())
		{
			return font;
		}
		return FirstFont(FontFolder(a_settings.fontPath));
	}

	static ImFont *AddFont(ImFontAtlas &a_atlas, const std::filesystem::path &a_file)
	{
		if (a_file.empty())
		{
			return nullptr;
		}
		const auto path = SKSE::stl::utf16_to_utf8(a_file.native()).value_or(std::string{});
		if (ImFont *font = a_atlas.AddFontFromFileTTF(path.c_str(), kFontSize))
		{
			logger::info("Font: Orbit Menu font: {}", path);
			return font;
		}
		logger::warn("Font: Could not load font {}", path);
		return nullptr;
	}

	ImFont *LoadFont(ImFontAtlas &a_atlas, const Config::Settings &a_settings)
	{
		if (ImFont *font = AddFont(a_atlas, FindFont(a_settings)))
		{
			return font;
		}

		ImFontConfig config;
		config.FontDataOwnedByAtlas = false;
		if (ImFont *font = a_atlas.AddFontFromMemoryTTF(const_cast<unsigned char *>(kJostMedium), static_cast<int>(sizeof(kJostMedium)), kFontSize, &config))
		{
			logger::info("Font: Using default font");
			return font;
		}

		logger::warn("Font: No font found. Using ImGui built-in font.");
		return a_atlas.AddFontDefault();
	}
}
