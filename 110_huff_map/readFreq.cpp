#include "readFreq.h"

#include <stdio.h>

#include <cstdlib>
#include <fstream>
using namespace std;

void printSym(std::ostream& s, unsigned sym) {
  if (sym > 256) {
    s << "INV";
  } else if (sym == 256) {
    s << "EOF";
  } else if (isprint(sym)) {
    char c = sym;
    s << "'" << c << "'";
  } else {
    std::streamsize w = s.width(3);
    s << std::hex << sym << std::dec;
    s.width(w);
  }
}

uint64_t* readFrequencies(const char* filename) {
  // WRITE ME!
  ifstream f(filename);
  if (!f.is_open()) {
    cerr << "File open failed." << endl;
    exit(EXIT_FAILURE);
  }
  uint64_t* frequency = new uint64_t[257];
  for (int i = 0; i < 257; i++) {
    frequency[i] = 0;
  }
  frequency[256] = 1;
  char ch;
  while (f.get(ch)) {
    frequency[static_cast<unsigned char>(ch)]++;
  }
  f.close();
  // std::cout << frequency[256] << std::endl;
  return frequency;
}
