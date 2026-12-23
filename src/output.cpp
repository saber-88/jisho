
/*
 *
 * DISCLAIMER : ALL THE FORMATTING AND OUTPUT CODE IS AI GENERATED
 * BECAUSE IT IS TEDIOUS WORK TO FORMAT THE OUTPUT OF WORDNET CLI 
 * AND MAKE IT LOOK BETTER. 
 *
*/

#include "output.hpp"
#include <sstream>

// Escape special XML/Pango characters so rofi doesn't break on '&', '<', or '>'
std::string jisho::escapePango(const std::string &text) {
  std::string out;
  out.reserve(text.size());
  for (char c : text) {
    switch (c) {
    case '&':
      out += "&amp;";
      break;
    case '<':
      out += "&lt;";
      break;
    case '>':
      out += "&gt;";
      break;
    default:
      out += c;
      break;
    }
  }
  return out;
}

// Wraps plain text cleanly at word boundaries before escaping Pango
std::string jisho::wrapText(const std::string &text, size_t max_width = 55,
                     int max_lines = 2) {
  std::istringstream words(text);
  std::string word, result, current_line;
  int line_count = 1;

  while (words >> word) {
    if (current_line.empty()) {
      current_line = word;
    } else if (current_line.size() + 1 + word.size() <= max_width) {
      current_line += " " + word;
    } else {
      if (line_count >= max_lines) {
        current_line += "...";
        break;
      }
      result += current_line + "\n";
      current_line = word;
      line_count++;
    }
  }
  result += current_line;
  return result;
}

std::string jisho::formatForRofi(const std::string &wn_output, int max_per_pos = 3) {
  std::istringstream iss(wn_output);
  std::string line, current_pos;
  std::ostringstream rofi_rows;
  int pos_count = 0;

  while (std::getline(iss, line)) {
    if (line.empty())
      continue;

    if (line.rfind("Overview of ", 0) == 0) {
      std::istringstream header(line);
      std::string skip1, skip2;
      header >> skip1 >> skip2 >> current_pos;
      pos_count = 0;
      continue;
    }

    if (pos_count >= max_per_pos)
      continue;

    if (isdigit(static_cast<unsigned char>(line[0]))) {
      size_t dash_pos = line.find(" -- (");
      if (dash_pos == std::string::npos)
        continue;

      std::string gloss = line.substr(dash_pos + 5);
      if (!gloss.empty() && gloss.back() == ')')
        gloss.pop_back();

      size_t ex_pos = gloss.find("; \"");
      std::string def =
          (ex_pos != std::string::npos) ? gloss.substr(0, ex_pos) : gloss;

      // Wrap to max 85 chars per line, max 2 lines per row
      std::string wrapped_def = jisho::wrapText(def, 115, 2);

      rofi_rows << "<span weight='bold' color='#89b4fa'>["
                << jisho::escapePango(current_pos) << "]</span> "
                << jisho::escapePango(wrapped_def)
                << '\0'; // Null separator keeps '\n' inside one row!
      pos_count++;
    }
  }

  std::string result = rofi_rows.str();
  return result.empty() ? "<span color='#f38ba8'>No definition found.</span>"
                        : result;
}


