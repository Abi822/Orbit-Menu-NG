#include "UI/OrbitMenu/Layout/ItemDescriptionLayout.h"
#include "UI/OrbitMenu/Layout/Layout.h"
#include <cfloat>
#include <ranges>
#include <span>

namespace Orbit::UI::OrbitMenu
{
	constexpr float kEdgeInset = 16.0f;
	constexpr float kIconInset = 22.0f;
	constexpr float kIconGap = 10.0f;
	constexpr float kGap = 8.0f;
	constexpr float kNameLineHeight = 1.1f;
	constexpr std::size_t kNameLines = 2;
	constexpr float kMinNameRatio = 0.7f;
	constexpr float kValueSize = 20.0f;
	constexpr float kLabelRatio = 0.6f;
	constexpr float kLabelSpacingRatio = 0.2f;
	constexpr float kStatSpacingRatio = 0.7f;
	constexpr float kStatRowGapRatio = 0.25f;
	constexpr float kMinRowScale = 0.85f;
	constexpr float kTextSize = 17.0f;
	constexpr float kMinTextSize = 12.0f;
	constexpr float kTextLineHeight = 1.2f;
	constexpr std::size_t kNoLineLimit = SIZE_MAX;
	constexpr std::array kSmallerHeaders{0.9f, 0.8f, 0.7f};
	constexpr int kEvenLineTries = 8;
	constexpr int kCenteringTries = 3;
	constexpr float kCenteringTolerance = 1.0f;

	struct Sizes
	{
		float title = 0.0f;
		float headerScale = 1.0f;
		float text = 0.0f;
	};

	struct TextStyle
	{
		float size = 0.0f;
		float lineHeight = 0.0f;
		std::size_t maxLines = kNoLineLimit;
		ItemDescriptionLayout::TextRole role = ItemDescriptionLayout::TextRole::kText;
	};

	struct Block
	{
		std::vector<ItemDescriptionLayout::TextPiece> pieces;
		float top = 0.0f;
		float y = 0.0f;
		float bottom = 0.0f;
		bool even = false;
		bool fits = true;
		float Height() const { return y - top; }

		void AddGap(float a_gap)
		{
			if (!pieces.empty())
			{
				y += a_gap;
			}
		}
	};

	struct Words
	{
		std::vector<Graphics::Word> text;
		float space = 0.0f;
	};

	struct Line
	{
		std::string text;
		float width = 0.0f;
	};

	struct WrappedText
	{
		std::vector<Line> lines;
		bool fits = true;
	};

	static float HalfWidthAt(float a_radius, float a_y)
	{
		const float half = Core::SliceAngle(Layout::kItemDescriptionSides) * 0.5f;
		const float side = Layout::InnerRadius(a_radius) - kEdgeInset;
		const float diagonal = a_radius * (std::cos(half) + std::sin(half)) - kEdgeInset * std::numbers::sqrt2_v<float> - std::abs(a_y);
		return std::max(0.0f, std::min(side, diagonal));
	}

	static float WidthAt(float a_radius, float a_top, float a_height)
	{
		return 2.0f * std::min(HalfWidthAt(a_radius, a_top), HalfWidthAt(a_radius, a_top + a_height));
	}

	static TextStyle NameStyle(float a_size)
	{
		return {a_size, a_size * kNameLineHeight, kNameLines, ItemDescriptionLayout::TextRole::kName};
	}

	class Placer
	{
	public:
		Placer(const Graphics::TextMeasure &a_text, float a_radius, float a_fixedWidth = 0.0f) : _text(a_text), _radius(a_radius), _fixedWidth(a_fixedWidth) {}

		Block Place(const Core::ItemDescription &a_description, const Sizes &a_sizes, float a_top, float a_bottom, bool a_even) const
		{
			Block block{.top = a_top, .y = a_top, .bottom = a_bottom, .even = a_even};
			AddName(block, a_description.name, a_sizes.title);
			AddDetails(block, a_description, a_sizes.headerScale, {a_sizes.text, a_sizes.text * kTextLineHeight});
			return block;
		}

		Block PlaceTitle(std::string_view a_name, float a_size, float a_top) const
		{
			Block block{.top = a_top, .y = a_top, .bottom = FLT_MAX, .even = true};
			AddLines(block, a_name, NameStyle(a_size));
			return block;
		}

		Block PlaceDetails(const Core::ItemDescription &a_description, float a_headerScale, const TextStyle &a_style, float a_top) const
		{
			Block block{.top = a_top, .y = a_top, .bottom = FLT_MAX, .even = true};
			AddDetails(block, a_description, a_headerScale, a_style);
			return block;
		}

