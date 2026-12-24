#include "UI/OrbitMenu/Icons/IconRequest.h"

namespace Orbit::UI::OrbitMenu
{
	IconRequest IconRequest::FindIcon(const Core::SlotView &a_view, const Skins::Skin &a_skin)
	{
		IconRequest request;
		if (a_view.state == Core::SlotState::kEmpty)
		{
			return request;
		}
		if (const auto *form = RE::TESForm::LookupByID(a_view.formID))
		{
			request.skinFile = a_skin.IconFile(*form, a_view.type);
		}
		if (request.skinFile.empty())
		{
			request.icon = a_view.icon;
		}
		return request;
	}
}
