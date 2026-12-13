#pragma once

#include <imgui.h>

namespace Orbit::UI::Graphics
{
	struct Word
	{
		std::string_view text;
		float width = 0.0f;
		bool spaceBefore = false;
	};

	class TextMeasure
	{
	public:
		explicit TextMeasure(ImFont &a_font) : _font(&a_font) {}
		float Width(float a_size, std::string_view a_text) const;
		std::vector<Word> SplitWords(float a_size, std::string_view a_text, float a_maxWidth) const;
		std::vector<std::string> Wrap(float a_size, std::string_view a_text, float a_maxWidth, std::size_t a_maxLines) const;
		void Shorten(float a_size, std::string &a_line, float a_maxWidth) const;

	private:
		void SplitLongWord(float a_size, std::string_view a_word, std::vector<Word> &a_words) const;
		ImFont *_font;
	};
}
