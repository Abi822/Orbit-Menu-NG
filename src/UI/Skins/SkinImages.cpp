#include "UI/Skins/SkinImages.h"
#include "UI/OrbitMenu/Layout.h"
#include "UI/Skins/SvgImage.h"

namespace Orbit::UI::Skins
{
	constexpr int kGap = 2;

	void SkinImages::Update(const Skin &a_skin, float a_pixelScale, const Config::Settings &a_settings)
	{
		const Sizes sizes{.pixelScale = a_pixelScale,
						  .slotKey = 2.0f * static_cast<float>(a_settings.slotKeyTextSize),
						  .pointer = static_cast<float>(a_settings.pointerSize),
						  .slot = static_cast<float>(a_settings.slotSize),
						  .itemDescriptionBackground = static_cast<float>(a_settings.itemDescriptionBackgroundSize),
						  .pageIndicator = static_cast<float>(a_settings.pageIndicatorSize),
						  .controlsHint = static_cast<float>(a_settings.controlsHintTextSize) * OrbitMenu::Layout::kControlsHintHeight};

		if (a_skin.ChangeCount() == _seenSkinChanges && sizes == _sizes)
		{
			return;
		}

		_seenSkinChanges = a_skin.ChangeCount();
		_sizes = sizes;
		_images = {};
		std::array<std::vector<std::uint8_t>, kPartCount> pixels{};
		std::array<int, kPartCount> widths{};
		std::array<int, kPartCount> heights{};
		std::array<int, kPartCount> offsets{};
		int textureWidth = kGap;
		int textureHeight = 0;

		for (std::size_t i = 0; i < kPartCount; ++i)
		{
			const auto part = static_cast<Part>(i);
			const auto &file = a_skin.PartFile(part);
			if (file.empty())
			{
				continue;
			}
			const SvgImage image{file};
			const float partHeight = std::ceil(PartSize(part, sizes) * sizes.pixelScale);
			heights[i] = static_cast<int>(partHeight);
			widths[i] = heights[i];
			if (part == Part::kControlsHintBackground)
			{
				constexpr int parts = OrbitMenu::Layout::kControlsHintImageParts;
				widths[i] = std::max(1, static_cast<int>(partHeight * image.AspectRatio()) / parts) * parts;
			}
			pixels[i] = image.Rasterize(widths[i], heights[i]);
			if (pixels[i].empty())
			{
				continue;
			}
			offsets[i] = textureWidth;
			textureWidth += widths[i] + kGap;
			textureHeight = std::max(textureHeight, heights[i] + kGap * 2);
		}

		if (textureHeight == 0)
		{
			_texture.Reset();
			return;
		}
		if (!_texture.Create(textureWidth, textureHeight))
		{
			return;
		}
		_texture.Clear();
		for (std::size_t i = 0; i < kPartCount; ++i)
		{
			if (!pixels[i].empty())
			{
				_texture.Upload(offsets[i], kGap, widths[i], heights[i], pixels[i]);
				_images[i] = _texture.Image(offsets[i], kGap, widths[i], heights[i]);
			}
		}
	}

	std::optional<Graphics::CachedImage> SkinImages::Find(Part a_part) const
	{
		return _images[static_cast<std::size_t>(a_part)];
	}

	float SkinImages::PartSize(Part a_part, const Sizes &a_sizes)
	{
		const float largestSlot = OrbitMenu::Layout::LargestSlotRadius(a_sizes.slot * 0.5f) * 2.0f;
		switch (a_part)
		{
		case Part::kItemDescriptionBackground:
			return a_sizes.itemDescriptionBackground;
		case Part::kSlotGlow:
			return largestSlot * OrbitMenu::Layout::kSlotGlowRatio;
		case Part::kPointer:
			return a_sizes.pointer;
		case Part::kSlotKeyBackground:
			return a_sizes.slotKey;
		case Part::kPageIndicatorActive:
		case Part::kPageIndicatorInactive:
			return a_sizes.pageIndicator;
		case Part::kControlsHintBackground:
			return a_sizes.controlsHint;
		default:
			return largestSlot;
		}
	}
}
