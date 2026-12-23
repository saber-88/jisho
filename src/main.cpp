
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "dict.hpp"
#include "ocr.hpp"
#include "output.hpp"
#include "popup.hpp"
#include "preprocess.hpp"

using PixPtr = std::unique_ptr<PIX, PixDeleter>;

int main([[maybe_unused]] int argc, [[maybe_unused]] char *argv[]) {

  // step 1 : get the bytes of img from stdin
  std::vector<uint8_t> chunk(4 * 1024);
  std::vector<uint8_t> png;

  while (true) {
    std::cin.read(reinterpret_cast<char *>(chunk.data()), chunk.size());
    auto bytes_read = std::cin.gcount();
    png.insert(png.end(), chunk.begin(), chunk.begin() + bytes_read);
    if (!std::cin.good() || bytes_read < 1) {
      break;
    }
  }

  if (std::cin.bad()) {
    // report error
    std::cerr << "Bad input\n";
    return EXIT_FAILURE;
  }
  if (png.empty()) {
    // failed read ( failed slurp )
    std::cerr << "No input\n";
    return EXIT_FAILURE;
  }

  // step 2 : image preprocessing with leptonica
  PixPtr bin = jisho::preprocess(png);
  if (bin == nullptr) {
    return EXIT_FAILURE;
  }

  // step 3 : passing image to tesseract for text recognition
  auto clean_word = jisho::ocr(bin.get());
  if (!clean_word) {
    return EXIT_FAILURE;
  }

  // step 4 : using wordnet for dictionary lookup
  std::string output = jisho::lookup(*clean_word);
  if (output.empty()) {
    jisho::popup(*clean_word, "No definition found.");
    return EXIT_SUCCESS;
  }
  // step 5 : formatting the output
  std::string formatted_output = jisho::formatForRofi(output,3);

  // Step 6: rofi popup (2 lines per row, null-separated items)
  jisho::popup(*clean_word, formatted_output);

  return 0;
}
