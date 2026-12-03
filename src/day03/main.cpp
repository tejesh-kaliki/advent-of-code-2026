#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "aoc.hpp"

namespace {

using Input = std::vector<std::vector<bool>>;

Input parseInput(std::istream& in) {
  Input grid;
  std::string line;
  while (std::getline(in, line)) {
    std::vector<bool> row;
    for (auto c : line) {
      if (c == '.') row.push_back(false);
      else if (c == '#') row.push_back(true);
    }

    grid.push_back(row);
  }
  return grid;
}

/**
 * Given the grid, and the position of top left, counts **grid-aligned** squares from there
 */
int countSquares(const Input& input, size_t x, size_t y) {
  int total = 0;
  // Find next entry in the row
  for (size_t x2 = x + 1; x2 < input[y].size(); x2++) {
    if (!input[y][x2]) continue;

    size_t y2 = y + (x2 - x);
    if (y2 >= input.size()) break;
    if (input[y2][x] && input[y2][x2]) total++;
  }
  return total;
}

std::optional<int> solvePart1([[maybe_unused]] const Input& input) {
  int total = 0;
  for (size_t y = 0; y < input.size() - 1; y++) {
    for (size_t x = 0; x < input[y].size() - 1; x++) {
      if (input[y][x]) total += countSquares(input, x, y);
    }
  }
  return total;
}

/**
 * Given the grid, and the position of top left, counts any squares from there with second corner in bottom right
 * quadrant from the point
 */
int countSquaresAny(const Input& input, size_t x, size_t y) {
  int total = 0;
  size_t h = input.size(), w = input[y].size();
  // Find next entry in the row
  for (size_t y2 = y; y2 < h; y2++) {
    for (size_t x2 = x + 1; x2 < w; x2++) {
      if (!input[y2][x2]) continue;

      int dx = x2 - x, dy = y2 - y;
      size_t x3 = x2 - dy, y3 = y2 + dx;
      size_t x4 = x - dy, y4 = y + dx;
      if (x3 < 0 || x3 >= w || y3 >= h || y3 < 0) continue;
      if (x4 < 0 || x4 >= w || y4 >= h || y4 < 0) continue;

      total += input[y3][x3] && input[y4][x4];
    }
  }
  return total;
}
std::optional<long long> solvePart2(const Input& input) {
  int total = 0;
  for (size_t y = 0; y < input.size() - 1; y++) {
    for (size_t x = 0; x < input[y].size() - 1; x++) {
      if (input[y][x]) total += countSquaresAny(input, x, y);
    }
  }
  return total;
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
