
#include "popup.hpp"
#include <cstdio>
#include <cstdlib>
#include <string>

int jisho::popup(const std::string &word, std::string formatted_output) {
  std::string r_cmd =
      "rofi -dmenu -markup-rows -i -no-custom -sep '\\0' -eh 2 "
      "-p '📖  " +
      word +
      "' "
      "-theme-str '"
      "window { width: 85%; border-radius: 12px; padding: 16px; } "
      "mainbox { spacing: 12px; } "
      "inputbar { children: [ \"prompt\" ]; border-radius: 8px; padding: 8px 12px; } "
      "listview { lines: 6; dynamic: true; spacing: 8px; scrollbar: false; } "
      "element { padding: 8px 12px; border-radius: 8px; } "
      "element-text { vertical-align: 0.0; }"
      "' > /dev/null";

  FILE *rofi_pipe = popen(r_cmd.c_str(), "w");
  if (rofi_pipe) {
    fwrite(formatted_output.data(), 1, formatted_output.size(), rofi_pipe);
    pclose(rofi_pipe);
  }
  return EXIT_SUCCESS;
}

