#include "UI/Skins/SkinImages.h"
#include "UI/OrbitMenu/Layout/Layout.h"
#include "UI/Skins/SvgImage.h"

namespace Orbit::UI::Skins
{
	static float PartSize(Part a_part, const Config::Settings &a_settings)
	{
		const float largestSlot = static_cast<float>(a_settings.slotSize) * a_settings.highlightedSlotSize;
		switch (a_part)
		{
		case Part::kItemDescriptionBackground:
			return static_cast<float>(a_settings.itemDescriptionBackgroundSize);
		case Part::kSlotGlow:
			return largestSlot * OrbitMenu::Layout::kSlotGlowRatio;
		case Part::kPointer:
			return static_cast<float>(a_settings.pointerSize);
		case Part::kSlotKeyBackground:
			return 2.0f * static_cast<float>(a_settings.slotKeyTextSize);
		case Part::kPageIndicatorActive:
		case Part::kPageIndicatorInactive:
			return static_cast<float>(a_settings.pageIndicatorSize);
		case Part::kControlsHintBackground:
			return static_cast<float>(a_settings.controlsHintTextSize) * OrbitMenu::Layout::kControlsHintHeight;
		default:
			return largestSlot;
		}
	}

	static int ControlsHintWidth(const SvgImage &a_image, int a_height)
	{
		const auto width = static_cast<int>(static_cast<float>(a_height) * a_image.AspectRatio());
		return std::max(1, width / OrbitMenu::Layout::kControlsHintImageParts) * OrbitMenu::Layout::kControlsHintImageParts;
	}

	static Graphics::GpuTexture DrawPart(Part a_part, const std::filesystem::path &a_file, int a_height)
	{
		const SvgImage svg{a_file};
		const int width = a_part == Part::kControlsHintBackground ? ControlsHintWidth(svg, a_height) : a_height;
		const auto pixels = svg.Rasterize(width, a_height);
		Graphics::GpuTexture texture;
		if (!pixels.empty() && texture.Create(width, a_height))
		{
			texture.Upload(pixels);
		}
		return texture;
	}

	void SkinImages::Update(const Skin &a_skin, float a_pixelScale, const Config::Settings &a_settings)
	{
		if (a_skin.ChangeCount() != _seenSkinChanges)
		{
			_seenSkinChanges = a_skin.ChangeCount();
			_images = {};
		}

		for (std::size_t i = 0; i < kPartCount; ++i)
		{
			const auto part = static_cast<Part>(i);
			const auto &file = a_skin.PartFile(part);
			if (file.empty())
			{
				continue;
			}
			const int height = static_cast<int>(std::ceil(PartSize(part, a_settings) * a_pixelScale));
			if (height != _images[i].height)
			{
				_images[i] = {.texture = DrawPart(part, file, height), .height = height};
			}
		}
	}

	std::optional<Graphics::CachedImage> SkinImages::Find(Part a_part) const
	{
		return _images[static_cast<std::size_t>(a_part)].texture.Image();
	}
}
