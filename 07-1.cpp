#include <iostream>
#include <print>
#include <fstream>
#include <vector>
#include <ranges>
#include <algorithm>

using namespace std;

int main(int argc, char *argv[]) {
  if (argc < 2)
    return 1;

  auto input = ifstream(argv[1]);
  vector<bool> beams;
  // Read the first line.
  string line;
  getline(input, line);
  for (char c : line) {
    beams.push_back(c == 'S');
  }
  // Discard the second, blank line
  getline(input, line);

  long splits = 0;
  while (getline(input, line)) {
    vector<bool> next = beams;
    for (size_t i = 0; i < line.size(); ++i) {
      // We know there are no splitters in the first or last columns in our input.
      if (beams[i] && line[i] == '^') {
        splits++;
        next[i - 1] = true;
        next[i + 1] = true;
      }
    }
    for (size_t i = 0; i < line.size(); ++i) {
      if (line[i] == '^') {
        next[i] = false;
      }
    }
    beams = std::move(next);
    // Discard a blank line
    getline(input, line);
    for (auto c : beams) {
      if (c) {
        cout << '|';
      } else {
        cout << '.';
      }
    }
    cout << '\n';
  }
  cout << splits << '\n';
}
