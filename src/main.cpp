
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <leptonica/environ.h>
#include <leptonica/pix.h>
#include <memory>
#include <tesseract/publictypes.h>
#include <vector>
#include <leptonica/allheaders.h>
#include <tesseract/baseapi.h>

struct PixDeleter {
  void operator()(Pix *ptr) const noexcept{
    pixDestroy(&ptr);
  } 
};

using PixPtr = std::unique_ptr<PIX,PixDeleter>;

int  main ([[maybe_unused]] int argc, [[maybe_unused]] char *argv[]) {
 
  // step 1 : get the bytes of img from stdin
  std::vector<uint8_t> chunk(4 * 1024);
  std::vector<uint8_t> png;

  while (true) {
    std::cin.read(reinterpret_cast<char *>(chunk.data()),chunk.size());
    auto bytes_read = std::cin.gcount();
    png.insert(png.end(),chunk.begin(),chunk.begin() + bytes_read);
    if (!std::cin.good() || bytes_read < 1) {
      break;
    }
  }

  if (std::cin.bad()) {
    // report error
    std::cerr << "Bad input\n"; 
    return EXIT_FAILURE;
  }
  if(png.empty()){
    // failed read ( failed slurp )
    std::cerr << "No input\n"; 
    return EXIT_FAILURE;
  }

  
  
  // step 2 : image preprocessing with leptonica
  PixPtr pixs(pixReadMem(png.data(),png.size()));
  if (!pixs) {
   std::cerr << "Leptonica pixReadMem failed";
   return EXIT_FAILURE;
  }

  // grayscale
  PixPtr gray_img(pixConvertTo8(pixs.get(), 0));
  if (!gray_img) {
   std::cerr << "Leptonica pixConvertTo8 failed";
   return EXIT_FAILURE;
  }

  pixWrite("/tmp/gray.png", gray_img.get(), IFF_PNG);
  
  // scaling image by 2
  PixPtr scaled(pixScaleGrayLI(gray_img.get(), 2.0f, 2.0f));
  if (!scaled) {
   std::cerr << "Leptonica pixScaleGrayLI failed";
   return EXIT_FAILURE;
  }

  pixWrite("/tmp/scaled.png", scaled.get(), IFF_PNG);
  
  // check if the image is dark mode or not
  l_float32 mean = 0.0f;
  pixGetAverageMasked(scaled.get(), nullptr, 0, 0, 1, L_MEAN_ABSVAL, &mean);
  
  if(mean < 127.0f){
    // dark mode , we have to invert the image
    pixInvert(scaled.get(), scaled.get());
  }
  
  // now image binarization
  PixPtr bin(nullptr);
  Pix *bin_raw = nullptr;
  l_int32 width = pixGetWidth(scaled.get());
  l_int32 height = pixGetHeight(scaled.get());
  if(pixOtsuAdaptiveThreshold(scaled.get(),width,height,0,0,0.0f,nullptr,&bin_raw) != 0){
    std::cerr << "Leptonica image binarization failed";
    pixDestroy(&bin_raw);
    return EXIT_FAILURE;
  }
  else {
    bin.reset(bin_raw);
  }
  pixWrite("/tmp/bin.png", bin.get(), IFF_PNG);


  // step 3 : passing image to tesseract for text recognition
  tesseract::TessBaseAPI api;
  if (api.Init(nullptr, "eng", tesseract::OEM_LSTM_ONLY) != 0) {
    std::cerr << "Tesseract Init failed";
    return EXIT_FAILURE;
  }

  // setting tesseract for single word
  api.SetPageSegMode(tesseract::PSM_SINGLE_WORD);
  api.SetImage(bin.get());
  api.SetSourceResolution(300);

  // final result
  std::unique_ptr<char []> word(api.GetUTF8Text());
  if (word == nullptr) {
    std::cerr << "Tesseract word recognition failed";
    return EXIT_FAILURE;
    
  }
  else{
    int i = 0;

    while(word[i]){
      if(word[i] == '\n'){
        word[i] = '\0';
        break;
      }
      i++;
    }
    std::cout << "Res : " << word.get() ;
  }

  return 0;
}
