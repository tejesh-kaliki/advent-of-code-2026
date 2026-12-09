#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "aoc.hpp"

namespace {

using InputGrid = std::vector<std::vector<uint8_t>>;

struct Input {
  size_t width;
  size_t height;

  InputGrid grid;
};

// Each bitset of cell shows the directions that are connected in order TOP-RIGHT-BOTTOM-LEFT
const uint8_t TOP_BIT = 0b01000;
const uint8_t RIGHT_BIT = 0b00100;
const uint8_t BOTTOM_BIT = 0b00010;
const uint8_t LEFT_BIT = 0b00001;
const uint8_t UNKNOWN_BIT = 0b10000;

const uint8_t CELL_BLOCK = 0;
const uint8_t CELL_VERT = TOP_BIT | BOTTOM_BIT;
const uint8_t CELL_HORI = RIGHT_BIT | LEFT_BIT;
const uint8_t CELL_F = RIGHT_BIT | BOTTOM_BIT;
const uint8_t CELL_7 = BOTTOM_BIT | LEFT_BIT;
const uint8_t CELL_L = TOP_BIT | RIGHT_BIT;
const uint8_t CELL_J = TOP_BIT | LEFT_BIT;

constexpr uint8_t toCell(char value) {
  switch (value) {
    case '#': return CELL_BLOCK;
    case '|': return CELL_VERT;
    case '-': return CELL_HORI;
    case 'F': return CELL_F;
    case '7': return CELL_7;
    case 'L': return CELL_L;
    case 'J': return CELL_J;
    case '.': return 0b11111; // Bit 5 tells that this is unkown
    default: return 0;
  };
}

constexpr char cellToValue(uint8_t cell) {
  switch (cell) {
    case CELL_BLOCK: return '#';
    case CELL_VERT: return '|';
    case CELL_HORI: return '-';
    case CELL_F: return 'F';
    case CELL_7: return '7';
    case CELL_L: return 'L';
    case CELL_J: return 'J';
    default: return '.';
  };
}

void printGrid(InputGrid& grid) {
  for (auto& row : grid) {
    for (auto cell : row) {
      std::cout << cellToValue(cell);
    }
    std::cout << '\n';
  }

  std::cout << "\n\n";
}

Input parseInput(std::istream& in) {
  Input input;

  std::string line;
  while (std::getline(in, line)) {
    std::vector<uint8_t> row;
    row.reserve(line.length());
    for (auto c : line) row.push_back(toCell(c));
    input.grid.push_back(row);
  }

  input.height = input.grid.size();
  input.width = input.grid[0].size();

  return input;
}

constexpr int cellScore(uint8_t cell) {
  switch (cell) {
    case CELL_VERT: return 2;
    case CELL_HORI: return 3;
    case CELL_F: return 5;
    case CELL_7: return 7;
    case CELL_L: return 11;
    case CELL_J: return 13;
    default: return 0;
  }
}

long computeScore(const InputGrid& grid) {
  long score = 0;
  for (size_t i = 0; i < grid.size(); i++) {
    int multiplier = i + 1;
    for (auto cell : grid[i]) {
      score += cellScore(cell) * multiplier;
      multiplier += 1000;
    }
  }

  return score;
}

constexpr uint8_t SHAPES[] = {CELL_VERT, CELL_HORI, CELL_F, CELL_7, CELL_L, CELL_J};

uint8_t getCellChoices(const InputGrid& grid, size_t row, size_t col) {
  uint8_t current = grid[row][col];

  // Already resolved (pipe or blocker)
  if ((current & UNKNOWN_BIT) == 0) return current;

  // must: directions a known neighbour requires us to connect to
  // may: directions that are still possible for this cell
  uint8_t must = 0;
  uint8_t may = current & 0b01111;

  // Looks at a neighbour: if it is known, it either points at us (must) or doesn't (rule out).
  // `towardsUs` is the neighbour's bit that faces this cell, `ourBit` is our bit facing it.
  auto apply = [&](uint8_t neighbour, uint8_t towardsUs, uint8_t ourBit) {
    if (neighbour & UNKNOWN_BIT) return;
    if (neighbour & towardsUs) must |= ourBit;
    else may &= ~ourBit;
  };

  apply(col == 0 ? CELL_BLOCK : grid[row][col - 1], RIGHT_BIT, LEFT_BIT);
  apply(col + 1 == grid[row].size() ? CELL_BLOCK : grid[row][col + 1], LEFT_BIT, RIGHT_BIT);
  apply(row == 0 ? CELL_BLOCK : grid[row - 1][col], BOTTOM_BIT, TOP_BIT);
  apply(row + 1 == grid.size() ? CELL_BLOCK : grid[row + 1][col], TOP_BIT, BOTTOM_BIT);

  // Resolve if exactly one shape satisfies must <= shape <= may
  int count = 0;
  uint8_t found = 0;
  for (uint8_t shape : SHAPES) {
    if ((shape & must) == must && (shape & ~may) == 0) {
      count++;
      found = shape;
    }
  }

  if (count == 1) return found;
  return may | UNKNOWN_BIT;
}

std::optional<long> solvePart1([[maybe_unused]] const Input& input) {
  InputGrid grid = input.grid;

  while (true) {
    InputGrid prev = grid;
    for (size_t i = 0; i < input.height; i++) {
      for (size_t j = 0; j < input.width; j++) {
        grid[i][j] = getCellChoices(grid, i, j);
      }
    }

    if (grid == prev) break;
  }

  // printGrid(grid);
  return computeScore(grid);
}

std::optional<long long> solvePart2([[maybe_unused]] const Input& input) { return std::nullopt; }

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
