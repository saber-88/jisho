#pragma once
#include <leptonica/allheaders.h>

struct PixDeleter {
  void operator()(Pix *ptr) const noexcept { pixDestroy(&ptr); }
};


