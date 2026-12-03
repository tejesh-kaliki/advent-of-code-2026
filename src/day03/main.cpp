#include <algorithm>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "aoc.hpp"

namespace {

struct Input {
  size_t n = 0;
  std::vector<char> cells;

  bool at(size_t x, size_t y) const { return cells[y * n + x] == '#'; }
};

Input parseInput(std::istream& in) {
  Input grid;
  std::string line;
  while (std::getline(in, line)) {
    for (auto c : line) {
      if (c == '.' || c == '#') grid.cells.push_back(c);
    }
    if (grid.n == 0) {
      grid.n = grid.cells.size();
    }
  }
  return grid;
}

/**
 * Given the grid, and the position of top left, counts **grid-aligned** squares from there
 */
int countSquares(const Input& input, size_t x, size_t y) {
  int total = 0;
  for (size_t x2 = x + 1; x2 < std::min(input.n, input.n + x - y); x2++) {
    if (!input.at(x2, y)) continue;

    size_t y2 = y + (x2 - x);
    total += input.at(x, y2) && input.at(x2, y2);
  }
  return total;
}

std::optional<int> solvePart1(const Input& input) {
  int total = 0;
  for (size_t y = 0; y + 1 < input.n; y++) {
    for (size_t x = 0; x + 1 < input.n; x++) {
      if (input.at(x, y)) total += countSquares(input, x, y);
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
  size_t n = input.n;
  // x4 = x - dy stays inside the grid only while dy <= x
  for (size_t y2 = y; y2 < n && y2 <= x + y; y2++) {
    size_t dy = y2 - y;
    // x3 = x2 - dy >= 0 gives the start; x2 < n and y3 = y2 + dx < n give the end
    size_t first = std::max(x + 1, dy);
    size_t last = std::min(n, n - y2 + x);
    for (size_t x2 = first; x2 < last; x2++) {
      if (!input.at(x2, y2)) continue;

      size_t dx = x2 - x;
      size_t x3 = x2 - dy, y3 = y2 + dx;
      size_t x4 = x - dy, y4 = y + dx;

      total += input.at(x3, y3) && input.at(x4, y4);
    }
  }
  return total;
}
std::optional<int> solvePart2(const Input& input) {
  int total = 0;
  for (size_t y = 0; y + 1 < input.n; y++) {
    for (size_t x = 0; x + 1 < input.n; x++) {
      if (input.at(x, y)) total += countSquaresAny(input, x, y);
    }
  }
  return total;
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
