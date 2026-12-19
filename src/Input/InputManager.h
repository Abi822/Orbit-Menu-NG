#pragma once

#include "Config/Settings.h"
#include "Core/OrbitState.h"
#include "Input/KeyBinds.h"

namespace Orbit::Input
{
	enum class Hand
	{
		kDefault,
		kLeft,
		kRight,
		kBoth
	};

	struct OrbitSnapshot
	{
		bool open = false;
		int hoveredSlot = -1;
		std::uint32_t openCount = 0;
		std::uint32_t closeCount = 0;
		bool choseSlotOnClose = false;
		bool gamepad = false;
		bool assign = false;
	};

	class InputManager
	{
	public:
		static InputManager &Get();
		void Enable();
		bool IsOrbitMenuOpen() const { return _orbitMenuOpen; }
		bool IsAssignMode() const { return _assignMode; }
		OrbitSnapshot GetSnapshot() const;
		[[nodiscard]] bool ProcessEvent(RE::InputEvent *a_event);
		void ForceClose();
		[[nodiscard]] bool ProcessCaptureEvent(RE::InputEvent *a_event);
		void BeginKeyCapture(KeyBinding a_binding);
		void CancelKeyCapture();
		std::optional<KeyBinding> CapturingBinding() const;
		[[nodiscard]] std::optional<CapturedKey> TakeCapturedKey();

	private:
		using Clock = std::chrono::steady_clock;

		struct Capture
		{
			bool active = false;
			KeyBinding binding;
			std::optional<CapturedKey> result;
		};

		struct CapturedPress
		{
			std::uint32_t code;
			Clock::time_point at;
		};

		struct Press
		{
			std::uint32_t code;
			bool down;
			bool up;
		};

		struct SlotAction
		{
			int slot;
			Hand hand;
			bool assign;
		};

		struct Result
		{
			bool block = false;
			std::optional<SlotAction> slotAction;
			bool swapHands = false;
			int pageStep = 0;
		};

		InputManager() = default;
		Result HandleEvent(RE::InputEvent &a_event);
		void BlockPress(const RE::InputEvent &a_event);
		const Config::Settings &CurrentSettingsLocked();
		bool RunSlotAction(const SlotAction &a_action) const;
		void HandleButton(RE::ButtonEvent &a_button, const Config::Settings &a_settings, Result &a_result);
		bool HandleActivationCombo(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		bool HandleActivationKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		bool HandleAddAndRemoveKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		bool HandleQuickSlotCycleKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		bool HandleHandKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		bool HandleBlockedPress(const Press &a_press, Result &a_result);
		void HandleMenuKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		void HandleAssignKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result) const;
		void BlockPressLocked(const Press &a_press, Result &a_result);
		bool HandleMouseMove(const RE::MouseMoveEvent &a_move, float a_sensitivity, float a_deadzone);
		void HandleThumbstick(RE::ThumbstickEvent &a_stick, bool a_rightStick, float a_deadzone);
		bool IsBlockedLocked(bool a_assign) const;
		bool TryOpenLocked(const Press &a_press, bool a_gamepad, Result &a_result);
		void OpenLocked(bool a_gamepad, bool a_assign);
		std::optional<int> CloseLocked(bool a_chooseHovered);
		std::optional<SlotAction> ReleaseLocked(const Config::Settings &a_settings);
		bool HandleCapture(RE::InputEvent &a_event);
		mutable std::mutex _lock;
		Config::Settings _settings;
		std::optional<std::uint32_t> _seenSettingsChanges;
		Core::OrbitState _state;
		Capture _capture;
		bool _enabled = false;
		std::array<bool, InputMap::kMaxMacros> _pressBlocked{};
		std::uint8_t _clicks = 0;
		ImVec2 _stick{};
		bool _stickCentered = false;
		std::optional<CapturedPress> _capturedPress;
		std::uint32_t _closeCount = 0;
		bool _choseSlotOnClose = false;
		bool _openedWithGamepad = false;
		bool _activationHeld = false;
		std::atomic<bool> _orbitMenuOpen{false};
		std::atomic<bool> _assignMode{false};
	};
}
