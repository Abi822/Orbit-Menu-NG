#pragma once

#include "Config/Settings.h"

struct ImFont;
struct ImFontAtlas;

namespace Orbit::UI::Graphics
{
	ImFont *LoadFont(ImFontAtlas &a_atlas, const Config::Settings &a_settings);
}
