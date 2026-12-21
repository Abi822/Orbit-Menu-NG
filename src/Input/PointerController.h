#pragma once

#include "Config/Settings.h"
#include "Core/OrbitState.h"
#include <imgui.h>

namespace Orbit::Input
{
	class PointerController
	{
	public:
		void Open();
		void Center();
		void MoveMouse(ImVec2 a_move, const Config::Settings &a_settings, Core::OrbitState &a_state);
		void MoveThumbstick(ImVec2 a_thumbstick, Core::OrbitState &a_state);

	private:
		ImVec2 _pointer{};
		bool _reachedSlot = false;
		ImVec2 _thumbstick{};
		bool _thumbstickCentered = false;
	};
}
