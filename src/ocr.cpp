#include "ocr.hpp"

#include <iostream>
#include <optional>
#include <string>
#include <tesseract/baseapi.h>

using namespace jisho;

std::optional<std::string> jisho::ocr(Pix* bin) {

  // step 3 : passing image to tesseract for text recognition
  tesseract::TessBaseAPI ocr;
  if (ocr.Init(nullptr, "eng", tesseract::OEM_LSTM_ONLY) != 0) {
    std::cerr << "Tesseract Init failed";
    return std::nullopt;
  }

  // setting tesseract for single word
  ocr.SetPageSegMode(tesseract::PSM_SINGLE_WORD);
  ocr.SetImage(bin);
  ocr.SetSourceResolution(300);

  // final result
  std::string clean_word = "";
  std::unique_ptr<char[]> word(ocr.GetUTF8Text());
  if (word == nullptr) {
    std::cerr << "Tesseract word recognition failed";
    return std::nullopt;

  } else {
    std::string w(word.get());
    for (char c : w) {
      if (c >= 'A' && c <= 'Z') {
        // uppercase alphabet
        char ch = c + 32;
        clean_word.push_back(ch);
      } else if ((c >= 'a' && c <= 'z') || c == '-') {
        // lowercase alphabet and hyphen
        clean_word.push_back(c);
      }
    }
    // cleaning prefix and suffix hyphens
    while (!clean_word.empty() && clean_word.front() == '-') {
      clean_word.erase(0, 1);
    }
    while (!clean_word.empty() && clean_word.back() == '-') {
      clean_word.pop_back();
    }

    if (clean_word.empty()) {
      std::cerr << "No valid word recognized.";
      return std::nullopt;
    }
  }
  return clean_word;
}
