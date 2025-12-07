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
  vector<long> beams;
  // Read the first line.
  string line;
  getline(input, line);
  for (char c : line) {
    beams.push_back(c == 'S' ? 1 : 0);
  }
  // Discard the second, blank line
  getline(input, line);

  long splits = 0;
  while (getline(input, line)) {
    // cout << line << '\n';
    vector<long> next = beams;
    for (size_t i = 0; i < line.size(); ++i) {
      // We know there are no splitters in the first or last columns in our input.
      if (beams[i] && line[i] == '^') {
        splits++;
        next[i - 1] += beams[i];
        next[i + 1] += beams[i];
      }
    }
    for (size_t i = 0; i < line.size(); ++i) {
      if (line[i] == '^') {
        next[i] = 0;
      }
    }
    beams = std::move(next);
    // Discard a blank line
    getline(input, line);
  //   for (auto c : beams) {
  //     cout << c;
  //   }
  //   cout << '\n';
  }
  cout << ranges::fold_left(beams, 0, std::plus{}) << '\n';
}
