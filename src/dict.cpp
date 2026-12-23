#include "dict.hpp"
#include <string>

std::string jisho::lookup(const std::string &word){
   
  std::string cmd = "wn " + word + " -over";
  FILE *fp = popen(cmd.c_str(), "r");

  char buf[256];
  std::string output = "";
  while (fgets(buf, sizeof(buf), fp)) {
    output += buf;
  }

  pclose(fp);


  return output;
}
