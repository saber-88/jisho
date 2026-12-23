#pragma once
#include <cstdlib>
#include <string>
namespace jisho 
{

// Escape special XML/Pango characters so rofi doesn't break on '&', '<', or '>'
std::string escapePango(const std::string &text);

// Wraps plain text cleanly at word boundaries before escaping Pango
std::string wrapText(const std::string &text, size_t max_width,
                     int max_lines );

std::string formatForRofi(const std::string &wn_output, int max_per_pos);

}