	private:
		float LineWidth(float a_top, float a_size) const
		{
			return _fixedWidth > 0.0f ? _fixedWidth : WidthAt(_radius, a_top, a_size);
		}

		Words Measure(float a_size, std::string_view a_text, float a_narrowestLine) const
		{
			Words words;
			for (const auto line : std::views::split(a_text, '\n'))
			{
				const auto lineWords = _text.SplitWords(a_size, {line.begin(), line.end()}, a_narrowestLine);
				if (!lineWords.empty() && !words.text.empty())
				{
					words.text.push_back({});
				}
				words.text.insert(words.text.end(), lineWords.begin(), lineWords.end());
			}
			words.space = _text.Width(a_size, " ");
			return words;
		}

		Line NextLine(const Words &a_words, std::size_t &a_next, float a_maxWidth) const
		{
			const auto &words = a_words.text;
			Line line{std::string{words[a_next].text}, words[a_next].width};
			for (++a_next; a_next < words.size() && !words[a_next].text.empty(); ++a_next)
			{
				const auto &word = words[a_next];
				const float longerWidth = line.width + (word.spaceBefore ? a_words.space : 0.0f) + word.width;
				if (longerWidth > a_maxWidth)
				{
					break;
				}
				if (word.spaceBefore)
				{
					line.text += ' ';
				}
				line.text += word.text;
				line.width = longerWidth;
			}
			if (a_next < words.size() && words[a_next].text.empty())
			{
				++a_next;
			}
			return line;
		}

		WrappedText Wrap(const Words &a_words, const TextStyle &a_style, const Block &a_block, float a_maxWidth) const
		{
			WrappedText wrapped;
			std::size_t next = 0;
			float top = a_block.y;
			while (next < a_words.text.size())
			{
				if (top + a_style.size > a_block.bottom)
				{
					wrapped.fits = false;
					break;
				}
				const float width = std::min(LineWidth(top, a_style.size), a_maxWidth);
				const bool last = wrapped.lines.size() + 1 == a_style.maxLines || top + a_style.lineHeight + a_style.size > a_block.bottom;
				Line line = NextLine(a_words, next, width);
				if ((last && next < a_words.text.size()) || line.width > width)
				{
					_text.Shorten(a_style.size, line.text, width);
					line.width = _text.Width(a_style.size, line.text);
					wrapped.fits = false;
				}
				wrapped.lines.push_back(std::move(line));
				if (last)
				{
					break;
				}
				top += a_style.lineHeight;
			}
			return wrapped;
		}

		WrappedText WrapEvenly(const Words &a_words, const TextStyle &a_style, const Block &a_block) const
		{
			WrappedText wrapped = Wrap(a_words, a_style, a_block, FLT_MAX);
			if (!wrapped.fits || wrapped.lines.size() < 2)
			{
				return wrapped;
			}
			float narrow = std::ranges::max_element(a_words.text, {}, &Graphics::Word::width)->width;
			float wide = std::ranges::max_element(wrapped.lines, {}, &Line::width)->width;
			for (int i = 0; i < kEvenLineTries; ++i)
			{
				const float maxWidth = (narrow + wide) * 0.5f;
				WrappedText narrower = Wrap(a_words, a_style, a_block, maxWidth);
				if (narrower.fits && narrower.lines.size() <= wrapped.lines.size())
				{
					wide = maxWidth;
					wrapped = std::move(narrower);
				}
				else
				{
					narrow = maxWidth;
				}
			}
			return wrapped;
		}

		bool AddLines(Block &a_block, std::string_view a_text, const TextStyle &a_style) const
		{
			const Words words = Measure(a_style.size, a_text, LineWidth(a_block.bottom - a_style.size, a_style.size));
			const WrappedText wrapped = a_block.even ? WrapEvenly(words, a_style, a_block) : Wrap(words, a_style, a_block, FLT_MAX);
			float top = a_block.y;
			for (const auto &line : wrapped.lines)
			{
				a_block.pieces.push_back({line.text, a_style.size, {-line.width * 0.5f, top}, a_style.role});
				a_block.y = top + a_style.size;
				top += a_style.lineHeight;
			}
			a_block.fits = a_block.fits && wrapped.fits;
			return wrapped.fits;
		}

		void AddName(Block &a_block, std::string_view a_name, float a_size) const
		{
			const float smallest = a_size * kMinNameRatio;
			for (float size = a_size;; size -= 1.0f)
			{
				Block nameBlock = a_block;
				if (AddLines(nameBlock, a_name, NameStyle(size)) || size - 1.0f < smallest)
				{
					a_block = std::move(nameBlock);
					return;
				}
			}
		}

