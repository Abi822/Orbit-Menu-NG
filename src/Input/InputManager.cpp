#include "Input/InputManager.h"
#include "Game/GameState.h"
#include "Integration/MenuFramework/MenuFrameworkBridge.h"
#include "Items/Assignment.h"
#include "Items/EquipController.h"
#include "Items/PagesAddAndRemove.h"
#include "Items/QuickSlotCycle.h"

namespace Orbit::Input
{
	constexpr auto kIgnoreCapturedPressTime = 250ms;
	constexpr std::uint8_t kClickLeft = 1 << 0;
	constexpr std::uint8_t kClickRight = 1 << 1;
	constexpr float kPointerRange = 130.0f;

	static std::optional<int> SlotOfKey(const Config::Settings &a_settings, std::uint32_t a_keybind)
	{
		const auto key = std::ranges::find(a_settings.slotKeys, a_keybind);
		if (a_settings.enableMoreSlots || key == a_settings.slotKeys.end())
		{
			return std::nullopt;
		}
		return static_cast<int>(key - a_settings.slotKeys.begin());
	}

	static int PageStep(const Config::Settings &a_settings, std::uint32_t a_keybind)
	{
		if (!a_settings.enablePages)
		{
			return 0;
		}
		if (a_keybind == a_settings.nextPageKey || a_keybind == a_settings.gamepadNextPageKey)
		{
			return 1;
		}
		if (a_keybind == a_settings.previousPageKey || a_keybind == a_settings.gamepadPreviousPageKey)
		{
			return -1;
		}
		return 0;
	}

	static bool UsesCombo(const Config::Settings &a_settings)
	{
		return a_settings.gamepadActivationKey != kKeyBindNone && a_settings.gamepadActivationModifierKey != kKeyBindNone;
	}

	static Core::PointerLimits MouseLimits(float a_deadzone, float a_sensitivity)
	{
		Core::PointerLimits limits;
		limits.deadzone = a_deadzone;
		if (a_sensitivity > 0.0f)
		{
			limits.maxDistance = a_deadzone + kPointerRange / a_sensitivity;
		}
		return limits;
	}

	InputManager &InputManager::Get()
	{
		static InputManager instance;
		return instance;
	}

	void InputManager::Enable()
	{
		std::scoped_lock lock{_lock};
		_enabled = true;
	}

	OrbitSnapshot InputManager::GetSnapshot() const
	{
		std::scoped_lock lock{_lock};
		return {.open = _state.IsOpen(),
				.hoveredSlot = _state.HoveredSlot(),
				.openCount = _state.OpenCount(),
				.closeCount = _closeCount,
				.choseSlotOnClose = _choseSlotOnClose,
				.gamepad = _openedWithGamepad,
				.assign = _assignMode};
	}

	bool InputManager::ProcessEvent(RE::InputEvent *a_event)
	{
		if (!a_event)
		{
			return false;
		}

		Result result = HandleEvent(*a_event);
		if (result.slotAction && RunSlotAction(*result.slotAction))
		{
			BlockPress(*a_event);
			result.block = true;
		}
		if (result.swapHands)
		{
			Items::EquipController::Get().SwapHands();
		}
		if (result.pageStep != 0)
		{
			Items::PagesAddAndRemove::Get().TurnPage(result.pageStep);
			std::scoped_lock lock{_lock};
			_state.ChangeSlots(Items::PagesAddAndRemove::Get().SlotCount(CurrentSettingsLocked()));
		}
		return result.block;
	}

	InputManager::Result InputManager::HandleEvent(RE::InputEvent &a_event)
	{
		Result result;
		if (a_event.GetEventType() == RE::INPUT_EVENT_TYPE::kMouseMove && !_orbitMenuOpen)
		{
			return result;
		}
		std::scoped_lock lock{_lock};
		if (!_enabled)
		{
			return result;
		}
		const auto &settings = CurrentSettingsLocked();

		if (_state.IsOpen() && IsBlockedLocked(_assignMode))
		{
			CloseLocked(false);
		}

		switch (a_event.GetEventType())
		{
		case RE::INPUT_EVENT_TYPE::kButton:
			if (auto *button = a_event.AsButtonEvent())
			{
				HandleButton(*button, settings, result);
			}
			break;
		case RE::INPUT_EVENT_TYPE::kMouseMove:
			if (const auto *move = a_event.AsMouseMoveEvent())
			{
				result.block = HandleMouseMove(*move, settings.mouseSensitivity, settings.SelectionDeadzone());
			}
			break;
		case RE::INPUT_EVENT_TYPE::kThumbstick:
			if (auto *stick = a_event.AsThumbstickEvent())
			{
				HandleThumbstick(*stick, settings.useRightStick, Config::Settings::kControllerDeadzone);
			}
			break;
		default:
			break;
		}
		return result;
	}

