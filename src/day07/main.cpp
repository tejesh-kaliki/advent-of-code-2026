#include <format>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "aoc.hpp"

namespace {

enum class InstructionType { At, Offset, Midpoint };

struct Instruction {
  std::string name;
  InstructionType type;

  // Empty for midpoint, has direct coordinates for At, and offset for Offset
  std::optional<std::pair<int, int>> coords;

  std::string dep1;
  std::string dep2;

  static Instruction parse(std::string line) {
    std::istringstream ss(line);
    std::string token;

    std::string name, dep1, dep2;
    std::optional<std::pair<int, int>> coords;
    InstructionType type;

    // "A is at x,y" | "A is x,y from B" | "A is between B and C"
    ss >> name >> token >> token;

    if (token == "at") {
      // "A is at x,y"
      type = InstructionType::At;
      int x, y;

      ss >> x;
      ss.ignore(1, ',');
      ss >> y;

      coords = {x, y};
    } else if (token == "between") {
      // "A is between B and C"
      type = InstructionType::Midpoint;
      ss >> dep1 >> token >> dep2;
    } else {
      // "A is x,y from B"
      type = InstructionType::Offset;

      size_t comma_pos = token.find(',');
      coords = {std::stoi(token.substr(0, comma_pos)), std::stoi(token.substr(comma_pos + 1))};

      ss >> token >> dep1;
    }

    return Instruction{name, type, coords, dep1, dep2};
  }
};
using Input = std::vector<Instruction>;

Input parseInput(std::istream& in) {
  Input lines;
  std::string line;
  while (std::getline(in, line)) {
    Instruction ins = Instruction::parse(line);
    lines.push_back(ins);
  }
  return lines;
}

using SolutionMap = std::unordered_map<std::string, std::pair<int, int>>;

std::optional<std::string> solvePart1([[maybe_unused]] const Input& input) {
  SolutionMap solutions;

  while (!solutions.contains("SHOVEL")) {
    for (auto& ins : input) {
      if (solutions.contains(ins.name)) continue;

      switch (ins.type) {
        case InstructionType::At: solutions[ins.name] = ins.coords.value(); break;
        case InstructionType::Midpoint:
          if (solutions.contains(ins.dep1) && solutions.contains(ins.dep2))
            solutions[ins.name] = {
                (solutions[ins.dep1].first + solutions[ins.dep2].first) / 2,
                (solutions[ins.dep1].second + solutions[ins.dep2].second) / 2,
            };
          break;
        case InstructionType::Offset:
          if (solutions.contains(ins.dep1))
            solutions[ins.name] = {
                solutions[ins.dep1].first + ins.coords.value().first,
                solutions[ins.dep1].second + ins.coords.value().second,
            };
          break;
      }
    }
  }

  return std::format("{},{}", solutions["SHOVEL"].first, solutions["SHOVEL"].second);
}

std::optional<std::string> solvePart2([[maybe_unused]] const Input& input) { return std::nullopt; }

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
