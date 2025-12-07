#include <algorithm>
#include <fstream>
#include <iostream>
#include <mdspan>
#include <ranges>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  if (argc < 2)
    return 1;

  std::vector<char> grid;

  auto input = std::ifstream(argv[1]);

  std::string line;
  std::getline(input, line);
  size_t width = line.size() + 2;
  size_t height = 3;

  grid.append_range(std::views::repeat(0) | std::views::take(width));

  grid.push_back(0);
  for (auto c : line) {
    grid.push_back(c == '@');
  }
  grid.push_back(0);

  for (; std::getline(input, line); height++) {
    grid.push_back(0);
    for (auto c : line) {
      grid.push_back(c == '@');
    }
    grid.push_back(0);
  }

  grid.append_range(std::views::repeat(0) | std::views::take(width));

  std::cout << width << ',' << height << '\n';

  auto removal_grid = grid;
  std::cout << "Initial state\n";

  size_t removed = 0;
  size_t accessible;
  do {
    accessible = 0;
    auto grid_view = std::mdspan(grid.data(), height, width);
    auto removal_view = std::mdspan(removal_grid.data(), height, width);

    for (size_t line = 1; line < height - 1; ++line) {
      for (size_t column = 1; column < width - 1; ++column) {
        if (!grid_view[line, column]) {
          std::cout << '.';
          continue;
        }

        auto surrounding =
            (grid_view[line - 1, column - 1]) + (grid_view[line - 1, column]) +
            (grid_view[line - 1, column + 1]) + (grid_view[line, column - 1]) +
            (grid_view[line, column + 1]) + (grid_view[line + 1, column - 1]) +
            (grid_view[line + 1, column]) + (grid_view[line + 1, column + 1]);

        if (surrounding < 4) {
          std::cout << 'x';
          accessible++;
          removal_view[line, column] = 0;
        } else {
          std::cout << '@';
        }
      }

      std::cout << '\n';
    }
    removed += accessible;

    std::cout << "Remove " << accessible << " rolls of paper.\n\n";
    std::ranges::copy(removal_grid, grid.begin());
  } while (accessible > 0);

  std::cout << removed << '\n';
}
