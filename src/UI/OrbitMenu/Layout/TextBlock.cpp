#include "UI/OrbitMenu/Layout/TextBlock.h"

namespace Orbit::UI::OrbitMenu
{
	constexpr float kTitleLineSpacing = 1.1f;
	constexpr std::size_t kMaxTitleLines = 2;
	constexpr float kMinTitleRatio = 0.7f;
	constexpr float kNormalTextSize = 17.0f;
	constexpr float kGap = 8.0f;
	constexpr float kStatSize = 20.0f;
	constexpr float kLabelRatio = 0.6f;
	constexpr float kLabelSpacingRatio = 0.2f;
	constexpr float kStatSpacingRatio = 0.7f;
	constexpr float kRowGapRatio = 0.25f;
	constexpr float kMinRowScale = 0.85f;

	TextSizes TextSizes::Make(const Config::Settings &a_settings)
	{
		const auto textSize = static_cast<float>(a_settings.itemDescriptionTextSize);
		return {.title = static_cast<float>(a_settings.itemDescriptionTitleTextSize), .statScale = textSize / kNormalTextSize, .text = textSize};
	}

	TextSizes TextSizes::Scaled(float a_scale) const
	{
		return {.title = title * a_scale, .statScale = statScale * a_scale, .text = text * a_scale, .lineSpacing = lineSpacing};
	}

	void TextBlock::AddTitle(std::string_view a_title, float a_size)
	{
		const float smallestSize = _area.insideBackground ? a_size * kMinTitleRatio : a_size;
		TextStyle style{.size = a_size, .lineSpacing = kTitleLineSpacing, .maxLines = kMaxTitleLines};
		TextWrapping title{_textMeasure, a_title, style, _area, _bottom};
		while (!title.Fits() && style.size - 1.0f >= smallestSize)
		{
			style.size -= 1.0f;
			title = TextWrapping{_textMeasure, a_title, style, _area, _bottom};
		}
		AddLines(title, TextRole::kTitle);
	}

	void TextBlock::AddDetails(const Core::ItemDescription &a_description, const TextSizes &a_sizes)
	{
		if (!a_description.stats.empty())
		{
			AddGap(kGap * a_sizes.statScale);
			AddStats(a_description.stats, kStatSize * a_sizes.statScale);
		}
		if (!a_description.text.empty())
		{
			AddGap(kGap * a_sizes.statScale);
			const TextStyle style{.size = a_sizes.text, .lineSpacing = a_sizes.lineSpacing};
			AddLines(TextWrapping{_textMeasure, a_description.text, style, _area, _bottom}, TextRole::kText);
		}
	}

	void TextBlock::AddGap(float a_gap)
	{
		if (!_pieces.empty())
		{
			_bottom += a_gap;
		}
	}

	void TextBlock::AddLines(const TextWrapping &a_text, TextRole a_role)
	{
		for (const auto &line : a_text.Lines())
		{
			AddPiece(line.text, a_text.Size(), {-line.width * 0.5f, line.top}, a_role);
			_bottom = line.top + a_text.Size();
		}
		_fits = _fits && a_text.Fits();
	}

	void TextBlock::AddStats(std::span<const Core::ItemStat> a_stats, float a_size)
	{
		std::vector<std::span<const Core::ItemStat>> rows;
		float scale = 1.0f;
		float top = _bottom;
		while (!a_stats.empty() && _area.HasRoom(top, a_size))
		{
			const float width = _area.WidthAt(top, a_size);
			const auto row = NextRow(a_stats, a_size, width);
			if (_area.insideBackground)
			{
				scale = std::min(scale, width / RowWidth(row, a_size));
			}
			rows.push_back(row);
			a_stats = a_stats.subspan(row.size());
			top += a_size + a_size * kRowGapRatio;
		}
		_fits = _fits && a_stats.empty();

		const float size = a_size * scale;
		for (std::size_t i = 0; i < rows.size(); ++i)
		{
			if (i > 0)
			{
				_bottom += size * kRowGapRatio;
			}
			AddStatRow(rows[i], size);
		}
	}

	void TextBlock::AddStatRow(std::span<const Core::ItemStat> a_row, float a_size)
	{
		const float labelSize = a_size * kLabelRatio;
		const float labelTop = _bottom + (a_size - labelSize) * 0.8f;
		float x = -RowWidth(a_row, a_size) * 0.5f;
		for (const auto &stat : a_row)
		{
			if (!stat.label.empty())
			{
				AddPiece(stat.label, labelSize, {x, labelTop}, TextRole::kLabel);
				x += _textMeasure.Width(labelSize, stat.label);
				x += a_size * kLabelSpacingRatio;
			}
			AddPiece(stat.value, a_size, {x, _bottom}, TextRole::kValue);
			x += _textMeasure.Width(a_size, stat.value);
			if (!stat.suffix.empty())
			{
				x += a_size * kLabelSpacingRatio;
				AddPiece(stat.suffix, labelSize, {x, labelTop}, TextRole::kLabel);
				x += _textMeasure.Width(labelSize, stat.suffix);
			}
			x += a_size * kStatSpacingRatio;
		}
		_bottom += a_size;
	}

	void TextBlock::AddPiece(const std::string &a_text, float a_size, ImVec2 a_topLeft, TextRole a_role)
	{
		a_topLeft.x += _area.topCenter.x;
		_pieces.push_back({.text = a_text, .size = a_size, .topLeft = a_topLeft, .role = a_role});
	}

	std::span<const Core::ItemStat> TextBlock::NextRow(std::span<const Core::ItemStat> a_stats, float a_size, float a_width) const
	{
		const float smallestScale = _area.insideBackground ? kMinRowScale : 1.0f;
		std::size_t statCount = 1;
		while (statCount < a_stats.size() && RowWidth(a_stats.first(statCount + 1), a_size) * smallestScale <= a_width)
		{
			++statCount;
		}
		return a_stats.first(statCount);
	}

	float TextBlock::RowWidth(std::span<const Core::ItemStat> a_row, float a_size) const
	{
		float width = a_size * kStatSpacingRatio * static_cast<float>(a_row.size() - 1);
		for (const auto &stat : a_row)
		{
			width += StatWidth(stat, a_size);
		}
		return width;
	}

	float TextBlock::StatWidth(const Core::ItemStat &a_stat, float a_size) const
	{
		const float labelSize = a_size * kLabelRatio;
		float width = _textMeasure.Width(a_size, a_stat.value);
		if (!a_stat.label.empty())
		{
			width += _textMeasure.Width(labelSize, a_stat.label) + a_size * kLabelSpacingRatio;
		}
		if (!a_stat.suffix.empty())
		{
			width += _textMeasure.Width(labelSize, a_stat.suffix) + a_size * kLabelSpacingRatio;
		}
		return width;
	}
}
