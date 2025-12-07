#include <algorithm>
#include <fstream>
#include <iostream>
#include <ranges>
#include <sstream>
#include <vector>

using namespace std;

int main(int argc, char *argv[]) {
  if (argc < 2)
    return 1;

  auto input = ifstream(argv[1]);

  // Read fresh ranges
  vector<pair<long, long>> fresh;
  for (string line; getline(input, line) && !line.empty();) {
    stringstream sstr(line);
    long low, high;
    sstr >> low, sstr.get(), sstr >> high;
    fresh.push_back({low, high});
  }

  // Merge overlapping ranges.
  ranges::sort(fresh);
  vector<pair<long, long>> fresh_merged;

  fresh_merged.push_back(fresh.front());

  for (auto [low, high] : fresh | views::drop(1)) {
    auto &last = fresh_merged.back();
    // Join together ranges that touch or overlap.
    if (low <= last.second + 1) {
      last.second = max(last.second, high);
    } else {
      fresh_merged.push_back({low, high});
    }
  }

  for (auto [low, high] : fresh_merged) {
    cout << low << ", " << high << '\n';
  }

  // Count fresh IDs
  long total = 0;
  for (auto [low, high] : fresh_merged) {
    cout << low << " - " << high << " : " << high - low + 1 << '\n';
    total += high - low + 1;
  }
  cout << total << '\n';
  return 0;
}
