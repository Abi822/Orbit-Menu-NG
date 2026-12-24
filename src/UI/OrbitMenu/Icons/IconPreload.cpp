#include "UI/OrbitMenu/Icons/IconPreload.h"
#include "Items/Pages.h"
#include "Items/SlotViewBuilder.h"

namespace Orbit::UI::OrbitMenu
{
	void IconPreload::FindPageIcons(const Config::Settings &a_settings, const Skins::Skin &a_skin)
	{
		_pageIcons.clear();
		if (!a_settings.enablePages)
		{
			return;
		}
		auto settings = a_settings;
		settings.showItemDescription = false;
		const auto pages = Items::Pages::Get().Snapshot();
		const auto pageCount = static_cast<std::size_t>(a_settings.numberOfPages);
		for (std::size_t page = 0; page < pageCount; ++page)
		{
			for (const auto &view : Items::SlotViewBuilder::DescribeAll(pages[page], settings))
			{
				auto icon = IconRequest::FindIcon(view, a_skin);
				if (!icon.IsEmpty())
				{
					_pageIcons.push_back(std::move(icon));
				}
			}
		}
	}
}
