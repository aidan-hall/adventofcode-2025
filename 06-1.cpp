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

  vector<vector<long>> nums;

  auto input = ifstream(argv[1]);
  string line;

  // Read the first line.
  getline(input, line);
  stringstream first_line_stream(line);

  for (long n; first_line_stream >> n;) {
    nums.push_back({n});
  }

  while (input >> ws, isnumber(input.peek())) {
    for (size_t i = 0; i < nums.size(); ++i) {
      long n;
      input >> n;
      nums[i].push_back(n);
    }
  }

  // Compute the problems
  long total = 0;
  for (size_t i = 0; i < nums.size(); ++i) {
    input >> ws;
    char op = input.get();
    long result;
    if (op == '*') {
      result = ranges::fold_left(nums[i], 1, std::multiplies{});
    } else {
      result = ranges::fold_left(nums[i], 0, std::plus{});
    }
    println("{} {} = {}", op, nums[i], result);
    total += result;
  }

  println("{}", nums);
  println("{}", total);
}
