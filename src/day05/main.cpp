#include <algorithm>
#include <bit>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "aoc.hpp"

namespace {

enum class Operation {
  Append,
  Multiply,
  Divide,
  Transform,
  Octal,
  Baskspace,
};

struct Command {
  Operation op;
  uint8_t src;
  uint8_t dst;

  // Debug
  std::string original_input;

  Command(const std::string& input) {
    original_input = input;
    switch (input[1]) {
      case 'o': op = Operation::Octal; break;
      case 'b': op = Operation::Baskspace; break;
      case '*':
        op = Operation::Multiply;
        src = input[2] - '0';
        break;
      case '/':
        op = Operation::Divide;
        src = input[2] - '0';
        break;
      default:
        src = input[1] - '0';
        if (input.find("->") != std::string::npos) {
          op = Operation::Transform;
          dst = input[input.length() - 2] - '0';
        } else {
          op = Operation::Append;
        }
    }
  }

  int apply(int value) const {
    int result, place;
    switch (op) {
      case Operation::Multiply: return value * src;
      case Operation::Divide: return value / src;
      case Operation::Append: return value * 10 + src;
      case Operation::Baskspace: return value / 10;
      case Operation::Octal:
        result = 0;
        place = 1;
        while (value > 0) {
          int digit = value % 8;
          result += digit * place;
          place *= 10;
          value /= 8;
        }
        return result;
      case Operation::Transform:
        result = 0;
        place = 1;
        do {
          int digit = value % 10;
          if (digit == src) digit = dst;
          result += digit * place;
          place *= 10;
          value /= 10;
        } while (value > 0);
        return result;
    }
  }
};

using Input = std::vector<Command>;

Input parseInput(std::istream& in) {
  Input lines;
  std::string line;
  while (in >> line) {
    lines.push_back(line);
  }
  return lines;
}

std::set<int> nextIterationValues(const Input& input, const std::set<int>& values, bool atmost4Digit = false) {
  std::set<int> newValues;

  for (auto& i : input) {
    for (auto num : values) {
      int res = i.apply(num);
      if ((atmost4Digit && res > 9999)) continue;
      newValues.insert(res);
    }
  }

  return newValues;
}

std::optional<int> solvePart1(const Input& input) {
  // Values possible by atmost 3 buttons
  std::set<int> values;
  values.insert(0);
  std::set<int> newValues = values;

  // Iteration 1
  for (int i = 0; i < 3; i++) {
    newValues = nextIterationValues(input, newValues);
    values.insert(newValues.begin(), newValues.end());
  }

  int result = 0;
  for (int value : values) {
    result += value;
  }
  return result;
}

std::optional<long long> solvePart2(const Input& input) {
  // Values possible by atmost 3 buttons
  std::set<int> values;
  values.insert(0);
  std::set<int> newValues = values;

  // Iteration 1
  while (true) {
    newValues = nextIterationValues(input, newValues, true);
    size_t before = values.size();

    std::set<int> newNumbers;
    std::set_difference(newValues.begin(), newValues.end(), values.begin(), values.end(),
                        std::inserter(newNumbers, newNumbers.begin()));

    values.insert(newValues.begin(), newValues.end());
    size_t after = values.size();

    newValues = newNumbers;
    if (before == after) break;
  }

  int result = 0;
  for (int value : values) {
    result += value;
  }
  return result;
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
