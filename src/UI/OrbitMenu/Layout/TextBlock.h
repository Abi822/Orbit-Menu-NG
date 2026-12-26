#pragma once

#include "UI/OrbitMenu/Layout/ItemDescriptionLayout.h"
#include "UI/OrbitMenu/Layout/TextWrapping.h"

namespace Orbit::UI::OrbitMenu
{
	struct TextSizes
	{
		float title = 0.0f;
		float statScale = 1.0f;
		float text = 0.0f;
		float lineSpacing = 1.2f;
		static TextSizes Make(const Config::Settings &a_settings);
		TextSizes Scaled(float a_scale) const;
	};

	class TextBlock
	{
	public:
		TextBlock(const Graphics::TextMeasure &a_textMeasure, const TextArea &a_area) : _textMeasure(a_textMeasure), _area(a_area), _bottom(a_area.topCenter.y) {}
		void AddTitle(std::string_view a_title, float a_size);
		void AddDetails(const Core::ItemDescription &a_description, const TextSizes &a_sizes);
		const std::vector<TextPiece> &Pieces() const { return _pieces; }
		float Top() const { return _area.topCenter.y; }
		float Height() const { return _bottom - Top(); }
		bool Fits() const { return _fits; }

	private:
		void AddGap(float a_gap);
		void AddLines(const TextWrapping &a_text, TextRole a_role);
		void AddStats(std::span<const Core::ItemStat> a_stats, float a_size);
		void AddStatRow(std::span<const Core::ItemStat> a_row, float a_size);
		void AddPiece(const std::string &a_text, float a_size, ImVec2 a_topLeft, TextRole a_role);
		std::span<const Core::ItemStat> NextRow(std::span<const Core::ItemStat> a_stats, float a_size, float a_width) const;
		float RowWidth(std::span<const Core::ItemStat> a_row, float a_size) const;
		float StatWidth(const Core::ItemStat &a_stat, float a_size) const;
		Graphics::TextMeasure _textMeasure;
		TextArea _area;
		std::vector<TextPiece> _pieces;
		float _bottom;
		bool _fits = true;
	};
}
