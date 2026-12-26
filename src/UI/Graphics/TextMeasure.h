#pragma once

#include <imgui.h>

namespace Orbit::UI::Graphics
{
	struct Word
	{
		std::string_view text;
		float width = 0.0f;
		bool startsLine = false;
		bool spaceBefore = false;
	};

	class TextMeasure
	{
	public:
		explicit TextMeasure(ImFont &a_font) : _font(&a_font) {}
		float Width(float a_size, std::string_view a_text) const;
		std::vector<Word> SplitWords(float a_size, std::string_view a_text, float a_maxWidth) const;
		std::vector<std::string> Wrap(float a_size, std::string_view a_text, float a_maxWidth, std::size_t a_maxLines) const;
		std::string Shorten(float a_size, std::string a_line, float a_maxWidth) const;

	private:
		std::vector<Word> SplitLongWord(float a_size, std::string_view a_word) const;
		ImFont *_font;
	};
}
