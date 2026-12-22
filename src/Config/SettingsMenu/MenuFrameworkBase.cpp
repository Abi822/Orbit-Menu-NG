#include "Config/SettingsMenu/MenuFrameworkBase.h"
#include <SKSEMenuFramework.h>
#include "Input/InputManager.h"
#include "Translation/Translation.h"
#include <map>

namespace Orbit::Config::SettingsMenu
{
	constexpr std::array kSlotTextPositions{"Top left", "Top middle", "Top right", "Bottom left", "Bottom middle", "Bottom right", "Next to name"};

	MenuFrameworkBase::MenuFrameworkBase(Settings &a_settings) : _settings(a_settings), _capturing(Input::InputManager::Get().CapturingBinding())
	{
	}

	// Returns where a binding key is stored in settings
	std::uint32_t *MenuFrameworkBase::BoundKey(Settings &a_settings, Input::KeyBinding a_binding)
	{
		const bool gamepad = a_binding.gamepad;
		switch (a_binding.id)
		{
		case Input::kBindingActivation:
			return gamepad ? &a_settings.gamepadActivationKey : &a_settings.activationKey;
		case Input::kBindingLeftHand:
			return gamepad ? &a_settings.gamepadLeftHandKey : &a_settings.leftHandKey;
		case Input::kBindingRightHand:
			return gamepad ? &a_settings.gamepadRightHandKey : &a_settings.rightHandKey;
		case Input::kBindingSwapHands:
			return gamepad ? &a_settings.gamepadSwapHandsKey : &a_settings.swapHandsKey;
		case Input::kBindingNextPage:
			return gamepad ? &a_settings.gamepadNextPageKey : &a_settings.nextPageKey;
		case Input::kBindingPreviousPage:
			return gamepad ? &a_settings.gamepadPreviousPageKey : &a_settings.previousPageKey;
		case Input::kBindingAdd:
			return gamepad ? &a_settings.gamepadAddKey : &a_settings.addKey;
		case Input::kBindingRemove:
			return gamepad ? &a_settings.gamepadRemoveKey : &a_settings.removeKey;
		case Input::kBindingAddPage:
			return gamepad ? &a_settings.gamepadAddPageKey : &a_settings.addPageKey;
		case Input::kBindingNextItem:
			return gamepad ? &a_settings.gamepadNextItemKey : &a_settings.nextItemKey;
		case Input::kBindingPreviousItem:
			return gamepad ? &a_settings.gamepadPreviousItemKey : &a_settings.previousItemKey;
		case Input::kBindingActivationModifier:
			return gamepad ? &a_settings.gamepadActivationModifierKey : nullptr;
		default:
			return gamepad || !Core::IsValidSlot(a_binding.id) ? nullptr : &a_settings.slotKeys[static_cast<std::size_t>(a_binding.id)];
		}
	}

	const char *MenuFrameworkBase::Label(const char *a_label)
	{
		const std::string_view label{a_label};
		const auto english = label.substr(0, label.find("##"));
		const auto text = Translation::Translate(english);
		if (text == english)
		{
			return a_label;
		}
		static std::map<std::string, std::string, std::less<>> labels;
		auto found = labels.find(label);
		if (found == labels.end())
		{
			found = labels.emplace(label, std::string{text} + std::string{label.substr(english.size())}).first;
		}
		return found->second.c_str();
	}

	void MenuFrameworkBase::Tooltip(const char *a_text)
	{
		if (a_text && ImGuiMCP::IsItemHovered())
		{
			ImGuiMCP::SetTooltip("%s", Translation::Translate(a_text));
		}
	}

	void MenuFrameworkBase::Slider(const char *a_label, float &a_value, float a_min, float a_max, const char *a_format, const char *a_tooltip)
	{
		ImGuiMCP::SliderFloat(Label(a_label), &a_value, a_min, a_max, a_format, ImGuiMCP::ImGuiSliderFlags_AlwaysClamp);
		_save |= ImGuiMCP::IsItemDeactivatedAfterEdit();
		Tooltip(a_tooltip);
	}

	void MenuFrameworkBase::Slider(const char *a_label, std::int32_t &a_value, std::int32_t a_min, std::int32_t a_max, const char *a_tooltip)
	{
		ImGuiMCP::SliderInt(Label(a_label), &a_value, a_min, a_max, "%d", ImGuiMCP::ImGuiSliderFlags_AlwaysClamp);
		_save |= ImGuiMCP::IsItemDeactivatedAfterEdit();
		Tooltip(a_tooltip);
	}

