#pragma once

#include "Core/SlotView.h"
#include "UI/OrbitMenu/Icons/SwfFileCache.h"

namespace Orbit::UI::OrbitMenu
{
	class SwfIcon
	{
	public:
		SwfIcon(const Core::ItemIcon &a_icon, SwfFileCache &a_files);
		void Render(int a_x, int a_y, int a_size, int a_targetWidth, int a_targetHeight) const;

	private:
		RE::GPtr<RE::GFxMovieView> _movie;
	};
}
