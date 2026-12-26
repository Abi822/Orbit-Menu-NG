#include "UI/OrbitMenu/Layout/ItemDescriptionLayout.h"
#include "UI/OrbitMenu/Layout/TextBlock.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr float kIconGap = 10.0f;
	constexpr float kMinTextSize = 12.0f;
	constexpr std::array kSmallerScales{0.9f, 0.8f, 0.7f};
	constexpr int kCenteringTries = 3;
	constexpr float kCenteringTolerance = 1.0f;

	static std::vector<TextSizes> SizesToTry(TextSizes a_sizes)
	{
		std::vector<TextSizes> sizesToTry{a_sizes};
		while (a_sizes.text > kMinTextSize)
		{
			a_sizes.text = std::max(a_sizes.text - 1.0f, kMinTextSize);
			sizesToTry.push_back(a_sizes);
		}
		for (const float scale : kSmallerScales)
		{
			sizesToTry.push_back(a_sizes.Scaled(scale));
		}
		return sizesToTry;
	}

	class FittedItemDescription
	{
	public:
		FittedItemDescription(const Graphics::TextMeasure &a_textMeasure, const Core::ItemDescription &a_description, const TextArea &a_area) : _textMeasure(a_textMeasure), _description(a_description), _area(a_area), _text(a_textMeasure, a_area) {}

		void FindSizes(const TextSizes &a_sizes)
		{
			for (const auto &sizes : SizesToTry(a_sizes))
			{
				_sizes = sizes;
				_text = PlaceText(_area);
				if (_text.Fits())
				{
					return;
				}
			}
		}

		void Center(float a_iconSpace)
		{
			TextArea area = _area;
			for (int i = 0; _text.Fits() && i < kCenteringTries; ++i)
			{
				area.topCenter.y = (a_iconSpace - _text.Height()) * 0.5f;
				if (area.topCenter.y <= _area.topCenter.y)
				{
					return;
				}
				TextBlock centeredText = PlaceText(area);
				if (!centeredText.Fits())
				{
					return;
				}
				const float heightChange = std::abs(centeredText.Height() - _text.Height());
				_text = std::move(centeredText);
				if (heightChange < kCenteringTolerance)
				{
					return;
				}
			}
		}

		const TextBlock &Text() const { return _text; }

	private:
		TextBlock PlaceText(const TextArea &a_area) const
		{
			TextBlock text{_textMeasure, a_area};
			text.AddTitle(_description.name, _sizes.title);
			text.AddDetails(_description, _sizes);
			return text;
		}

		Graphics::TextMeasure _textMeasure;
		const Core::ItemDescription &_description;
		TextArea _area;
		TextSizes _sizes;
		TextBlock _text;
	};

	static ItemDescriptionLayout PlaceFittedItemDescription(const Graphics::TextMeasure &a_textMeasure, const Core::ItemDescription &a_description, const Config::Settings &a_settings, float a_iconSize)
	{
		const float iconSpace = a_iconSize > 0.0f ? a_iconSize + kIconGap : 0.0f;
		FittedItemDescription fitted{a_textMeasure, a_description, TextArea::MakeInsideBackground(a_settings, iconSpace)};
		fitted.FindSizes(TextSizes::Make(a_settings));
		fitted.Center(iconSpace);
		return {.pieces = fitted.Text().Pieces(), .iconTop = fitted.Text().Top() - iconSpace};
	}

	static ItemDescriptionLayout PlaceStaticItemDescription(const Graphics::TextMeasure &a_textMeasure, const Core::ItemDescription &a_description, const Config::Settings &a_settings)
	{
		TextSizes sizes = TextSizes::Make(a_settings);
		sizes.lineSpacing = a_settings.itemDescriptionLineSpacing;
		TextBlock title{a_textMeasure, TextArea::Make(a_settings.itemDescriptionTitleX, a_settings.itemDescriptionTitleY, a_settings.itemDescriptionTitleWidth)};
		title.AddTitle(a_description.name, sizes.title);

		TextArea textArea = TextArea::Make(a_settings.itemDescriptionTextX, a_settings.itemDescriptionTextY, a_settings.itemDescriptionWidth);
		if (a_settings.itemDescriptionTextFollowsTitle)
		{
			textArea.topCenter.y += title.Height() - sizes.title;
		}
		TextBlock text{a_textMeasure, textArea};
		text.AddDetails(a_description, sizes);

		ItemDescriptionLayout layout{.pieces = title.Pieces()};
		layout.pieces.insert(layout.pieces.end(), text.Pieces().begin(), text.Pieces().end());
		return layout;
	}

	ItemDescriptionLayout ItemDescriptionLayout::PlaceItemDescription(const Graphics::TextMeasure &a_textMeasure, const Core::ItemDescription &a_description, const Config::Settings &a_settings, bool a_hasIcon)
	{
		const float iconSize = a_hasIcon && a_settings.showItemIconDescription ? static_cast<float>(a_settings.itemIconDescriptionSize) : 0.0f;
		if (!a_settings.showItemDescription || a_description.name.empty())
		{
			return {.iconTop = -iconSize * 0.5f};
		}
		if (a_settings.staticItemDescription)
		{
			return PlaceStaticItemDescription(a_textMeasure, a_description, a_settings);
		}
		return PlaceFittedItemDescription(a_textMeasure, a_description, a_settings, iconSize);
	}
}
