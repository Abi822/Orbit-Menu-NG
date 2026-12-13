#include "Integration/ImGuiIcons/KeyIcons.h"
#include "Input/KeyBinds.h"
#include "UI/Graphics/GpuTexture.h"
#include <directxtk/WICTextureLoader.h>

namespace Orbit::Integration::ImGuiIcons
{
	constexpr std::string_view kXboxButton = "360_";
	constexpr std::string_view kPlayStationButton = "PS3_";
	constexpr std::string_view kGameMouseWheel = "MouseWheel";
	constexpr std::string_view kIconMouseWheel = "Wheel";

	static std::filesystem::path IconFolder(const std::string &a_path)
	{
		const std::filesystem::path folder{std::u8string{a_path.begin(), a_path.end()}};
		if (folder.has_root_name() || folder.relative_path().empty())
		{
			return {};
		}
		return std::filesystem::path{"Data"} / folder.relative_path();
	}

	static std::filesystem::path FileName(std::uint32_t a_key)
	{
		const bool playStation = RE::ControlMap::GetSingleton()->GetGamePadType() == RE::PC_GAMEPAD_TYPE::kOrbis;
		auto name = Input::ButtonName(a_key);
		if (playStation && name.starts_with(kXboxButton))
		{
			name.replace(0, kXboxButton.size(), kPlayStationButton);
		}
		else if (name.starts_with(kGameMouseWheel))
		{
			name.replace(0, kGameMouseWheel.size(), kIconMouseWheel);
		}
		return SKSE::stl::utf8_to_utf16(name).value_or(std::wstring{}) + L".png";
	}

	static KeyIcon LoadIcon(const std::filesystem::path &a_file)
	{
		KeyIcon icon;
		std::error_code error;
		if (!std::filesystem::is_regular_file(a_file, error))
		{
			return icon;
		}
		CoInitializeEx(nullptr, COINIT_MULTITHREADED);
		Microsoft::WRL::ComPtr<ID3D11Resource> resource;
		const auto result = DirectX::CreateWICTextureFromFileEx(UI::Graphics::GameDevice(), UI::Graphics::GameContext(), a_file.c_str(), 0, D3D11_USAGE_DEFAULT,
																D3D11_BIND_SHADER_RESOURCE, 0, 0, DirectX::WIC_LOADER_IGNORE_SRGB, &resource, &icon.texture);
		Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
		if (FAILED(result) || FAILED(resource.As(&texture)))
		{
			logger::warn("ImGui Icons: Could not load {} (error {:08X})", SKSE::stl::utf16_to_utf8(a_file.filename().native()).value_or(std::string{}), static_cast<std::uint32_t>(result));
			return {};
		}
		D3D11_TEXTURE2D_DESC desc{};
		texture->GetDesc(&desc);
		icon.widthPerHeight = static_cast<float>(desc.Width) / static_cast<float>(desc.Height);
		return icon;
	}

	bool KeyIcons::IsInstalled(const std::string &a_path)
	{
		static std::string checkedPath;
		static bool installed = false;
		if (a_path != checkedPath)
		{
			std::error_code error;
			checkedPath = a_path;
			installed = std::filesystem::is_directory(IconFolder(a_path), error);
		}
		return installed;
	}

	void KeyIcons::Update(const Config::Settings &a_settings, std::uint32_t a_settingsChanges, bool a_gamepad)
	{
		const auto *gamepad = a_gamepad ? RE::BSInputDeviceManager::GetSingleton()->GetGamepad() : nullptr;
		if (a_settingsChanges == _seenSettingsChanges && gamepad == _gamepad)
		{
			return;
		}
		_seenSettingsChanges = a_settingsChanges;

		const auto &s = a_settings;
		std::filesystem::path folder;
		if (s.useImGuiIcons)
		{
			folder = IconFolder(s.imGuiIconsPath);
		}
		if (folder != _folder || gamepad != _gamepad)
		{
			_folder = folder;
			_gamepad = gamepad;
			_icons.clear();
		}
		if (folder.empty())
		{
			return;
		}

		bool searched = false;
		const auto keys = a_gamepad ? std::array{s.gamepadActivationKey, s.gamepadLeftHandKey, s.gamepadRightHandKey, s.gamepadSwapHandsKey, s.gamepadPreviousPageKey, s.gamepadNextPageKey}
									: std::array{s.activationKey, s.leftHandKey, s.rightHandKey, s.swapHandsKey, s.previousPageKey, s.nextPageKey};
		for (const auto key : keys)
		{
			if (key != Input::kKeyBindNone && !_icons.contains(key))
			{
				_icons.emplace(key, LoadIcon(folder / FileName(key)));
				searched = true;
			}
		}
		if (searched)
		{
			const auto loaded = std::ranges::count_if(_icons, [](const auto &a_icon)
													 { return a_icon.second.texture != nullptr; });
			logger::info("ImGui Icons: {} key icon(s) loaded from {}", loaded, s.imGuiIconsPath);
		}
	}

	const KeyIcon *KeyIcons::Find(std::uint32_t a_key) const
	{
		const auto icon = _icons.find(a_key);
		return icon == _icons.end() || !icon->second.texture ? nullptr : &icon->second;
	}
}
