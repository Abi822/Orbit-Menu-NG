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
		struct Sizes
		{
			float pixelScale = 0.0f;
			float slotKey = 0.0f;
			float pointer = 0.0f;
			float slot = 0.0f;
			float highlightedSlotSize = 0.0f;
			float itemDescriptionBackground = 0.0f;
			float pageIndicator = 0.0f;
			float controlsHint = 0.0f;
			bool operator==(const Sizes &) const = default;
		};

		static float PartSize(Part a_part, const Sizes &a_sizes);
		Graphics::GpuTexture _texture;
		std::array<std::optional<Graphics::CachedImage>, kPartCount> _images{};
		std::uint32_t _seenSkinChanges = 0;
		Sizes _sizes;
	};
}
