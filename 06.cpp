#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <ranges>
#include <sstream>
#include <vector>

using namespace std;

int main(int argc, char *argv[]) {
  if (argc < 2)
    return 1;

  vector<vector<char>> worksheet;

  auto input = ifstream(argv[1]);
  string line;

  // Read the input.
  getline(input, line);
  for (char c : line) {
    worksheet.push_back({c});
  }

  while (getline(input, line)) {
    for (auto [cell, column] : views::zip(line, worksheet)) {
      column.push_back(cell);
    }
  }

  // Compute the problems
  long total = 0;

  std::vector<long> nums;
  bool skip_blank_column = false;
  for (auto &column : worksheet | views::reverse) {
    if (skip_blank_column) {
      skip_blank_column = false;
      continue;
    }
    long value = -1;
    println("{}", column);
    for (auto cell : column) {
      if (isnumber(cell)) {
        if (value == -1) {
          value = cell - '0';
        } else {
          value = value * 10 + (cell - '0');
        }
      } else if (-1 != value) {
        // End of number reached: add it to nums.
        nums.push_back(value);
        value = -1;
      }
      // End of one problem reached: process it.
      if ('*' == cell || '+' == cell) {
        long result;
        if ('*' == cell) {
          result = ranges::fold_left(nums, 1, std::multiplies<>{});
        } else {
          result = ranges::fold_left(nums, 0, std::plus<>{});
        }
        total += result;
        println("{} {} = {}", cell, nums, result);
        nums.clear();
        skip_blank_column = true;
        break;
      }
    }
  }

  println("{}", total);
}