		void AddDetails(Block &a_block, const Core::ItemDescription &a_description, float a_headerScale, const TextStyle &a_style) const
		{
			if (!a_description.footer.empty())
			{
				a_block.AddGap(kGap * a_headerScale);
				AddStats(a_block, a_description.footer, kValueSize * a_headerScale);
			}
			if (!a_description.text.empty())
			{
				a_block.AddGap(kGap * a_headerScale);
				AddLines(a_block, a_description.text, a_style);
			}
		}

		float StatWidth(const Core::ItemStat &a_stat, float a_size) const
		{
			const float labelSize = a_size * kLabelRatio;
			float width = _text.Width(a_size, a_stat.value);
			if (!a_stat.label.empty())
			{
				width += _text.Width(labelSize, a_stat.label) + a_size * kLabelSpacingRatio;
			}
			if (!a_stat.suffix.empty())
			{
				width += _text.Width(labelSize, a_stat.suffix) + a_size * kLabelSpacingRatio;
			}
			return width;
		}

		float RowWidth(std::span<const Core::ItemStat> a_row, float a_size) const
		{
			float width = a_size * kStatSpacingRatio * static_cast<float>(a_row.size() - 1);
			for (const auto &stat : a_row)
			{
				width += StatWidth(stat, a_size);
			}
			return width;
		}

		std::span<const Core::ItemStat> NextRow(std::span<const Core::ItemStat> a_stats, float a_size, float a_width) const
		{
			const float rowScale = _fixedWidth > 0.0f ? 1.0f : kMinRowScale;
			std::size_t statCount = 1;
			while (statCount < a_stats.size() && RowWidth(a_stats.first(statCount + 1), a_size) * rowScale <= a_width)
			{
				++statCount;
			}
			return a_stats.first(statCount);
		}

		void AddStats(Block &a_block, std::span<const Core::ItemStat> a_stats, float a_size) const
		{
			const float rowGap = a_size * kStatRowGapRatio;
			std::vector<std::span<const Core::ItemStat>> rows;
			float scale = 1.0f;
			float top = a_block.y;
			while (!a_stats.empty())
			{
				const float width = LineWidth(top, a_size);
				const auto row = NextRow(a_stats, a_size, width);
				if (_fixedWidth <= 0.0f)
				{
					scale = std::min(scale, width / RowWidth(row, a_size));
				}
				rows.push_back(row);
				a_stats = a_stats.subspan(row.size());
				top += a_size + rowGap;
			}

			const float size = a_size * scale;
			for (std::size_t i = 0; i < rows.size(); ++i)
			{
				if (i > 0)
				{
					a_block.y += rowGap * scale;
				}
				if (a_block.y + size > a_block.bottom)
				{
					a_block.fits = false;
					return;
				}
				AddStatRow(a_block, rows[i], size);
			}
		}

		void AddStatRow(Block &a_block, std::span<const Core::ItemStat> a_row, float a_size) const
		{
			const float top = a_block.y;
			const float labelSize = a_size * kLabelRatio;
			const float labelTop = top + (a_size - labelSize) * 0.8f;
			float x = -RowWidth(a_row, a_size) * 0.5f;
			for (const auto &stat : a_row)
			{
				if (!stat.label.empty())
				{
					x += AddStatText(a_block, stat.label, labelSize, {x, labelTop}, ItemDescriptionLayout::TextRole::kLabel);
					x += a_size * kLabelSpacingRatio;
				}
				x += AddStatText(a_block, stat.value, a_size, {x, top}, ItemDescriptionLayout::TextRole::kValue);
				if (!stat.suffix.empty())
				{
					x += a_size * kLabelSpacingRatio;
					x += AddStatText(a_block, stat.suffix, labelSize, {x, labelTop}, ItemDescriptionLayout::TextRole::kLabel);
				}
				x += a_size * kStatSpacingRatio;
			}
			a_block.y = top + a_size;
		}

		float AddStatText(Block &a_block, const std::string &a_text, float a_size, ImVec2 a_topLeft, ItemDescriptionLayout::TextRole a_role) const
		{
			a_block.pieces.push_back({a_text, a_size, a_topLeft, a_role});
			return _text.Width(a_size, a_text);
		}

		Graphics::TextMeasure _text;
		float _radius;
		float _fixedWidth;
	};

	static std::vector<Sizes> SizesToTry(float a_titleSize, float a_textSize)
	{
		const float headerScale = a_textSize / kTextSize;
		const float smallestText = std::min(a_textSize, kMinTextSize);
		std::vector<Sizes> sizes;
		for (float size = a_textSize; size > smallestText; size -= 1.0f)
		{
			sizes.push_back({a_titleSize, headerScale, size});
		}
		sizes.push_back({a_titleSize, headerScale, smallestText});
		for (const float scale : kSmallerHeaders)
		{
			sizes.push_back({a_titleSize * scale, headerScale * scale, smallestText * scale});
		}
		return sizes;
	}

