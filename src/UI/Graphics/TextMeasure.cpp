#include "UI/Graphics/TextMeasure.h"
#include <cfloat>
#include <linebreak.h>

namespace Orbit::UI::Graphics
{
	constexpr auto kDots = "...";
	constexpr auto kLineBreakRules = "-strict";
	constexpr std::string_view kSpaces = " \t\r";

	float TextMeasure::Width(float a_size, std::string_view a_text) const
	{
		if (a_text.empty())
		{
			return 0.0f;
		}
		return _font->CalcTextSizeA(a_size, FLT_MAX, 0.0f, a_text.data(), a_text.data() + a_text.size()).x;
	}

	std::vector<Word> TextMeasure::SplitWords(float a_size, std::string_view a_text, float a_maxWidth) const
	{
		std::vector<Word> words;
		auto start = a_text.find_first_not_of(kSpaces);
		while (start != std::string_view::npos)
		{
			const auto end = a_text.find_first_of(kSpaces, start);
			const auto word = a_text.substr(start, end - start);
			const float width = Width(a_size, word);
			if (width > a_maxWidth)
			{
				const auto pieces = SplitLongWord(a_size, word);
				words.insert(words.end(), pieces.begin(), pieces.end());
			}
			else
			{
				words.push_back({.text = word, .width = width, .spaceBefore = true});
			}
			start = a_text.find_first_not_of(kSpaces, end);
		}
		if (!words.empty())
		{
			words.front().startsLine = true;
		}
		return words;
	}

	std::vector<std::string> TextMeasure::Wrap(float a_size, std::string_view a_text, float a_maxWidth, std::size_t a_maxLines) const
	{
		std::vector<std::string> lines;
		for (const auto &word : SplitWords(a_size, a_text, a_maxWidth))
		{
			if (lines.empty())
			{
				lines.push_back(std::string{word.text});
				continue;
			}
			std::string longerLine = lines.back();
			if (word.spaceBefore)
			{
				longerLine += ' ';
			}
			longerLine += word.text;
			if (Width(a_size, longerLine) > a_maxWidth && lines.size() < a_maxLines)
			{
				lines.push_back(std::string{word.text});
			}
			else
			{
				lines.back() = std::move(longerLine);
			}
		}
		if (!lines.empty() && Width(a_size, lines.back()) > a_maxWidth)
		{
			lines.back() = Shorten(a_size, lines.back(), a_maxWidth);
		}
		return lines;
	}

	std::string TextMeasure::Shorten(float a_size, std::string a_line, float a_maxWidth) const
	{
		const char *cutAt = nullptr;
		_font->CalcTextSizeA(a_size, a_maxWidth - Width(a_size, kDots), 0.0f, a_line.data(), a_line.data() + a_line.size(), &cutAt);
		a_line.resize(static_cast<std::size_t>(cutAt - a_line.data()));
		while (!a_line.empty() && a_line.back() == ' ')
		{
			a_line.pop_back();
		}
		return a_line + kDots;
	}

	std::vector<Word> TextMeasure::SplitLongWord(float a_size, std::string_view a_word) const
	{
		std::vector<char> lineBreaks(a_word.size());
		set_linebreaks_utf8(reinterpret_cast<const utf8_t *>(a_word.data()), a_word.size(), kLineBreakRules, lineBreaks.data());
		std::vector<Word> pieces;
		std::size_t start = 0;
		for (std::size_t end = 1; end <= a_word.size(); ++end)
		{
			if (end == a_word.size() || lineBreaks[end - 1] == LINEBREAK_ALLOWBREAK)
			{
				const auto piece = a_word.substr(start, end - start);
				pieces.push_back({.text = piece, .width = Width(a_size, piece), .spaceBefore = start == 0});
				start = end;
			}
		}
		return pieces;
	}
}
