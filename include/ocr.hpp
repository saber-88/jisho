#pragma once 
#include <memory>
#include <optional>
#include <string>
#include "types.hpp"

using PixPtr = std::unique_ptr<PIX, PixDeleter>;
namespace jisho 
{
  std::optional<std::string> ocr(Pix* bin);
}


