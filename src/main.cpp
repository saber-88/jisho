
#include <cstdint>
#include <iostream>
#include <vector>

int  main ([[maybe_unused]] int argc, [[maybe_unused]] char *argv[]) {
  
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
  }
  if(png.empty()){
    // failed read ( failed slurp )
    std::cerr << "No input\n"; 
  }

  return 0;
}
