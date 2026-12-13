#pragma once

#include "Config/Settings.h"
#include <d3d11.h>
#include <map>
#include <wrl/client.h>

namespace Orbit::Integration::ImGuiIcons
{
	struct KeyIcon
	{
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> texture;
		float widthPerHeight = 1.0f;
		float Width(float a_height) const { return widthPerHeight * a_height; }
	};

	class KeyIcons
	{
	public:
		static bool IsInstalled(const std::string &a_path);
		void Update(const Config::Settings &a_settings, std::uint32_t a_settingsChanges, bool a_gamepad);
		const KeyIcon *Find(std::uint32_t a_key) const;

	private:
		void LoadIcons(const Config::Settings &a_settings, bool a_gamepad);
		std::map<std::uint32_t, KeyIcon> _icons;
		std::filesystem::path _folder;
		const RE::BSPCGamepadDeviceDelegate *_gamepad = nullptr;
		std::uint32_t _seenSettingsChanges = 0;
	};
}
