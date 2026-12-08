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

  size_t diff = n - original; // 0-based offset past the original, diff >= 0

  // Need to find the maximum x such that x * (x+1) / 2 <= diff
  //
  // Rearranged, that is x^2 + x - 2*diff <= 0. By the quadratic formula the roots are
  //   (-1 ± sqrt(8*diff + 1)) / 2
  // The parabola opens upward, so the inequality holds between the roots. The largest
  // integer there is the positive root rounded down, which the conversion to size_t does.
  //
  // Precision: 8*diff + 1 converts to double exactly below 2^53, far above the sizes here.
  size_t x = (std::sqrt(8 * diff + 1) - 1) / 2;

  size_t diffFromWholeSum = diff - x * (x + 1) / 2;

  return 2 * x - diffFromWholeSum;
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