	void InputManager::BlockPress(const RE::InputEvent &a_event)
	{
		const auto *button = a_event.AsButtonEvent();
		if (!button || !button->IsDown())
		{
			return;
		}
		if (const auto code = ToKeyBind(*button))
		{
			std::scoped_lock lock{_lock};
			_pressBlocked[*code] = true;
		}
	}

	const Config::Settings &InputManager::CurrentSettingsLocked()
	{
		auto &store = Config::SettingsStore::Get();
		if (const auto changes = store.ChangeCount(); changes != _seenSettingsChanges)
		{
			_seenSettingsChanges = changes;
			_settings = store.Snapshot();
		}
		return _settings;
	}

	bool InputManager::RunSlotAction(const SlotAction &a_action) const
	{
		if (a_action.assign)
		{
			return Items::Assignment::AssignHighlighted(a_action.slot);
		}
		Items::EquipController::Get().EquipSlot(a_action.slot, a_action.hand);
		return true;
	}

	void InputManager::HandleButton(RE::ButtonEvent &a_button, const Config::Settings &a_settings, Result &a_result)
	{
		const auto code = ToKeyBind(a_button);
		if (!code)
		{
			return;
		}

		const Press press{*code, a_button.IsDown(), a_button.IsUp()};
		if (press.down)
		{
			if (_capturedPress && _capturedPress->code == press.code && Clock::now() - _capturedPress->at < kIgnoreCapturedPressTime)
			{
				_capturedPress.reset();
				BlockPressLocked(press, a_result);
				return;
			}
			_pressBlocked[press.code] = false;
		}
		if (press.code == a_settings.gamepadActivationKey)
		{
			_activationHeld = a_button.IsPressed();
		}

		if (HandleActivationCombo(press, a_settings, a_result) || HandleActivationKey(press, a_settings, a_result) ||
			HandleAddAndRemoveKey(press, a_settings, a_result) || HandleQuickSlotCycleKey(press, a_settings, a_result) ||
			HandleHandKey(press, a_settings, a_result) || HandleBlockedPress(press, a_result))
		{
			return;
		}
		if (_state.IsOpen())
		{
			HandleMenuKey(press, a_settings, a_result);
		}
		else
		{
			HandleAssignKey(press, a_settings, a_result);
		}
	}

	bool InputManager::HandleActivationCombo(const Press &a_press, const Config::Settings &a_settings, Result &a_result)
	{
		if (!UsesCombo(a_settings) || a_press.code != a_settings.gamepadActivationModifierKey || !a_press.down || _state.IsOpen() || !_activationHeld)
		{
			return false;
		}
		return TryOpenLocked(a_press, true, a_result);
	}

