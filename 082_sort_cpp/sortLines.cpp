#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;

void sortStream(istream& s) {
  vector<string> lines;
  string line;
  while (getline(s, line)) {
    lines.push_back(line);
  }
  sort(lines.begin(), lines.end());
  auto it = lines.begin();
  while (it != lines.end()) {
    cout << *it << endl;
    ++it;
  }
}

int main(int argc, char** argv) {
  if (argc == 1) {
    sortStream(cin);
  } else {
    for (int i = 1; i < argc; i++) {
      ifstream f(argv[i]);
      if (!f.is_open()) {
        cerr << "file open failed" << endl;
        exit(EXIT_FAILURE);
      }
      sortStream(f);
      f.close();
    }
  }
  return EXIT_SUCCESS;
}