	static ItemDescriptionLayout ComputeDynamicDescription(const Graphics::TextMeasure &a_text, const Core::ItemDescription &a_description, const Config::Settings &a_settings, bool a_hasIcon)
	{
		const float iconSize = a_hasIcon && a_settings.showItemIconDescription ? static_cast<float>(a_settings.itemIconDescriptionSize) : 0.0f;
		ItemDescriptionLayout layout;
		layout.iconTop = -iconSize * 0.5f;
		if (a_description.name.empty())
		{
			return layout;
		}

		const bool showIcon = iconSize > 0.0f;
		const float radius = static_cast<float>(a_settings.itemDescriptionBackgroundSize) * 0.5f;
		const float innerRadius = Layout::InnerRadius(radius);
		const float iconSpace = showIcon ? iconSize + kIconGap : 0.0f;
		const float top = showIcon ? kIconInset + iconSpace - innerRadius : kEdgeInset - innerRadius;
		const float bottom = innerRadius - kEdgeInset;

		const Placer placer{a_text, radius};
		Sizes sizes;
		for (const auto &nextSizes : SizesToTry(static_cast<float>(a_settings.itemDescriptionTitleTextSize), static_cast<float>(a_settings.itemDescriptionTextSize)))
		{
			sizes = nextSizes;
			if (placer.Place(a_description, sizes, top, bottom, false).fits)
			{
				break;
			}
		}

		Block block = placer.Place(a_description, sizes, top, bottom, true);
		for (int i = 0; block.fits && i < kCenteringTries; ++i)
		{
			const float centeredTop = (iconSpace - block.Height()) * 0.5f;
			if (centeredTop <= top)
			{
				break;
			}
			Block movedBlock = placer.Place(a_description, sizes, centeredTop, bottom, true);
			if (!movedBlock.fits)
			{
				break;
			}
			const float heightChange = std::abs(movedBlock.Height() - block.Height());
			block = std::move(movedBlock);
			if (heightChange < kCenteringTolerance)
			{
				break;
			}
		}

		layout.pieces = std::move(block.pieces);
		layout.iconTop = block.top - iconSpace;
		return layout;
	}

	static ItemDescriptionLayout ComputeStaticDescription(const Graphics::TextMeasure &a_text, const Core::ItemDescription &a_description, const Config::Settings &a_settings)
	{
		ItemDescriptionLayout layout;
		if (a_description.name.empty())
		{
			return layout;
		}

		const auto titleSize = static_cast<float>(a_settings.itemDescriptionTitleTextSize);
		const Placer titlePlacer{a_text, 0.0f, static_cast<float>(a_settings.itemDescriptionTitleWidth)};
		Block title = titlePlacer.PlaceTitle(a_description.name, titleSize, static_cast<float>(a_settings.itemDescriptionTitleY));

		const auto textSize = static_cast<float>(a_settings.itemDescriptionTextSize);
		const float extraTitleHeight = a_settings.itemDescriptionTextFollowsTitle ? title.Height() - titleSize : 0.0f;
		const float textTop = static_cast<float>(a_settings.itemDescriptionTextY) + extraTitleHeight;
		const Placer textPlacer{a_text, 0.0f, static_cast<float>(a_settings.itemDescriptionWidth)};
		Block text = textPlacer.PlaceDetails(a_description, textSize / kTextSize, {textSize, textSize * a_settings.itemDescriptionLineSpacing}, textTop);

		for (auto &piece : title.pieces)
		{
			piece.topLeft.x += static_cast<float>(a_settings.itemDescriptionTitleX);
			layout.pieces.push_back(std::move(piece));
		}
		for (auto &piece : text.pieces)
		{
			piece.topLeft.x += static_cast<float>(a_settings.itemDescriptionTextX);
			layout.pieces.push_back(std::move(piece));
		}
		return layout;
	}

	ItemDescriptionLayout ItemDescriptionLayout::PlaceItemDescription(const Graphics::TextMeasure &a_text, const Core::ItemDescription &a_description, const Config::Settings &a_settings, bool a_hasIcon)
	{
		if (!a_settings.showItemDescription)
		{
			return {};
		}
		if (a_settings.staticItemDescription)
		{
			return ComputeStaticDescription(a_text, a_description, a_settings);
		}
		return ComputeDynamicDescription(a_text, a_description, a_settings, a_hasIcon);
	}
}
