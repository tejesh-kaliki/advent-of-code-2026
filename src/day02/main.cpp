#include <istream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

#include "aoc.hpp"

namespace {

// Input is the program robot follows. The waypoints are "roygbv" repeated
using Input = std::string;
constexpr std::string_view kWaypoints = "roygbv";
constexpr int kCycle = static_cast<int>(kWaypoints.size());

Input parseInput(std::istream& in) {
  Input line;
  std::getline(in, line);
  if (line.empty()) {
    throw std::runtime_error("Input cannot be empty");
  } else if (line.find_first_not_of(kWaypoints) != std::string::npos) {
    throw std::runtime_error("Input must contain only 'roygbv'");
  }
  return line;
}

int offsetToNextWaypoint(char current, char destination) {
  int currentIdx = static_cast<int>(kWaypoints.find(current));
  int destIdx = static_cast<int>(kWaypoints.find(destination));

  if (currentIdx >= destIdx) {
    // Destination is in next repetition. so destination is offset by len("roygbv")
    destIdx += kCycle;
  }

  return destIdx - currentIdx;
}

std::optional<int> solvePart1(const Input& input) {
  char current = 'r';

  int score = 0;
  for (const char dest : input) {
    score += offsetToNextWaypoint(current, dest);
    current = dest;
  }

  return score;
}

std::optional<int> solvePart2(const Input& input) {
  // Greedy order: all r's first, then v, b, g, y, o (farthest first).
  //
  // A step to the same color travels 6, the maximum. Only a step to a new color
  // falls short, by the gap between the two positions in "roygbv", counting the
  // starting r as position 6. For example, r -> v -> g -> y:
  //   r -> v falls short by 6 - 5 = 1
  //   v -> g falls short by 5 - 3 = 2
  //   g -> y falls short by 3 - 2 = 1
  // These gaps add up (telescope) to 6 - last, where last is the position of the
  // final color used: the first non-red color in "roygbv" order that is present.
  //
  // total = 6 * length - (6 - last) = 6 * (length - 1) + last
  //
  // If the program is all r's, there is no shortfall: total = 6 * length.

  const int length = static_cast<int>(input.length());
  for (const char c : kWaypoints.substr(1)) {
    if (input.find(c) != std::string::npos) {
      return (length - 1) * kCycle + offsetToNextWaypoint('r', c);
    }
  }

  // All inputs are 'r'
  return length * kCycle;
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
