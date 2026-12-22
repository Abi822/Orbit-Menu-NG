#pragma once

#include "Config/Settings.h"
#include "Core/Slots.h"
#include "UI/Graphics/GpuTexture.h"

namespace Orbit::UI::OrbitMenu
{
	struct IconRequest
	{
		std::filesystem::path skinFile;
		std::string source;
		std::string label;
		std::optional<std::uint32_t> tint;
		bool Empty() const { return skinFile.empty() && label.empty(); }
		bool operator==(const IconRequest &) const = default;
	};

	enum class IconSize
	{
		kSlot,
		kItemDescription
	};

	class IconCache
	{
	public:
		void Update(const Core::PerSlot<IconRequest> &a_requests, std::uint32_t a_iconChanges, float a_pixelScale, const Config::Settings &a_settings, int a_pageCount);
		void Preload(const std::vector<IconRequest> &a_requests);
		std::optional<Graphics::CachedImage> Find(int a_slot, IconSize a_size) const;

	private:
		struct Sizes
		{
			int slotCount = Core::kNoSlots;
			int pageCount = 0;
			int slotPixels = 0;
			int itemDescriptionPixels = 0;
			bool operator==(const Sizes &) const = default;
		};

		void Resize(const Sizes &a_sizes);
		int DrawMissing(const Core::PerSlot<IconRequest> &a_requests);
		int IndexOf(const IconRequest &a_request) const;
		int FreeIndex() const;
		void Store(int a_index, const IconRequest &a_request);
		void Draw(const IconRequest &a_request, int a_index);
		int Pixels(IconSize a_size) const;
		int CellX(int a_index) const;
		int CellY(int a_index, IconSize a_size) const;
		Graphics::GpuTexture _texture;
		std::vector<IconRequest> _icons;
		Core::PerSlot<int> _slotIcons{};
		std::uint32_t _seenIconChanges = 0;
		Sizes _sizes;
		int _cellSize = 0;
		int _maxIcons = 0;
	};
}
