#include "UI/Skins/SkinImages.h"
#include "UI/OrbitMenu/Layout.h"
#include "UI/Skins/SvgImage.h"

namespace Orbit::UI::Skins
{
	struct PartPixels
	{
		std::vector<std::uint8_t> rgba;
		int x = 0;
		int width = 0;
		int height = 0;
	};

	static int ControlsHintWidth(const SvgImage &a_image, int a_height)
	{
		const int width = static_cast<int>(static_cast<float>(a_height) * a_image.AspectRatio());
		return std::max(1, width / OrbitMenu::Layout::kControlsHintImageParts) * OrbitMenu::Layout::kControlsHintImageParts;
	}

	void SkinImages::Update(const Skin &a_skin, float a_pixelScale, const Config::Settings &a_settings)
	{
		const Sizes sizes{.pixelScale = a_pixelScale,
						  .slotKey = 2.0f * static_cast<float>(a_settings.slotKeyTextSize),
						  .pointer = static_cast<float>(a_settings.pointerSize),
						  .slot = static_cast<float>(a_settings.slotSize),
						  .highlightedSlotSize = a_settings.highlightedSlotSize,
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
		std::array<PartPixels, kPartCount> parts{};
		int textureWidth = Graphics::kImageGap;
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
			auto &pixels = parts[i];
			pixels.height = static_cast<int>(std::ceil(PartSize(part, sizes) * sizes.pixelScale));
			pixels.width = part == Part::kControlsHintBackground ? ControlsHintWidth(image, pixels.height) : pixels.height;
			pixels.rgba = image.Rasterize(pixels.width, pixels.height);
			if (pixels.rgba.empty())
			{
				continue;
			}
			pixels.x = textureWidth;
			textureWidth += pixels.width + Graphics::kImageGap;
			textureHeight = std::max(textureHeight, pixels.height + Graphics::kImageGap * 2);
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
			const auto &pixels = parts[i];
			if (!pixels.rgba.empty())
			{
				_texture.Upload(pixels.x, Graphics::kImageGap, pixels.width, pixels.height, pixels.rgba);
				_images[i] = _texture.Image(pixels.x, Graphics::kImageGap, pixels.width, pixels.height);
			}
		}
	}

	std::optional<Graphics::CachedImage> SkinImages::Find(Part a_part) const
	{
		return _images[static_cast<std::size_t>(a_part)];
	}

	float SkinImages::PartSize(Part a_part, const Sizes &a_sizes)
	{
		const float largestSlot = a_sizes.slot * a_sizes.highlightedSlotSize;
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
