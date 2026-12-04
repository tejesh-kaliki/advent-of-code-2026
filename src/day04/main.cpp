#include <iostream>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "aoc.hpp"

namespace {

using Input = std::vector<std::vector<uint8_t>>;

constexpr uint8_t toMask(char c) {
  switch (c) {
    case 'r': return 1 << 0;
    case 'o': return 1 << 1;
    case 'y': return 1 << 2;
    case 'g': return 1 << 3;
    case 'b': return 1 << 4;
    case 'v': return 1 << 5;
    case '?': return 0b111111;
    default: return 0; // unknown character
  }
}

Input parseInput(std::istream& in) {
  Input lines;
  std::string line;
  while (std::getline(in, line)) {
    std::vector<uint8_t> row;
    row.reserve(line.length());
    for (char c : line) {
      row.push_back(toMask(c));
    }
    lines.push_back(std::move(row));
  }
  return lines;
}

int scoreLine(const std::vector<uint8_t>& line) {
  const size_t n = line.size();

  for (size_t i = 1; i < n; i++) {
    bool valid = true;
    for (size_t j = 0; j < i && valid; j++) {
      uint8_t x = line[j];
      for (size_t k = i + j; k < n; k += i) {
        x &= line[k];
        if (x == 0) {
          valid = false;
          break;
        }
      }
    }
    if (valid) return i;
  }

  return n;
}

std::optional<int> solvePart1(const Input& input) {
  int total = 0;
  for (auto& line : input) {
    total += scoreLine(line);
  }

  return total;
}

std::optional<int> solvePart2(const Input& input) {
  std::vector<uint8_t> full;
  for (auto& s : input) {
    full.insert(full.end(), s.begin(), s.end());
  }

  return scoreLine(full);
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
