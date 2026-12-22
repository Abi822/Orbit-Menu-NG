#pragma once

#include "Config/Settings.h"
#include "Core/OrbitState.h"
#include "Input/KeyBinds.h"
#include "Input/PointerController.h"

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
		int hoveredSlot = Core::kSlotNone;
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
		OrbitSnapshot Snapshot() const;
		bool ProcessEvent(RE::InputEvent *a_event);
		void ForceClose();
		bool ProcessCaptureEvent(RE::InputEvent *a_event);
		void BeginKeyCapture(KeyBinding a_binding);
		std::optional<KeyBinding> CapturingBinding() const;
		std::optional<CapturedKey> TakeCapturedKey();
		void CancelKeyCapture();

	private:
		using Clock = std::chrono::steady_clock;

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
		};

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

		InputManager() = default;
		Result HandleEvent(RE::InputEvent &a_event);
		const Config::Settings &CurrentSettingsLocked();
		static bool RunSlotAction(const SlotAction &a_action);
		void BlockPress(const RE::InputEvent &a_event);
		void HandleButton(RE::ButtonEvent &a_button, const Config::Settings &a_settings, Result &a_result);
		bool HandleActivationCombo(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		bool HandleActivationKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		bool HandleAddAndRemoveKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		bool HandleItemSlotStackingKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		bool HandleHandKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		bool HandleBlockedPress(const Press &a_press, Result &a_result);
		void HandleMenuKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result);
		void HandleAssignKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result) const;
		void BlockPressLocked(const Press &a_press, Result &a_result);
		void HandleMouseMove(const RE::MouseMoveEvent &a_move, const Config::Settings &a_settings, Result &a_result);
		void HandleThumbstick(RE::ThumbstickEvent &a_thumbstick, const Config::Settings &a_settings);
		bool OpenLocked(const Press &a_press, const Config::Settings &a_settings, bool a_gamepad, Result &a_result);
		std::optional<int> CloseLocked(bool a_chooseHovered);
		std::optional<SlotAction> ReleaseLocked(const Config::Settings &a_settings);
		mutable std::mutex _lock;
		bool _enabled = false;
		Config::Settings _settings;
		std::optional<std::uint32_t> _seenSettingsChanges;
		Core::OrbitState _state;
		PointerController _pointerController;
		std::atomic<bool> _orbitMenuOpen{false};
		std::atomic<bool> _assignMode{false};
		bool _openedWithGamepad = false;
		std::uint32_t _closeCount = 0;
		bool _choseSlotOnClose = false;
		std::array<bool, InputMap::kMaxMacros> _pressBlocked{};
		bool _activationHeld = false;
		std::uint8_t _clicks = 0;
		Capture _capture;
		std::optional<CapturedPress> _capturedPress;
	};
}
