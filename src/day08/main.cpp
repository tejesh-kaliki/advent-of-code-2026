#include <cmath>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

#include "aoc.hpp"

namespace {

struct Input {
  std::string seed;
  size_t start;
  size_t length;
};

Input parseInput(std::istream& in) {
  Input input;
  std::string line;

  std::getline(in, line);
  size_t pos = line.find_last_of(' ');
  input.seed = line.substr(pos + 1);

  std::getline(in, line);
  pos = line.find_last_of(' ');
  input.start = std::stoi(line.substr(pos + 1));

  std::getline(in, line);
  pos = line.find_last_of(' ');
  input.length = std::stoi(line.substr(pos + 1));

  return input;
}

size_t resolveIndex(size_t n, size_t original) {
  if (n < original) throw std::runtime_error("Must not be called for n < original");

  size_t diff = n - original + 1; // diff >= 1

  // Need to find maximum x such that diff > x * (x+1) / 2
  //
  // Optimization: This must be atleast sqrt(2*diff) - 1
  size_t x = std::sqrt(2 * diff) - 1;
  while (x * (x + 1) / 2 < diff) x++;

  size_t diffFromWholeSum = diff - (x - 1) * (x) / 2 - 1;

  return 2 * (x - 1) - diffFromWholeSum;
}

char findCharAtN(const std::string& seed, size_t n) {
  if (n < seed.length()) return seed[n];

  return findCharAtN(seed, resolveIndex(n, seed.length()));
}

std::optional<std::string> solvePart1([[maybe_unused]] const Input& input) {
  std::string result;
  for (size_t n = 0; n < input.length; n++) {
    result += findCharAtN(input.seed, input.start - 1 + n);
  }
  return result;
}

std::optional<std::string> solvePart2([[maybe_unused]] const Input& input) {
  std::string result;
  for (size_t n = 0; n < input.length; n++) {
    result += findCharAtN(input.seed, input.start + 100000000000000 - 1 + n);
  }
  return result;
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