	void MenuFrameworkBase::Number(const char *a_label, std::int32_t &a_value, std::int32_t a_min, std::int32_t a_max, std::int32_t a_step, const char *a_tooltip)
	{
		if (ImGuiMCP::InputInt(Label(a_label), &a_value, a_step, a_step * 4))
		{
			a_value = std::clamp(a_value, a_min, a_max);
		}
		_save |= ImGuiMCP::IsItemDeactivatedAfterEdit();
		Tooltip(a_tooltip);
	}

	void MenuFrameworkBase::Check(const char *a_label, bool &a_value, const char *a_tooltip)
	{
		_save |= ImGuiMCP::Checkbox(Label(a_label), &a_value);
		Tooltip(a_tooltip);
	}

	// SKSE Menu Framework needs ImGui's ColorEdit4 for the alpha channel, so the ARGB color is converted for it.
	void MenuFrameworkBase::Color(const char *a_label, std::uint32_t &a_argb)
	{
		constexpr std::array kShifts{16, 8, 0, 24};
		float rgba[4]{};
		for (std::size_t i = 0; i < kShifts.size(); ++i)
		{
			rgba[i] = static_cast<float>((a_argb >> kShifts[i]) & 0xFF) / 255.0f;
		}
		if (ImGuiMCP::ColorEdit4(Label(a_label), rgba, ImGuiMCP::ImGuiColorEditFlags_AlphaBar | ImGuiMCP::ImGuiColorEditFlags_AlphaPreviewHalf))
		{
			a_argb = 0;
			for (std::size_t i = 0; i < kShifts.size(); ++i)
			{
				a_argb |= static_cast<std::uint32_t>(std::lround(std::clamp(rgba[i], 0.0f, 1.0f) * 255.0f)) << kShifts[i];
			}
		}
		_save |= ImGuiMCP::IsItemDeactivatedAfterEdit();
	}

	void MenuFrameworkBase::Color(const char *a_label, bool &a_show, std::uint32_t &a_argb)
	{
		ImGuiMCP::PushID(a_label);
		Check("##show", a_show, "Turn off to disable");
		ImGuiMCP::PopID();
		ImGuiMCP::SameLine();
		Color(a_label, a_argb);
	}

	void MenuFrameworkBase::Choice(const char *a_label, std::int32_t &a_value, std::int32_t a_last)
	{
		std::array<const char *, kSlotTextPositions.size()> items{};
		std::ranges::transform(kSlotTextPositions, items.begin(), [](const char *a_item)
							   { return Translation::Translate(a_item); });
		_save |= ImGuiMCP::Combo(Label(a_label), &a_value, items.data(), a_last + 1);
	}

	void MenuFrameworkBase::KeyRow(const char *a_label, int a_binding)
	{
		ImGuiMCP::Text("%s", Translation::Translate(a_label));
		ImGuiMCP::SameLine();
		KeyButtons(a_binding);
	}

	void MenuFrameworkBase::KeyButtons(int a_binding)
	{
		bool first = true;
		for (const bool gamepad : {false, true})
		{
			if (auto *key = BoundKey(_settings, {a_binding, gamepad}))
			{
				if (!first)
				{
					ImGuiMCP::SameLine();
				}
				KeyButton({a_binding, gamepad}, *key);
				first = false;
			}
		}
	}

	void MenuFrameworkBase::KeyButton(Input::KeyBinding a_binding, std::uint32_t &a_key)
	{
		using namespace ImGuiMCP;
		if (_capturing == a_binding)
		{
			Text("%s", Translation::Translate(a_binding.gamepad ? "Press a Controller Button..." : "Press a Keyboard or Mouse Button..."));
			return;
		}

		const int gamepad = a_binding.gamepad ? 1 : 0;
		const auto name = Input::KeyName(a_key);
		const auto label = a_binding.gamepad ? Translation::Translate("Controller: {}", name) : name;
		if (Button(std::format("{}##orbit_bind_{}_{}", label, a_binding.id, gamepad).c_str()))
		{
			Input::InputManager::Get().BeginKeyCapture(a_binding);
		}
		if (a_binding.id == Input::kBindingActivationModifier)
		{
			Tooltip("Click to bind a new Controller Activation Button.");
		}
		else
		{
			Tooltip(a_binding.gamepad ? "Click to bind a new Controller Button." : "Click to bind a new Keyboard or mouse button.");
		}
		if (a_key != Input::kKeyBindNone)
		{
			SameLine();
			if (Button(std::format("{}##orbit_unbind_{}_{}", Translation::Translate("Unbind"), a_binding.id, gamepad).c_str()))
			{
				a_key = Input::kKeyBindNone;
				_save = true;
			}
		}
	}
}
