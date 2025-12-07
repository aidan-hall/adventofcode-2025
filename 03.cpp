#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <ranges>

int main(int argc, char *argv[]) {
  if (argc < 2)
    return 1;

  auto input = std::ifstream(argv[1]);
  long total = 0;
  for (std::string line; std::getline(input, line);) {
    std::cout << line << '\n';

    auto largest = std::max_element(line.cbegin(), line.cend() - 1);
    auto largest_after = std::max_element(largest + 1, line.cend());
    std::cout << *largest << *largest_after << '\n';
    total += (*largest - '0') * 10 + (*largest_after - '0');
  }

  std::cout << total << '\n';
}
