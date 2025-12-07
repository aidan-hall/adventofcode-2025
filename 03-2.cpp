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

    auto suffix_start = line.cbegin();
    long val = 0;
    for (int digit = 11; digit >= 0; --digit) {
      val *= 10;
      auto largest = std::max_element(suffix_start, line.cend() - digit);
      auto digit_value = *largest - '0';
      std::cout << digit_value;
      val += digit_value;
      suffix_start = largest + 1;
    }
    std::cout << '\n';
    total += val;
  }

  std::cout << total << '\n';
}
