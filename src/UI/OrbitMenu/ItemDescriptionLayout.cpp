#include "UI/OrbitMenu/ItemDescriptionLayout.h"
#include "UI/OrbitMenu/Layout.h"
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

	struct Block
	{
		std::vector<ItemDescriptionLayout::TextPiece> pieces;
		float y = 0.0f;
		float bottom = 0.0f;
		bool even = false;
		bool fits = true;

		void Gap(float a_gap)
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

	struct Lines
	{
		std::vector<std::string> text;
		std::vector<float> widths;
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

	class Placer
	{
	public:
		Placer(const Graphics::TextMeasure &a_text, float a_radius, float a_fixedWidth = 0.0f) : _text(a_text), _radius(a_radius), _fixedWidth(a_fixedWidth) {}

		Block Place(const Core::ItemDescription &a_description, const Sizes &a_sizes, float a_top, float a_bottom, bool a_even) const
		{
			Block block{.y = a_top, .bottom = a_bottom, .even = a_even};
			const float gap = kGap * a_sizes.headerScale;
			AddName(block, a_description.name, a_sizes.title);
			if (!a_description.footer.empty())
			{
				block.Gap(gap);
				AddStats(block, a_description.footer, kValueSize * a_sizes.headerScale);
			}
			if (!a_description.text.empty())
			{
				block.Gap(gap);
				AddLines(block, a_description.text, a_sizes.text, a_sizes.text * kTextLineHeight, kNoLineLimit, ItemDescriptionLayout::TextRole::kText);
			}
			return block;
		}

		Block PlaceTitle(std::string_view a_name, float a_size, float a_top) const
		{
			Block block{.y = a_top, .bottom = FLT_MAX, .even = true};
			AddLines(block, a_name, a_size, a_size * kNameLineHeight, kNameLines, ItemDescriptionLayout::TextRole::kName);
			return block;
		}

		Block PlaceText(const Core::ItemDescription &a_description, float a_headerScale, float a_textSize, float a_lineSpacing, float a_top) const
		{
			Block block{.y = a_top, .bottom = FLT_MAX, .even = true};
			if (!a_description.footer.empty())
			{
				AddStats(block, a_description.footer, kValueSize * a_headerScale);
			}
			if (!a_description.text.empty())
			{
				block.Gap(kGap * a_headerScale);
				AddLines(block, a_description.text, a_textSize, a_textSize * a_lineSpacing, kNoLineLimit, ItemDescriptionLayout::TextRole::kText);
			}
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

		Lines Wrap(const Words &a_words, float a_size, float a_lineHeight, std::size_t a_maxLines, const Block &a_block, float a_maxWidth) const
		{
			Lines lines;
			const auto &words = a_words.text;
			std::size_t next = 0;
			float top = a_block.y;
			while (next < words.size())
			{
				if (top + a_size > a_block.bottom)
				{
					lines.fits = false;
					break;
				}
				const float width = std::min(LineWidth(top, a_size), a_maxWidth);
				const bool last = lines.text.size() + 1 == a_maxLines || top + a_lineHeight + a_size > a_block.bottom;
				std::string text{words[next].text};
				float textWidth = words[next].width;
				for (++next; next < words.size() && !words[next].text.empty(); ++next)
				{
					const float longerWidth = textWidth + (words[next].spaceBefore ? a_words.space : 0.0f) + words[next].width;
					if (longerWidth > width)
					{
						break;
					}
					if (words[next].spaceBefore)
					{
						text += ' ';
					}
					text += words[next].text;
					textWidth = longerWidth;
				}
				if (next < words.size() && words[next].text.empty())
				{
					++next;
				}
				if ((last && next < words.size()) || textWidth > width)
				{
					_text.Shorten(a_size, text, width);
					textWidth = _text.Width(a_size, text);
					lines.fits = false;
				}
				lines.text.push_back(std::move(text));
				lines.widths.push_back(textWidth);
				if (last)
				{
					break;
				}
				top += a_lineHeight;
			}
			return lines;
		}

		Lines WrapEvenly(const Words &a_words, float a_size, float a_lineHeight, std::size_t a_maxLines, const Block &a_block) const
		{
			Lines lines = Wrap(a_words, a_size, a_lineHeight, a_maxLines, a_block, FLT_MAX);
			if (!lines.fits || lines.text.size() < 2)
			{
				return lines;
			}
			float narrow = std::ranges::max(a_words.text, {}, &Graphics::Word::width).width;
			float wide = std::ranges::max(lines.widths);
			for (int i = 0; i < kEvenLineTries; ++i)
			{
				const float maxWidth = (narrow + wide) * 0.5f;
				Lines narrowerLines = Wrap(a_words, a_size, a_lineHeight, a_maxLines, a_block, maxWidth);
				if (narrowerLines.fits && narrowerLines.text.size() <= lines.text.size())
				{
					wide = maxWidth;
					lines = std::move(narrowerLines);
				}
				else
				{
					narrow = maxWidth;
				}
			}
			return lines;
		}

		bool AddLines(Block &a_block, std::string_view a_text, float a_size, float a_lineHeight, std::size_t a_maxLines, ItemDescriptionLayout::TextRole a_role) const
		{
			const Words words = Measure(a_size, a_text, LineWidth(a_block.bottom - a_size, a_size));
			const Lines lines = a_block.even ? WrapEvenly(words, a_size, a_lineHeight, a_maxLines, a_block)
											 : Wrap(words, a_size, a_lineHeight, a_maxLines, a_block, FLT_MAX);
			float top = a_block.y;
			for (std::size_t i = 0; i < lines.text.size(); ++i)
			{
				a_block.pieces.push_back({lines.text[i], a_size, {-lines.widths[i] * 0.5f, top}, a_role});
				a_block.y = top + a_size;
				top += a_lineHeight;
			}
			a_block.fits = a_block.fits && lines.fits;
			return lines.fits;
		}

		void AddName(Block &a_block, std::string_view a_name, float a_size) const
		{
			const float smallest = a_size * kMinNameRatio;
			for (float size = a_size;; size -= 1.0f)
			{
				Block nameBlock = a_block;
				if (AddLines(nameBlock, a_name, size, size * kNameLineHeight, kNameLines, ItemDescriptionLayout::TextRole::kName) || size - 1.0f < smallest)
				{
					a_block = std::move(nameBlock);
					return;
				}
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

		void AddStats(Block &a_block, const std::vector<Core::ItemStat> &a_stats, float a_size) const
		{
			const std::span<const Core::ItemStat> stats{a_stats};
			const float rowGap = a_size * kStatRowGapRatio;

			std::vector<std::span<const Core::ItemStat>> rows;
			float scale = 1.0f;
			float top = a_block.y;
			for (std::size_t next = 0; next < stats.size(); top += a_size + rowGap)
			{
				const float availableWidth = LineWidth(top, a_size);
				const float rowScale = _fixedWidth > 0.0f ? 1.0f : kMinRowScale;
				std::size_t count = 1;
				while (next + count < stats.size() && RowWidth(stats.subspan(next, count + 1), a_size) * rowScale <= availableWidth)
				{
					++count;
				}
				rows.push_back(stats.subspan(next, count));
				if (_fixedWidth <= 0.0f)
				{
					scale = std::min(scale, availableWidth / RowWidth(rows.back(), a_size));
				}
				next += count;
			}

			const float size = a_size * scale;
			const float labelSize = size * kLabelRatio;
			for (std::size_t i = 0; i < rows.size(); ++i)
			{
				if (i > 0)
				{
					a_block.y += rowGap * scale;
				}
				const float rowTop = a_block.y;
				if (rowTop + size > a_block.bottom)
				{
					a_block.fits = false;
					return;
				}
				const float labelTop = rowTop + (size - labelSize) * 0.8f;
				float x = -RowWidth(rows[i], size) * 0.5f;
				const auto add = [&](const std::string &a_text, float a_textSize, float a_y, ItemDescriptionLayout::TextRole a_role)
				{
					a_block.pieces.push_back({a_text, a_textSize, {x, a_y}, a_role});
					x += _text.Width(a_textSize, a_text);
				};
				for (const auto &stat : rows[i])
				{
					if (!stat.label.empty())
					{
						add(stat.label, labelSize, labelTop, ItemDescriptionLayout::TextRole::kLabel);
						x += size * kLabelSpacingRatio;
					}
					add(stat.value, size, rowTop, ItemDescriptionLayout::TextRole::kValue);
					if (!stat.suffix.empty())
					{
						x += size * kLabelSpacingRatio;
						add(stat.suffix, labelSize, labelTop, ItemDescriptionLayout::TextRole::kLabel);
					}
					x += size * kStatSpacingRatio;
				}
				a_block.y = rowTop + size;
			}
		}

		Graphics::TextMeasure _text;
		float _radius;
		float _fixedWidth;
	};

	ItemDescriptionLayout ItemDescriptionLayout::ComputeDynamicDescription(const Graphics::TextMeasure &a_text, const Core::ItemDescription &a_description, float a_titleSize, float a_textSize, float a_iconSize, float a_itemDescriptionBackgroundRadius)
	{
		ItemDescriptionLayout layout;
		layout.iconTop = -a_iconSize * 0.5f;
		if (a_description.name.empty())
		{
			return layout;
		}

		const bool hasIcon = a_iconSize > 0.0f;
		const float innerRadius = Layout::InnerRadius(a_itemDescriptionBackgroundRadius);
		const float iconSpace = hasIcon ? a_iconSize + kIconGap : 0.0f;
		const float top = hasIcon ? kIconInset + iconSpace - innerRadius : kEdgeInset - innerRadius;
		const float bottom = innerRadius - kEdgeInset;

		const float headerScale = a_textSize / kTextSize;
		const float smallestText = std::min(a_textSize, kMinTextSize);
		std::vector<Sizes> sizesToTry;
		for (float size = a_textSize; size > smallestText; size -= 1.0f)
		{
			sizesToTry.push_back({a_titleSize, headerScale, size});
		}
		sizesToTry.push_back({a_titleSize, headerScale, smallestText});
		for (const float scale : kSmallerHeaders)
		{
			sizesToTry.push_back({a_titleSize * scale, headerScale * scale, smallestText * scale});
		}

		const Placer placer{a_text, a_itemDescriptionBackgroundRadius};
		Sizes sizes;
		for (const auto &nextSizes : sizesToTry)
		{
			sizes = nextSizes;
			if (placer.Place(a_description, sizes, top, bottom, false).fits)
			{
				break;
			}
		}

		float blockTop = top;
		Block block = placer.Place(a_description, sizes, top, bottom, true);
		float height = block.y - top;
		for (int i = 0; block.fits && i < kCenteringTries; ++i)
		{
			const float centeredTop = (iconSpace - height) * 0.5f;
			if (centeredTop <= top)
			{
				break;
			}
			Block movedBlock = placer.Place(a_description, sizes, centeredTop, bottom, true);
			if (!movedBlock.fits)
			{
				break;
			}
			const float movedHeight = movedBlock.y - centeredTop;
			blockTop = centeredTop;
			block = std::move(movedBlock);
			if (std::abs(movedHeight - height) < kCenteringTolerance)
			{
				break;
			}
			height = movedHeight;
		}

		layout.pieces = std::move(block.pieces);
		layout.iconTop = blockTop - iconSpace;
		return layout;
	}

	ItemDescriptionLayout ItemDescriptionLayout::ComputeStaticDescription(const Graphics::TextMeasure &a_text, const Core::ItemDescription &a_description, const Config::Settings &a_settings)
	{
		ItemDescriptionLayout layout;
		if (a_description.name.empty())
		{
			return layout;
		}

		const float titleSize = static_cast<float>(a_settings.itemDescriptionTitleTextSize);
		const float titleTop = static_cast<float>(a_settings.itemDescriptionTitleY);
		const float textSize = static_cast<float>(a_settings.itemDescriptionTextSize);
		const float headerScale = textSize / kTextSize;
		const Placer titlePlacer{a_text, 0.0f, static_cast<float>(a_settings.itemDescriptionTitleWidth)};
		const Placer textPlacer{a_text, 0.0f, static_cast<float>(a_settings.itemDescriptionWidth)};
		Block title = titlePlacer.PlaceTitle(a_description.name, titleSize, titleTop);
		const float extraTitleHeight = a_settings.itemDescriptionTextFollowsTitle ? title.y - titleTop - titleSize : 0.0f;
		Block text = textPlacer.PlaceText(a_description, headerScale, textSize, a_settings.itemDescriptionLineSpacing, static_cast<float>(a_settings.itemDescriptionTextY) + extraTitleHeight);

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
}
