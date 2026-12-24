#pragma once

#include "Config/Settings.h"
#include "Integration/ImGuiIcons/KeyIcons.h"
#include "UI/OrbitMenu/Animation/Animation.h"
#include "UI/OrbitMenu/Content/Content.h"
#include "UI/OrbitMenu/Icons/IconCache.h"
#include "UI/OrbitMenu/Icons/IconPreload.h"
#include "UI/OrbitMenu/MenuInput.h"
#include "UI/Skins/Skin.h"
#include "UI/Skins/SkinImages.h"

namespace Orbit::UI::OrbitMenu
{
	class OrbitRenderer
	{
	public:
		static OrbitRenderer &Get();
		void LoadSkin();
		void RemoveSkin() { _removeSkin = true; }
		void PreloadContent(ImFont &a_font);
		void PreloadImages(ImVec2 a_display);
		void Draw(ImDrawList &a_drawList, ImFont &a_font, ImVec2 a_display);
		bool IsVisible() const { return _animation.IsVisible(); }
		bool IsPreviewing() const { return _preview; }
		void SetPreview(bool a_preview) { _preview = a_preview; }

	private:
		OrbitRenderer() = default;
		MenuInput ReadInput();
		bool SyncSettings();
		void UpdateContent(ImFont &a_font, const MenuInput &a_input);
		void UpdateImages(ImVec2 a_display, bool a_gamepad);
		std::atomic<bool> _preview{false};
		bool _wasPreviewing = false;
		std::uint32_t _seenOpenCount = 0;
		std::uint32_t _seenCloseCount = 0;
		Animation _animation;
		Config::Settings _settings;
		std::optional<std::uint32_t> _seenSettingsChanges;
		Skins::Skin _skin;
		std::atomic<bool> _removeSkin{false};
		Skins::SkinImages _skinImages;
		Integration::ImGuiIcons::KeyIcons _keyIcons;
		Content _content;
		IconCache _icons;
		IconPreload _iconPreload;
	};
}
