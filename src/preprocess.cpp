#include "preprocess.hpp"
#include "ocr.hpp"
#include"types.hpp"
#include <memory>
#include <iostream>


using PixPtr = std::unique_ptr<PIX, PixDeleter>;

PixPtr jisho::preprocess(std::vector<uint8_t>& png){
 
  PixPtr pixs(pixReadMem(png.data(), png.size()));
  if (!pixs) {
    std::cerr << "Leptonica pixReadMem failed";
    return nullptr;
  }

  // grayscale
  PixPtr gray_img(pixConvertTo8(pixs.get(), 0));
  if (!gray_img) {
    std::cerr << "Leptonica pixConvertTo8 failed";
    return nullptr;
  }


  // scaling image by 2
  PixPtr scaled(pixScaleGrayLI(gray_img.get(), 2.0f, 2.0f));
  if (!scaled) {
    std::cerr << "Leptonica pixScaleGrayLI failed";
    return nullptr;
  }


  // check if the image is dark mode or not
  l_float32 mean = 0.0f;
  pixGetAverageMasked(scaled.get(), nullptr, 0, 0, 1, L_MEAN_ABSVAL, &mean);

  if (mean < 127.0f) {
    // dark mode , we have to invert the image
    pixInvert(scaled.get(), scaled.get());
  }

  // now image binarization
  PixPtr bin(nullptr);
  Pix *bin_raw = nullptr;
  l_int32 width = pixGetWidth(scaled.get());
  l_int32 height = pixGetHeight(scaled.get());
  if (pixOtsuAdaptiveThreshold(scaled.get(), width, height, 0, 0, 0.0f, nullptr,
                               &bin_raw) != 0) {
    std::cerr << "Leptonica image binarization failed";
    pixDestroy(&bin_raw);
    return nullptr;
  } else {
    bin.reset(bin_raw);
  }
  return bin;
}


