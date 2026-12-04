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

int scoreLine(std::string line) {
  for (size_t i = 1; i < line.length(); i++) {
    // Basic idea: Find if this size causes any conflict by checking all indices mod i
    std::vector<char> chars(line.begin(), line.begin() + i);

    bool valid = true;
    for (size_t j = i; j < line.length(); j++) {
      size_t repeats = j % i;
      if (line[j] == '?') continue;
      if (chars[repeats] == '?') chars[repeats] = line[j];
      else if (line[j] != chars[repeats]) {
        valid = false;
        break;
      }
    }

    if (valid) return i;
  }

  return line.length();
}

std::optional<int> solvePart1(const Input& input) {
  int total = 0;
  for (auto& line : input) {
    total += scoreLine(line);
  }

  return total;
}

std::optional<int> solvePart2([[maybe_unused]] const Input& input) {
  std::string full = "";
  for (auto& s : input) {
    full += s;
  }

  return scoreLine(full);
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
