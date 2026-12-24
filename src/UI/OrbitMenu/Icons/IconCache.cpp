#include "UI/OrbitMenu/Icons/IconCache.h"
#include "UI/Graphics/SwfIcon.h"
#include "UI/Skins/SvgImage.h"

namespace Orbit::UI::OrbitMenu
{
	static int PixelSize(float a_size, float a_pixelScale)
	{
		return static_cast<int>(std::ceil(a_size * a_pixelScale));
	}

	static Graphics::GpuTexture CreateBlankImage(int a_pixels)
	{
		Graphics::GpuTexture image;
		image.Create(a_pixels + Graphics::kImageGap * 2, a_pixels + Graphics::kImageGap * 2);
		image.Clear();
		return image;
	}

	static Graphics::GpuTexture DrawSvg(const Skins::SvgImage &a_svg, int a_pixels)
	{
		auto image = CreateBlankImage(a_pixels);
		image.Upload(Graphics::kImageGap, Graphics::kImageGap, a_pixels, a_pixels, a_svg.Rasterize(a_pixels, a_pixels));
		return image;
	}

	static Graphics::GpuTexture DrawSwf(Graphics::SwfIcon &a_swf, int a_pixels)
	{
		auto image = CreateBlankImage(a_pixels);
		const Graphics::GpuTexture::RenderTarget target{image};
		if (target.IsBound())
		{
			a_swf.Render(Graphics::kImageGap, Graphics::kImageGap, a_pixels, image.Width(), image.Height());
		}
		return image;
	}

	void IconCache::Update(const Core::PerSlot<IconRequest> &a_requests, std::uint32_t a_iconChanges, float a_pixelScale, const Config::Settings &a_settings)
	{
		const float slotIconSize = static_cast<float>(a_settings.slotIconSize) * a_settings.highlightedSlotSize;
		const auto itemDescriptionIconSize = static_cast<float>(a_settings.itemIconDescriptionSize);
		const int slotPixels = PixelSize(slotIconSize, a_pixelScale);
		const int itemDescriptionPixels = PixelSize(itemDescriptionIconSize, a_pixelScale);
		const bool sizesChanged = slotPixels != _slotPixels || itemDescriptionPixels != _itemDescriptionPixels;
		if (a_iconChanges == _seenIconChanges && !sizesChanged)
		{
			return;
		}
		_seenIconChanges = a_iconChanges;
		if (sizesChanged)
		{
			_slotPixels = slotPixels;
			_itemDescriptionPixels = itemDescriptionPixels;
			_icons.clear();
		}

		const auto iconsBefore = _icons.size();
		for (std::size_t slot = 0; slot < a_requests.size(); ++slot)
		{
			_slotIcons[slot] = DrawOnce(a_requests[slot]);
		}
		if (_icons.size() > iconsBefore && !sizesChanged)
		{
			logger::info("Icon Cache: {} new Icon(s) drawn, {} Icon(s) cached", _icons.size() - iconsBefore, _icons.size());
		}
	}

	void IconCache::Preload(const std::vector<IconRequest> &a_requests)
	{
		for (const auto &request : a_requests)
		{
			DrawOnce(request);
		}
		logger::info("Icon Cache: Loading finished {} Icon(s) cached", _icons.size());
	}

	std::optional<Graphics::CachedImage> IconCache::Find(int a_slot, IconSize a_size) const
	{
		if (!Core::IsValidSlot(a_slot))
		{
			return std::nullopt;
		}
		const auto *icon = _slotIcons[static_cast<std::size_t>(a_slot)];
		if (!icon)
		{
			return std::nullopt;
		}
		const auto &image = a_size == IconSize::kSlot ? icon->slotImage : icon->itemDescriptionImage;
		if (!image.IsValid())
		{
			return std::nullopt;
		}
		const int pixels = image.Width() - Graphics::kImageGap * 2;
		return image.Image(Graphics::kImageGap, Graphics::kImageGap, pixels, pixels);
	}

	const IconCache::Icon *IconCache::DrawOnce(const IconRequest &a_request)
	{
		if (a_request.IsEmpty())
		{
			return nullptr;
		}
		for (const auto &icon : _icons)
		{
			if (icon.request == a_request)
			{
				return &icon;
			}
		}
		_icons.push_back(Draw(a_request));
		return &_icons.back();
	}

	IconCache::Icon IconCache::Draw(const IconRequest &a_request) const
	{
		if (!a_request.skinFile.empty())
		{
			const Skins::SvgImage svg{a_request.skinFile};
			return {.request = a_request, .slotImage = DrawSvg(svg, _slotPixels), .itemDescriptionImage = DrawSvg(svg, _itemDescriptionPixels)};
		}
		Graphics::SwfIcon swf{a_request.icon.source, a_request.icon.label, a_request.icon.color};
		return {.request = a_request, .slotImage = DrawSwf(swf, _slotPixels), .itemDescriptionImage = DrawSwf(swf, _itemDescriptionPixels)};
	}
}
