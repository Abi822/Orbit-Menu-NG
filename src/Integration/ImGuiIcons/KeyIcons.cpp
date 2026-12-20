#include "Integration/ImGuiIcons/KeyIcons.h"
#include "Input/KeyBinds.h"
#include "UI/Graphics/GpuTexture.h"
#include <directxtk/WICTextureLoader.h>

namespace Orbit::Integration::ImGuiIcons
{
	constexpr std::string_view kXboxButton = "360_";
	constexpr std::string_view kPlayStationButton = "PS3_";
	constexpr std::string_view kGameMouseScroll = "MouseWheel";
	constexpr std::string_view kIconMouseScroll = "Wheel";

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
		const auto *controls = RE::ControlMap::GetSingleton();
		const bool playStation = controls && controls->GetGamePadType() == RE::PC_GAMEPAD_TYPE::kOrbis;
		auto name = Input::ButtonName(a_key);
		if (playStation && name.starts_with(kXboxButton))
		{
			name.replace(0, kXboxButton.size(), kPlayStationButton);
		}
		else if (name.starts_with(kGameMouseScroll))
		{
			name.replace(0, kGameMouseScroll.size(), kIconMouseScroll);
		}
		return SKSE::stl::utf8_to_utf16(name).value_or(std::wstring{}) + L".png";
	}

	static KeyIcon LoadIcon(const std::filesystem::path &a_file)
	{
		std::error_code error;
		if (!std::filesystem::is_regular_file(a_file, error))
		{
			return {};
		}

		CoInitializeEx(nullptr, COINIT_MULTITHREADED);
		KeyIcon icon;
		Microsoft::WRL::ComPtr<ID3D11Resource> resource;
		Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
		const auto result = DirectX::CreateWICTextureFromFileEx(UI::Graphics::GameDevice(), UI::Graphics::GameContext(), a_file.c_str(), 0, D3D11_USAGE_DEFAULT,
																D3D11_BIND_SHADER_RESOURCE, 0, 0, DirectX::WIC_LOADER_IGNORE_SRGB, &resource, &icon.texture);
		if (FAILED(result) || FAILED(resource.As(&texture)))
		{
			const auto name = SKSE::stl::utf16_to_utf8(a_file.filename().native()).value_or(std::string{});
			logger::warn("ImGui Icons: Could not load {} (error {:08X})", name, static_cast<std::uint32_t>(result));
			return {};
		}

		D3D11_TEXTURE2D_DESC desc{};
		texture->GetDesc(&desc);
		icon.aspectRatio = static_cast<float>(desc.Width) / static_cast<float>(desc.Height);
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
		auto *devices = RE::BSInputDeviceManager::GetSingleton();
		const auto *gamepad = a_gamepad && devices ? devices->GetGamepad() : nullptr;
		if (a_settingsChanges == _seenSettingsChanges && gamepad == _gamepad)
		{
			return;
		}
		_seenSettingsChanges = a_settingsChanges;

		const auto folder = a_settings.useImGuiIcons ? IconFolder(a_settings.imGuiIconsPath) : std::filesystem::path{};
		if (folder != _folder || gamepad != _gamepad)
		{
			_folder = folder;
			_gamepad = gamepad;
			_icons.clear();
		}
		if (!_folder.empty())
		{
			LoadIcons(a_settings, a_gamepad);
		}
	}

	const KeyIcon *KeyIcons::Find(std::uint32_t a_key) const
	{
		const auto icon = _icons.find(a_key);
		if (icon == _icons.end() || !icon->second.texture)
		{
			return nullptr;
		}
		return &icon->second;
	}

	void KeyIcons::LoadIcons(const Config::Settings &a_settings, bool a_gamepad)
	{
		const std::array keyboardKeys{a_settings.activationKey, a_settings.leftHandKey, a_settings.rightHandKey, a_settings.swapHandsKey,
									  a_settings.addKey, a_settings.removeKey, a_settings.addPageKey, a_settings.previousPageKey, a_settings.nextPageKey,
									  a_settings.nextItemKey, a_settings.previousItemKey};
		const std::array gamepadKeys{a_settings.gamepadActivationKey, a_settings.gamepadLeftHandKey, a_settings.gamepadRightHandKey, a_settings.gamepadSwapHandsKey,
									 a_settings.gamepadAddKey, a_settings.gamepadRemoveKey, a_settings.gamepadAddPageKey, a_settings.gamepadPreviousPageKey, a_settings.gamepadNextPageKey,
									 a_settings.gamepadNextItemKey, a_settings.gamepadPreviousItemKey};
		const auto iconsBefore = _icons.size();
		for (const auto key : a_gamepad ? gamepadKeys : keyboardKeys)
		{
			if (key != Input::kKeyBindNone && !_icons.contains(key))
			{
				_icons.emplace(key, LoadIcon(_folder / FileName(key)));
			}
		}
		if (_icons.size() == iconsBefore)
		{
			return;
		}

		int loadedCount = 0;
		for (const auto &[key, icon] : _icons)
		{
			if (icon.texture)
			{
				++loadedCount;
			}
		}
		logger::info("ImGui Icons: {} key icon(s) loaded from {}", loadedCount, a_settings.imGuiIconsPath);
	}
}
