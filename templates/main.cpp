#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "aoc.hpp"

namespace {

using Input = std::vector<std::string>;

Input parseInput(std::istream& in) {
  Input lines;
  std::string line;
  while (std::getline(in, line)) {
    lines.push_back(line);
  }
  return lines;
}

std::optional<long long> solvePart1([[maybe_unused]] const Input& input) {
  return std::nullopt;
}

std::optional<long long> solvePart2([[maybe_unused]] const Input& input) {
  return std::nullopt;
}

} // namespace

int main(int argc, char** argv) {
  return aoc::run(argc, argv, parseInput, solvePart1, solvePart2);
}
