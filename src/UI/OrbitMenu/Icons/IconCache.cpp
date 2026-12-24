#include "UI/OrbitMenu/Icons/IconCache.h"
#include "Core/Pages.h"
#include "UI/Graphics/SwfIcon.h"
#include "UI/Skins/SvgImage.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr int kIconSizes = 2;
	constexpr int kIconNone = -1;

	static int PixelSize(float a_size, float a_pixelScale)
	{
		return static_cast<int>(std::ceil(a_size * a_pixelScale));
	}

	void IconCache::Update(const Core::PerSlot<IconRequest> &a_requests, std::uint32_t a_iconChanges, float a_pixelScale, const Config::Settings &a_settings)
	{
		const float slotIcon = static_cast<float>(a_settings.slotIconSize) * a_settings.highlightedSlotSize;
		const auto itemDescriptionIcon = static_cast<float>(a_settings.itemIconDescriptionSize);
		const Sizes sizes{.slotCount = a_settings.numberOfSlots,
						  .pageCount = a_settings.enablePages ? a_settings.numberOfPages : Core::kOnePage,
						  .slotPixels = PixelSize(slotIcon, a_pixelScale),
						  .itemDescriptionPixels = PixelSize(itemDescriptionIcon, a_pixelScale)};
		const bool sizesChanged = sizes != _sizes;
		if (a_iconChanges == _seenIconChanges && !sizesChanged)
		{
			return;
		}
		_seenIconChanges = a_iconChanges;
		if (sizesChanged)
		{
			Resize(sizes);
		}

		_slotIcons.fill(kIconNone);
		if (!_texture.IsValid())
		{
			return;
		}
		for (std::size_t slot = 0; slot < a_requests.size(); ++slot)
		{
			_slotIcons[slot] = IndexOf(a_requests[slot]);
		}
		const int drawnCount = DrawMissing(a_requests);
		if (drawnCount > 0 && !sizesChanged)
		{
			logger::info("Icon Cache: {} new Icon(s) drawn, {} of {} Slots cached", drawnCount, _icons.size(), _maxIcons);
		}
	}

	void IconCache::Preload(const std::vector<IconRequest> &a_requests)
	{
		if (!_texture.IsValid())
		{
			return;
		}
		const Graphics::GpuTexture::RenderTarget target{_texture};
		if (!target.IsBound())
		{
			return;
		}
		for (const auto &request : a_requests)
		{
			if (IndexOf(request) != kIconNone)
			{
				continue;
			}
			auto index = static_cast<int>(_icons.size());
			if (index >= _maxIcons)
			{
				const auto unused = std::ranges::find_if(_icons, [&](const IconRequest &a_icon)
														 { return std::ranges::find(a_requests, a_icon) == a_requests.end(); });
				if (unused == _icons.end())
				{
					logger::warn("Icon Cache: No room left");
					break;
				}
				index = static_cast<int>(unused - _icons.begin());
			}
			Store(index, request);
		}
		logger::info("Icon Cache: Loading finished {} of {} Slots cached", _icons.size(), _maxIcons);
	}

	std::optional<Graphics::CachedImage> IconCache::Find(int a_slot, IconSize a_size) const
	{
		if (!Core::IsValidSlot(a_slot) || !_texture.IsValid())
		{
			return std::nullopt;
		}
		const int index = _slotIcons[static_cast<std::size_t>(a_slot)];
		if (index == kIconNone)
		{
			return std::nullopt;
		}
		const int pixels = Pixels(a_size);
		return _texture.Image(CellX(index), CellY(index, a_size), pixels, pixels);
	}

	void IconCache::Resize(const Sizes &a_sizes)
	{
		const bool roomChanged = a_sizes.slotCount != _sizes.slotCount || a_sizes.pageCount != _sizes.pageCount;
		_sizes = a_sizes;
		_cellSize = std::max(_sizes.slotPixels, _sizes.itemDescriptionPixels) + Graphics::kImageGap;
		const int rows = std::min(_sizes.pageCount, D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION / (_cellSize * kIconSizes));
		_maxIcons = _sizes.slotCount * rows;
		_icons.clear();
		if (!_texture.Create(_cellSize * _sizes.slotCount, _cellSize * kIconSizes * rows))
		{
			return;
		}
		_texture.Clear();
		if (roomChanged)
		{
			logger::info("Icon Cache: Room for {} Slots with Icons, {} page(s)", _maxIcons, _sizes.pageCount);
		}
	}

	int IconCache::DrawMissing(const Core::PerSlot<IconRequest> &a_requests)
	{
		const Graphics::GpuTexture::RenderTarget target{_texture};
		if (!target.IsBound())
		{
			return 0;
		}
		int drawnCount = 0;
		for (std::size_t slot = 0; slot < a_requests.size(); ++slot)
		{
			const auto &request = a_requests[slot];
			int &index = _slotIcons[slot];
			if (request.IsEmpty() || index != kIconNone)
			{
				continue;
			}
			index = IndexOf(request);
			if (index == kIconNone)
			{
				index = FreeIndex();
				if (index != kIconNone)
				{
					Store(index, request);
					++drawnCount;
				}
			}
		}
		return drawnCount;
	}

	int IconCache::IndexOf(const IconRequest &a_request) const
	{
		const auto icon = std::ranges::find(_icons, a_request);
		return icon != _icons.end() ? static_cast<int>(icon - _icons.begin()) : kIconNone;
	}

	int IconCache::FreeIndex() const
	{
		if (static_cast<int>(_icons.size()) < _maxIcons)
		{
			return static_cast<int>(_icons.size());
		}
		for (int index = 0; index < _maxIcons; ++index)
		{
			if (std::ranges::find(_slotIcons, index) == _slotIcons.end())
			{
				return index;
			}
		}
		return kIconNone;
	}

	void IconCache::Store(int a_index, const IconRequest &a_request)
	{
		const auto index = static_cast<std::size_t>(a_index);
		if (index == _icons.size())
		{
			_icons.push_back(a_request);
		}
		else
		{
			const std::vector<std::uint8_t> blank(static_cast<std::size_t>(_cellSize) * static_cast<std::size_t>(_cellSize) * Graphics::kBytesPerPixel);
			_texture.Upload(CellX(a_index), CellY(a_index, IconSize::kSlot), _sizes.slotPixels, _sizes.slotPixels, blank);
			_texture.Upload(CellX(a_index), CellY(a_index, IconSize::kItemDescription), _sizes.itemDescriptionPixels, _sizes.itemDescriptionPixels, blank);
			_icons[index] = a_request;
		}
		Draw(a_request, a_index);
	}

	void IconCache::Draw(const IconRequest &a_request, int a_index)
	{
		const int x = CellX(a_index);
		if (!a_request.skinFile.empty())
		{
			const Skins::SvgImage image{a_request.skinFile};
			const auto slotIcon = image.Rasterize(_sizes.slotPixels, _sizes.slotPixels);
			const auto itemDescriptionIcon = image.Rasterize(_sizes.itemDescriptionPixels, _sizes.itemDescriptionPixels);
			if (slotIcon.empty() || itemDescriptionIcon.empty())
			{
				return;
			}
			_texture.Upload(x, CellY(a_index, IconSize::kSlot), _sizes.slotPixels, _sizes.slotPixels, slotIcon);
			_texture.Upload(x, CellY(a_index, IconSize::kItemDescription), _sizes.itemDescriptionPixels, _sizes.itemDescriptionPixels, itemDescriptionIcon);
			return;
		}
		Graphics::SwfIcon icon{a_request.icon.source, a_request.icon.label, a_request.icon.color};
		if (!icon.IsValid())
		{
			return;
		}
		icon.Render(x, CellY(a_index, IconSize::kSlot), _sizes.slotPixels, _texture.Width(), _texture.Height());
		icon.Render(x, CellY(a_index, IconSize::kItemDescription), _sizes.itemDescriptionPixels, _texture.Width(), _texture.Height());
	}

	int IconCache::Pixels(IconSize a_size) const
	{
		return a_size == IconSize::kSlot ? _sizes.slotPixels : _sizes.itemDescriptionPixels;
	}

	int IconCache::CellX(int a_index) const
	{
		return a_index % _sizes.slotCount * _cellSize + Graphics::kImageGap / 2;
	}

	int IconCache::CellY(int a_index, IconSize a_size) const
	{
		return (a_index / _sizes.slotCount * kIconSizes + (a_size == IconSize::kSlot ? 0 : 1)) * _cellSize + Graphics::kImageGap / 2;
	}
}
