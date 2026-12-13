#include "UI/OrbitMenu/IconCache.h"
#include "UI/Graphics/SwfIcon.h"
#include "UI/Skins/SvgImage.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr int kGap = 2;
	constexpr int kIconSizes = 2;

	void IconCache::Update(const Core::PerSlot<IconRequest> &a_requests, std::uint32_t a_iconChanges, int a_slots, int a_pages, int a_slotPixels, int a_itemDescriptionPixels)
	{
		const bool pagesChanged = a_slots != _slots || a_pages != _pages;
		const bool restart = pagesChanged || a_slotPixels != _slotPixels || a_itemDescriptionPixels != _itemDescriptionPixels;
		if (a_iconChanges == _seenIconChanges && !restart)
		{
			return;
		}
		_seenIconChanges = a_iconChanges;
		if (restart)
		{
			_slots = a_slots;
			_pages = a_pages;
			_slotPixels = a_slotPixels;
			_itemDescriptionPixels = a_itemDescriptionPixels;
			_cellSize = std::max(a_slotPixels, a_itemDescriptionPixels) + kGap;
			const int rows = std::min(a_pages, D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION / (_cellSize * kIconSizes));
			_maxIcons = _slots * rows;
			_icons.clear();
			if (_texture.Create(_cellSize * _slots, _cellSize * kIconSizes * rows))
			{
				_texture.Clear();
				if (pagesChanged)
				{
					logger::info("Icon Cache: Room for {} icons, {} page(s)", _maxIcons, _pages);
				}
			}
		}
		_slotIcons.fill(-1);
		if (!_texture.Valid())
		{
			return;
		}

		for (std::size_t slot = 0; slot < a_requests.size(); ++slot)
		{
			_slotIcons[slot] = IndexOf(a_requests[slot]);
		}

		const Graphics::GpuTexture::RenderTarget target{_texture};
		if (!target.Bound())
		{
			return;
		}
		int drawn = 0;
		for (std::size_t slot = 0; slot < a_requests.size(); ++slot)
		{
			const auto &request = a_requests[slot];
			if (request.Empty() || _slotIcons[slot] >= 0)
			{
				continue;
			}
			int index = IndexOf(request);
			if (index < 0)
			{
				index = FreeIndex();
				if (index < 0)
				{
					continue;
				}
				Store(index, request);
				++drawn;
			}
			_slotIcons[slot] = index;
		}
		if (drawn > 0 && !restart)
		{
			logger::info("Icon Cache: {} new icon(s) drawn, {} of {} cached", drawn, _icons.size(), _maxIcons);
		}
	}

	void IconCache::Preload(const std::vector<IconRequest> &a_requests)
	{
		if (!_texture.Valid())
		{
			return;
		}
		const Graphics::GpuTexture::RenderTarget target{_texture};
		if (!target.Bound())
		{
			return;
		}
		for (const auto &request : a_requests)
		{
			if (IndexOf(request) >= 0)
			{
				continue;
			}
			int index = static_cast<int>(_icons.size());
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
		logger::info("Icon Cache: Loading finished {} of {} cached", _icons.size(), _maxIcons);
	}

	std::optional<Graphics::CachedImage> IconCache::Find(int a_slot, IconSize a_size) const
	{
		if (!Core::IsValidSlot(a_slot) || !_texture.Valid())
		{
			return std::nullopt;
		}
		const int index = _slotIcons[static_cast<std::size_t>(a_slot)];
		if (index < 0)
		{
			return std::nullopt;
		}
		const int pixels = Pixels(a_size);
		return _texture.Image(CellX(index), CellY(index, a_size), pixels, pixels);
	}

	int IconCache::IndexOf(const IconRequest &a_request) const
	{
		const auto icon = std::ranges::find(_icons, a_request);
		return icon != _icons.end() ? static_cast<int>(icon - _icons.begin()) : -1;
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
		return -1;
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
			const std::vector<std::uint8_t> blank(static_cast<std::size_t>(_cellSize) * static_cast<std::size_t>(_cellSize) * 4);
			_texture.Upload(CellX(a_index), CellY(a_index, IconSize::kSlot), _slotPixels, _slotPixels, blank);
			_texture.Upload(CellX(a_index), CellY(a_index, IconSize::kItemDescription), _itemDescriptionPixels, _itemDescriptionPixels, blank);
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
			const auto slotIcon = image.Rasterize(_slotPixels, _slotPixels);
			const auto itemDescriptionIcon = image.Rasterize(_itemDescriptionPixels, _itemDescriptionPixels);
			if (slotIcon.empty() || itemDescriptionIcon.empty())
			{
				return;
			}
			_texture.Upload(x, CellY(a_index, IconSize::kSlot), _slotPixels, _slotPixels, slotIcon);
			_texture.Upload(x, CellY(a_index, IconSize::kItemDescription), _itemDescriptionPixels, _itemDescriptionPixels, itemDescriptionIcon);
			return;
		}
		Graphics::SwfIcon icon{a_request.source, a_request.label, a_request.tint};
		if (!icon.Valid())
		{
			return;
		}
		icon.Render(x, CellY(a_index, IconSize::kSlot), _slotPixels, _texture.Width(), _texture.Height());
		icon.Render(x, CellY(a_index, IconSize::kItemDescription), _itemDescriptionPixels, _texture.Width(), _texture.Height());
	}

	int IconCache::Pixels(IconSize a_size) const
	{
		return a_size == IconSize::kSlot ? _slotPixels : _itemDescriptionPixels;
	}

	int IconCache::CellX(int a_index) const
	{
		return a_index % _slots * _cellSize + kGap / 2;
	}

	int IconCache::CellY(int a_index, IconSize a_size) const
	{
		return (a_index / _slots * kIconSizes + (a_size == IconSize::kSlot ? 0 : 1)) * _cellSize + kGap / 2;
	}
}
