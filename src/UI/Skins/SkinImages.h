#pragma once

#include "Config/Settings.h"
#include "UI/Graphics/GpuTexture.h"
#include "UI/Skins/Skin.h"

namespace Orbit::UI::Skins
{
	class SkinImages
	{
	public:
		void Update(const Skin &a_skin, float a_pixelScale, const Config::Settings &a_settings);
		std::optional<Graphics::CachedImage> Find(Part a_part) const;

	private:
		struct SkinImage
		{
			Graphics::GpuTexture texture;
			int height = 0;
		};

		std::array<SkinImage, kPartCount> _images{};
		std::uint32_t _seenSkinChanges = 0;
	};
}
