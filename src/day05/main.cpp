#include <algorithm>
#include <cstdint>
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

  Command(const std::string& input) {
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

std::set<int> nextIterationValues(const Input& input, const std::set<int>& values) {
  std::set<int> newValues;

  for (auto& i : input) {
    for (auto num : values) {
      newValues.insert(i.apply(num));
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

// `out` is overwritten and must not be the same vector as `prevIter`.
void nextIterationEntries(const Input& input, const std::vector<bool>& prevIter, const std::vector<bool>& values,
                          std::vector<bool>& out) {
  std::fill(out.begin(), out.end(), false);

  for (size_t i = 0; i < prevIter.size(); i++) {
    if (!prevIter[i]) continue;
    for (auto& cmd : input) {
      int res = cmd.apply(i);
      if (res < int(values.size()) && !values[res]) out[res] = true;
    }
  }
}

std::optional<long long> solvePart2(const Input& input) {
  std::vector<bool> values(10000);
  std::vector<bool> frontier(10000);
  std::vector<bool> next(10000);
  values[0] = true;
  frontier[0] = true;
  int count = 1;

  // Iteration 1
  while (true) {
    nextIterationEntries(input, frontier, values, next);
    int before = count;

    for (size_t i = 0; i < values.size(); i++) {
      if (next[i]) {
        values[i] = true;
        count++;
      }
    }

    if (before == count) break;
    frontier.swap(next);
  }

  int result = 0;
  for (size_t i = 0; i < values.size(); i++) {
    result += values[i] * i;
  }
  return result;
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
