
cmake_minimum_required(VERSION 3.16)
project(jisho CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(TESS REQUIRED IMPORTED_TARGET tesseract lept)

add_executable(jisho 
  src/main.cpp 
  src/ocr.cpp 
  src/popup.cpp 
  src/dict.cpp 
  src/output.cpp
  src/preprocess.cpp
)

target_include_directories(jisho PRIVATE include)
target_link_libraries(jisho PRIVATE PkgConfig::TESS)

