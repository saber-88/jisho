cmake_minimum_required(VERSION 3.16)
project(jisho CXX)
set(CMAKE_CXX_STANDARD 23)

find_package(PkgConfig REQUIRED)
pkg_check_modules(TESS REQUIRED tesseract lept)
find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(jisho 
  src/main.cpp 
  src/ocr.cpp 
  src/pick.cpp 
  src/dict.cpp 
  src/output.cpp
)
target_include_directories(jisho PRIVATE ${TESS_INCLUDE_DIRS})
target_link_libraries(jisho PRIVATE ${TESS_LIBRARIES} CURL::libcurl nlohmann_json::nlohmann_json)
