#include "UI/OrbitMenu/Layout/TextWrapping.h"
#include <ranges>

namespace Orbit::UI::OrbitMenu
{
	constexpr int kEvenLineTries = 8;

	TextWrapping::TextWrapping(const Graphics::TextMeasure &a_textMeasure, std::string_view a_text, const TextStyle &a_style, const TextArea &a_area, float a_top) : _textMeasure(a_textMeasure), _style(a_style), _area(a_area), _top(a_top)
	{
		_spaceWidth = _textMeasure.Width(_style.size, " ");
		const float narrowestWidth = _area.NarrowestWidth(_style.size);
		for (const auto line : std::views::split(a_text, '\n'))
		{
			const auto words = _textMeasure.SplitWords(_style.size, {line.begin(), line.end()}, narrowestWidth);
			_words.insert(_words.end(), words.begin(), words.end());
		}
		Wrap(_area.width);
		if (_fits && _lines.size() > 1)
		{
			EvenOutLines();
		}
	}

	void TextWrapping::Wrap(float a_maxWidth)
	{
		std::span<const Graphics::Word> words = _words;
		float top = _top;
		bool hasRoom = _area.HasRoom(top, _style.size);
		_lines.clear();
		_fits = hasRoom || words.empty();
		while (hasRoom && !words.empty())
		{
			const float width = std::min(_area.WidthAt(top, _style.size), a_maxWidth);
			Line line = NextLine(words, width);
			line.top = top;
			words = words.subspan(line.wordCount);
			top += _style.size * _style.lineSpacing;
			hasRoom = _lines.size() + 1 < _style.maxLines && _area.HasRoom(top, _style.size);
			if (line.width > width || (!hasRoom && !words.empty()))
			{
				line.text = _textMeasure.Shorten(_style.size, line.text, width);
				line.width = _textMeasure.Width(_style.size, line.text);
				_fits = false;
			}
			_lines.push_back(std::move(line));
		}
	}

	void TextWrapping::EvenOutLines()
	{
		const std::size_t lineCount = _lines.size();
		float narrow = std::ranges::max_element(_words, {}, &Graphics::Word::width)->width;
		float wide = std::ranges::max_element(_lines, {}, &Line::width)->width;
		for (int i = 0; i < kEvenLineTries; ++i)
		{
			const float maxWidth = (narrow + wide) * 0.5f;
			Wrap(maxWidth);
			if (_fits && _lines.size() <= lineCount)
			{
				wide = maxWidth;
			}
			else
			{
				narrow = maxWidth;
			}
		}
		Wrap(wide);
	}

	TextWrapping::Line TextWrapping::NextLine(std::span<const Graphics::Word> a_words, float a_maxWidth) const
	{
		Line line{.text = std::string{a_words.front().text}, .width = a_words.front().width, .wordCount = 1};
		for (const auto &word : a_words.subspan(1))
		{
			const float longerWidth = line.width + (word.spaceBefore ? _spaceWidth : 0.0f) + word.width;
			if (word.startsLine || longerWidth > a_maxWidth)
			{
				break;
			}
			if (word.spaceBefore)
			{
				line.text += ' ';
			}
			line.text += word.text;
			line.width = longerWidth;
			++line.wordCount;
		}
		return line;
	}
}
