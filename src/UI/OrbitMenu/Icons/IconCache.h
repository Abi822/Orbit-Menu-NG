#pragma once

#include "Config/Settings.h"
#include "Core/Slots.h"
#include "UI/Graphics/GpuTexture.h"
#include "UI/OrbitMenu/Icons/IconRequest.h"
#include "UI/OrbitMenu/Icons/SwfFileCache.h"
#include <list>

namespace Orbit::UI::OrbitMenu
{
	enum class IconSize
	{
		kSlot,
		kItemDescription
	};

	class IconCache
	{
	public:
		void Update(const Core::PerSlot<IconRequest> &a_requests, std::uint32_t a_iconChanges, float a_pixelScale, const Config::Settings &a_settings);
		void Preload(const std::vector<IconRequest> &a_requests);
		std::optional<Graphics::CachedImage> Find(int a_slot, IconSize a_size) const;

	private:
		struct Icon
		{
			IconRequest request;
			Graphics::GpuTexture slotImage;
			Graphics::GpuTexture itemDescriptionImage;
		};

		const Icon *DrawOnce(const IconRequest &a_request);
		Icon Draw(const IconRequest &a_request);
		SwfFileCache _swfFiles;
		std::list<Icon> _icons;
		Core::PerSlot<const Icon *> _slotIcons{};
		std::uint32_t _seenIconChanges = 0;
		int _slotPixels = 0;
		int _itemDescriptionPixels = 0;
	};
}
