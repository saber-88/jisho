#pragma once

#include "ocr.hpp"
#include <cstdint>
#include <leptonica/allheaders.h>
#include <leptonica/environ.h>
#include <leptonica/pix.h>
#include <vector>

namespace jisho 
{
   PixPtr preprocess(std::vector<uint8_t> &png);
}
