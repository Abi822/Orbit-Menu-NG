#pragma once

namespace Orbit::Input
{
	namespace InputMap = SKSE::InputMap;
	inline constexpr std::uint32_t kKeyBindNone = 0;
	inline constexpr std::uint32_t kMouseLeft = InputMap::kMacro_MouseButtonOffset;
	inline constexpr std::uint32_t kMouseScrollUp = InputMap::kMacro_MouseWheelOffset;
	inline constexpr std::uint32_t kMouseScrollDown = kMouseScrollUp + 1;
	inline constexpr int kBindingActivation = -1;
	inline constexpr int kBindingLeftHand = -2;
	inline constexpr int kBindingRightHand = -3;
	inline constexpr int kBindingSwapHands = -4;
	inline constexpr int kBindingNextPage = -5;
	inline constexpr int kBindingPreviousPage = -6;
	inline constexpr int kBindingActivationModifier = -7;
	inline constexpr int kBindingAdd = -8;
	inline constexpr int kBindingRemove = -9;
	inline constexpr int kBindingAddPage = -10;
	inline constexpr int kBindingNextItem = -11;
	inline constexpr int kBindingPreviousItem = -12;

	constexpr bool IsKeyboardBind(std::uint32_t a_keybind)
	{
		return a_keybind > kKeyBindNone && a_keybind < kMouseLeft;
	}

	constexpr bool IsMouseBind(std::uint32_t a_keybind)
	{
		return a_keybind >= kMouseLeft && a_keybind <= kMouseScrollDown;
	}

	constexpr bool IsGamepadBind(std::uint32_t a_keybind)
	{
		return a_keybind >= InputMap::kMacro_GamepadOffset && a_keybind < InputMap::kMaxMacros;
	}

	std::optional<std::uint32_t> ToKeyBind(const RE::ButtonEvent &a_event);
	std::string KeyName(std::uint32_t a_keybind);
	std::string ButtonName(std::uint32_t a_keybind);

	struct KeyBinding
	{
		int id = kBindingActivation;
		bool gamepad = false;

		bool operator==(const KeyBinding &) const = default;
	};

	struct CapturedKey
	{
		int binding;
		std::uint32_t code;
	};
}
