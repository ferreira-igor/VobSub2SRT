#include "langcodes.h++"
#include "srt.h++"

#include <climits>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

int main(int argc, char **argv) {
  if(argc != 2) {
    std::cerr << "Expected an output path or --full\n";
    return 1;
  }

  std::vector<sub_text_t> subs = {
    {90000, UINT_MAX, "First"},
    {270000, 360000, "Second"}
  };
  if(std::strcmp(argv[1], "--full") == 0) {
    for(bool unbuffered : {false, true}) {
      FILE *output = std::fopen("/dev/full", "w");
      if(!output) {
        std::perror("opening /dev/full");
        return 1;
      }
      if(unbuffered && std::setvbuf(output, nullptr, _IONBF, 0) != 0) {
        std::cerr << "Could not disable output buffering\n";
        std::fclose(output);
        return 1;
      }
      if(write_srt(output, subs) == 0) {
        std::cerr << "Failed output reported success\n";
        return 1;
      }
    }
    return 0;
  }

  char const *english = iso639_1_to_639_3("en");
  char const *portuguese = iso639_1_to_639_3("pt");
  if(!english || std::strcmp(english, "eng") != 0 ||
     !portuguese || std::strcmp(portuguese, "por") != 0 ||
     iso639_1_to_639_3("xx") || iso639_1_to_639_3("zz") ||
     iso639_1_to_639_3("") || iso639_1_to_639_3("english")) {
    std::cerr << "Incorrect language-code lookup\n";
    return 1;
  }

  FILE *output = std::fopen(argv[1], "w");
  if(!output) {
    std::perror("opening test output");
    return 1;
  }
  int error = write_srt(output, subs);
  if(error) {
    std::cerr << "Could not write test output: " << std::strerror(error) << '\n';
    std::remove(argv[1]);
    return 1;
  }
  std::ifstream input(argv[1]);
  if(!input) {
    std::cerr << "Could not read test output\n";
    std::remove(argv[1]);
    return 1;
  }
  std::string result((std::istreambuf_iterator<char>(input)),
                     std::istreambuf_iterator<char>());
  input.close();
  if(std::remove(argv[1]) != 0) {
    std::perror("removing test output");
    return 1;
  }
  if(result != "1\n00:00:01,000 --> 00:00:03,000\nFirst\n\n"
               "2\n00:00:03,000 --> 00:00:04,000\nSecond\n\n") {
    std::cerr << "Unexpected SRT output\n";
    return 1;
  }
  return 0;
}
