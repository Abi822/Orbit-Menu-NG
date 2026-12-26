#pragma once

#include "UI/Graphics/TextMeasure.h"
#include "UI/OrbitMenu/Layout/TextArea.h"
#include <span>

namespace Orbit::UI::OrbitMenu
{
	struct TextStyle
	{
		float size = 0.0f;
		float lineSpacing = 0.0f;
		std::size_t maxLines = SIZE_MAX;
	};

	class TextWrapping
	{
	public:
		struct Line
		{
			std::string text;
			float width = 0.0f;
			float top = 0.0f;
			std::size_t wordCount = 0;
		};

		TextWrapping(const Graphics::TextMeasure &a_textMeasure, std::string_view a_text, const TextStyle &a_style, const TextArea &a_area, float a_top);
		const std::vector<Line> &Lines() const { return _lines; }
		float Size() const { return _style.size; }
		bool Fits() const { return _fits; }

	private:
		void Wrap(float a_maxWidth);
		void EvenOutLines();
		Line NextLine(std::span<const Graphics::Word> a_words, float a_maxWidth) const;
		Graphics::TextMeasure _textMeasure;
		TextStyle _style;
		TextArea _area;
		float _top;
		float _spaceWidth = 0.0f;
		std::vector<Graphics::Word> _words;
		std::vector<Line> _lines;
		bool _fits = true;
	};
}