	bool InputManager::HandleActivationKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result)
	{
		if (a_press.code != a_settings.activationKey && a_press.code != a_settings.gamepadActivationKey)
		{
			return false;
		}
		if (a_press.down && !_state.IsOpen())
		{
			const bool gamepad = IsGamepadBind(a_press.code);
			return !(gamepad && UsesCombo(a_settings)) && TryOpenLocked(a_press, gamepad, a_result);
		}
		if (a_press.down)
		{
			if (a_settings.toggleOrbitMenu)
			{
				a_result.slotAction = ReleaseLocked(a_settings);
			}
			BlockPressLocked(a_press, a_result);
			return true;
		}
		if (a_press.up)
		{
			a_result.block = std::exchange(_pressBlocked[a_press.code], false);
			if (_state.IsOpen() && !a_settings.toggleOrbitMenu)
			{
				a_result.slotAction = ReleaseLocked(a_settings);
			}
			return true;
		}
		a_result.block = _pressBlocked[a_press.code] || _state.IsOpen();
		return true;
	}

	bool InputManager::HandleAddAndRemoveKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result)
	{
		if (!a_press.down || !_assignMode || !_state.IsOpen() || !a_settings.enableSlotAndPageRemoval)
		{
			return false;
		}
		if ((a_press.code == a_settings.addKey || a_press.code == a_settings.gamepadAddKey) && _state.HoveredSlot() < 0)
		{
			Items::PagesAddAndRemove::Get().AddSlot(a_settings);
		}
		else if (a_press.code == a_settings.removeKey || a_press.code == a_settings.gamepadRemoveKey)
		{
			Items::PagesAddAndRemove::Get().Remove(_state.HoveredSlot(), a_settings);
		}
		else if (a_press.code == a_settings.addPageKey || a_press.code == a_settings.gamepadAddPageKey)
		{
			Items::PagesAddAndRemove::Get().AddPage(a_settings);
		}
		else
		{
			return false;
		}
		_state.ChangeSlots(Items::PagesAddAndRemove::Get().SlotCount(a_settings));
		BlockPressLocked(a_press, a_result);
		return true;
	}

	bool InputManager::HandleQuickSlotCycleKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result)
	{
		const int slot = _state.HoveredSlot();
		if (!a_press.down || !_state.IsOpen() || !a_settings.enableQuickSlotCycle || slot < 0)
		{
			return false;
		}
		const bool next = a_press.code == a_settings.nextItemKey || a_press.code == a_settings.gamepadNextItemKey;
		const bool previous = a_press.code == a_settings.previousItemKey || a_press.code == a_settings.gamepadPreviousItemKey;
		if (next && _assignMode)
		{
			Items::QuickSlotCycle::Get().AddItem(slot);
		}
		else if (previous && _assignMode)
		{
			Items::QuickSlotCycle::Get().RemoveItem(slot);
		}
		else if (next)
		{
			Items::QuickSlotCycle::Get().NextItem(slot);
		}
		else if (previous)
		{
			Items::QuickSlotCycle::Get().PreviousItem(slot);
		}
		else
		{
			return false;
		}
		BlockPressLocked(a_press, a_result);
		return true;
	}

	bool InputManager::HandleHandKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result)
	{
		const bool left = a_press.code == a_settings.leftHandKey || a_press.code == a_settings.gamepadLeftHandKey;
		const bool right = a_press.code == a_settings.rightHandKey || a_press.code == a_settings.gamepadRightHandKey;
		if (!_state.IsOpen() || (!left && !right))
		{
			return false;
		}
		const std::uint8_t button = left ? kClickLeft : kClickRight;
		if (a_press.down)
		{
			_clicks |= button;
			BlockPressLocked(a_press, a_result);
			return true;
		}
		if (!a_press.up || (_clicks & button) == 0)
		{
			return false;
		}
		const Hand hand = _clicks == (kClickLeft | kClickRight) ? Hand::kBoth : (button == kClickLeft ? Hand::kRight : Hand::kLeft);
		_clicks = 0;
		_pressBlocked[a_press.code] = false;
		a_result.block = true;
		if (const auto slot = _state.Choose())
		{
			a_result.slotAction = SlotAction{*slot, hand, _assignMode};
		}
		return true;
	}

	bool InputManager::HandleBlockedPress(const Press &a_press, Result &a_result)
	{
		auto &pressBlocked = _pressBlocked[a_press.code];
		if (!pressBlocked || a_press.down)
		{
			return false;
		}
		if (a_press.up)
		{
			pressBlocked = false;
		}
		a_result.block = true;
		return true;
	}

	void InputManager::HandleMenuKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result)
	{
		if (!a_press.down)
		{
			return;
		}
		if (const auto slot = SlotOfKey(a_settings, a_press.code))
		{
			_state.Select(*slot);
			BlockPressLocked(a_press, a_result);
			return;
		}
		if (const int step = PageStep(a_settings, a_press.code); step != 0)
		{
			a_result.pageStep = step;
			BlockPressLocked(a_press, a_result);
			return;
		}
		// Stop every other button in inventory so that nothing gets equipped or unequipped by accident.
		if (_assignMode)
		{
			BlockPressLocked(a_press, a_result);
			return;
		}
		if (a_press.code == a_settings.swapHandsKey || a_press.code == a_settings.gamepadSwapHandsKey)
		{
			a_result.swapHands = true;
			BlockPressLocked(a_press, a_result);
		}
	}

	void InputManager::HandleAssignKey(const Press &a_press, const Config::Settings &a_settings, Result &a_result) const
	{
		if (!a_press.down || _capture.active)
		{
			return;
		}
		if (const auto slot = SlotOfKey(a_settings, a_press.code); slot && *slot < Items::PagesAddAndRemove::Get().SlotCount(a_settings))
		{
			a_result.slotAction = SlotAction{*slot, Hand::kDefault, true};
		}
	}

	void InputManager::BlockPressLocked(const Press &a_press, Result &a_result)
	{
		_pressBlocked[a_press.code] = true;
		a_result.block = true;
	}

	bool InputManager::HandleMouseMove(const RE::MouseMoveEvent &a_move, float a_sensitivity, float a_deadzone)
	{
		if (!_state.IsOpen())
		{
			return false;
		}

		const ImVec2 delta{static_cast<float>(a_move.mouseInputX), static_cast<float>(a_move.mouseInputY)};
		_state.AddPointerDelta(delta, MouseLimits(a_deadzone, a_sensitivity));
		return true;
	}

	void InputManager::HandleThumbstick(RE::ThumbstickEvent &a_stick, bool a_rightStick, float a_deadzone)
	{
		const bool selects = a_rightStick ? a_stick.IsRight() : a_stick.IsLeft();
		if (!selects)
		{
			return;
		}
		_stick = {a_stick.xValue, -a_stick.yValue};
		if (!_state.IsOpen())
		{
			return;
		}
		_stickCentered = _stickCentered || std::hypot(_stick.x, _stick.y) <= a_deadzone;
		if (_stickCentered)
		{
			_state.SetPointer(_stick, {.deadzone = a_deadzone});
		}
		a_stick.xValue = 0.0f;
		a_stick.yValue = 0.0f;
	}

	bool InputManager::IsBlockedLocked(bool a_assign) const
	{
		return !(a_assign ? Game::IsInItemMenu() : Game::IsInGameplay()) || Integration::MenuFramework::IsBlockingWindowOpen();
	}

	bool InputManager::TryOpenLocked(const Press &a_press, bool a_gamepad, Result &a_result)
	{
		const bool assign = Game::IsInItemMenu();
		if (IsBlockedLocked(assign))
		{
			return false;
		}
		OpenLocked(a_gamepad, assign);
		BlockPressLocked(a_press, a_result);
		return true;
	}

	void InputManager::OpenLocked(bool a_gamepad, bool a_assign)
	{
		_state.Open(Items::PagesAddAndRemove::Get().SlotCount(CurrentSettingsLocked()));
		_stickCentered = std::hypot(_stick.x, _stick.y) <= Config::Settings::kControllerDeadzone;
		_clicks = 0;
		_openedWithGamepad = a_gamepad;
		_assignMode = a_assign;
		_orbitMenuOpen = true;
	}

	std::optional<int> InputManager::CloseLocked(bool a_chooseHovered)
	{
		if (!_state.IsOpen())
		{
			return std::nullopt;
		}
		_clicks = 0;
		const auto slot = _state.Close(a_chooseHovered);
		++_closeCount;
		_choseSlotOnClose = slot.has_value();
		_orbitMenuOpen = false;
		return slot;
	}

	std::optional<InputManager::SlotAction> InputManager::ReleaseLocked(const Config::Settings &a_settings)
	{
		if (const auto slot = CloseLocked(!_assignMode && a_settings.releaseToEquip))
		{
			return SlotAction{*slot, Hand::kDefault, false};
		}
		return std::nullopt;
	}

	void InputManager::ForceClose()
	{
		std::scoped_lock lock{_lock};
		_activationHeld = false;
		CloseLocked(false);
	}

	bool InputManager::ProcessCaptureEvent(RE::InputEvent *a_event)
	{
		if (!a_event)
		{
			return false;
		}
		std::scoped_lock lock{_lock};
		return _capture.active && HandleCapture(*a_event);
	}

	bool InputManager::HandleCapture(RE::InputEvent &a_event)
	{
		auto *button = a_event.AsButtonEvent();
		if (!button || !button->IsDown())
		{
			return false;
		}

		const auto code = ToKeyBind(*button);
		if (!code)
		{
			return false;
		}

		if (IsGamepadBind(*code) != _capture.binding.gamepad)
		{
			return false;
		}

		_capturedPress = CapturedPress{*code, Clock::now()};
		_pressBlocked[*code] = true;
		_capture.active = false;
		_capture.result = CapturedKey{_capture.binding.id, *code};
		logger::info("Input Manager: Key captured: {} ({})", *code, KeyName(*code));
		return true;
	}

	void InputManager::BeginKeyCapture(KeyBinding a_binding)
	{
		std::scoped_lock lock{_lock};
		_capture = {};
		_capture.active = true;
		_capture.binding = a_binding;
	}

	void InputManager::CancelKeyCapture()
	{
		std::scoped_lock lock{_lock};
		if (_capture.active)
		{
			_capture = {};
		}
	}

	std::optional<KeyBinding> InputManager::CapturingBinding() const
	{
		std::scoped_lock lock{_lock};
		return _capture.active ? std::optional{_capture.binding} : std::nullopt;
	}

	std::optional<CapturedKey> InputManager::TakeCapturedKey()
	{
		std::scoped_lock lock{_lock};
		return std::exchange(_capture.result, std::nullopt);
	}
}
