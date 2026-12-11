#include <algorithm>
#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "aoc.hpp"

namespace {

// Add means adding X + acc, subtract means X - acc
enum class InstructionType { Add, Subtract };

enum class ConditionType { Lesser, Greater };

struct Condition {
  ConditionType type;
  long value; // acc < value or acc > value

  bool satisfy(long acc) const {
    switch (type) {
      case ConditionType::Greater: return acc > value;
      case ConditionType::Lesser: return acc < value;
    }
  }
};

struct Instruction {
  InstructionType type;
  long value; // X +- acc
  std::optional<Condition> condition;

  Instruction(std::string line) {
    if (line.find("= acc") != std::string::npos) { // acc = acc + X
      type = InstructionType::Add;
      value = std::stol(line.substr(12));
    } else {
      type = InstructionType::Subtract;
      value = std::stol(line.substr(6));
    }

    auto ifPos = line.find("if ");
    if (ifPos != std::string::npos) {
      Condition c;
      auto remaining = line.substr(ifPos);
      if (remaining[7] == '<') c.type = ConditionType::Lesser;
      else c.type = ConditionType::Greater;

      c.value = std::stol(remaining.substr(9));

      condition = c;
    }
  }

  long apply(long acc) const {
    if (condition.has_value() && !condition->satisfy(acc)) return acc;

    switch (type) {
      case InstructionType::Add: return acc + value;
      case InstructionType::Subtract: return value - acc;
    }
  }
};

[[maybe_unused]] void printInstruction(Instruction i) {
  std::cout << "acc = ";
  if (i.type == InstructionType::Add) {
    std::cout << "acc + " << i.value;
  } else {
    std::cout << i.value << " - acc";
  }

  if (i.condition.has_value()) {
    std::cout << " if acc ";
    if (i.condition->type == ConditionType::Lesser) std::cout << " < ";
    else std::cout << " > ";
    std::cout << i.condition->value;
  }

  std::cout << '\n';
}

using Input = std::vector<Instruction>;

Input parseInput(std::istream& in) {
  Input lines;
  std::string line;
  while (std::getline(in, line)) {
    lines.push_back(line);
  }
  return lines;
}

std::optional<long long> solvePart1([[maybe_unused]] const Input& input) {
  long acc = 2026;
  for (auto& i : input) {
    // printInstruction(i);
    // std::cout << acc << " -> ";
    acc = i.apply(acc);
    // std::cout << acc << "\n\n";
  }
  return acc;
}

using Range = std::pair<long, long>;

Range adjustRange(const Instruction& ins, const Range& range) {
  switch (ins.type) {
    case InstructionType::Add: return {range.first - ins.value, range.second - ins.value};
    case InstructionType::Subtract: return {ins.value - range.second, ins.value - range.first};
  }
}

std::optional<Range> clampToCondition(const Condition& cond, const Range& range) {
  switch (cond.type) {
    case ConditionType::Lesser:
      if (range.first >= cond.value) return std::nullopt;
      if (range.second < cond.value) return range;
      return {{range.first, cond.value - 1}};
    case ConditionType::Greater:
      if (range.second <= cond.value) return std::nullopt;
      if (range.first > cond.value) return range;
      return {{cond.value + 1, range.second}};
  }
}

std::optional<Range> clampToNegativeCondition(const Condition& cond, const Range& range) {
  switch (cond.type) {
    case ConditionType::Lesser:
      if (range.second < cond.value) return std::nullopt;
      if (range.first >= cond.value) return range;
      return {{cond.value, range.second}};
    case ConditionType::Greater:
      if (range.first > cond.value) return std::nullopt;
      if (range.second <= cond.value) return range;
      return {{range.first, cond.value}};
  }
}

std::vector<std::pair<long, long>> applyInsToRange(const Instruction& ins, const std::pair<long, long>& range) {
  auto adjRange = adjustRange(ins, range);
  if (!ins.condition.has_value()) {
    return {adjRange};
  }

  const auto& c = ins.condition.value();
  auto range1 = clampToCondition(c, adjRange);
  auto range2 = clampToNegativeCondition(c, range);

  if (range1 == std::nullopt && range2 == std::nullopt) return {};
  if (range1 == std::nullopt) return {range2.value()};
  if (range2 == std::nullopt) return {range1.value()};

  if (range1->first > range2->first) std::swap(range1, range2);

  if (range1->second >= range2->first - 1) return {{range1->first, std::max(range1->second, range2->second)}};

  return {range1.value(), range2.value()};
}

// Sorts the ranges and joins any that overlap or touch
void mergeRanges(std::vector<Range>& ranges) {
  if (ranges.empty()) return;

  std::sort(ranges.begin(), ranges.end());

  size_t last = 0;
  for (size_t i = 1; i < ranges.size(); i++) {
    if (ranges[i].first <= ranges[last].second + 1) {
      ranges[last].second = std::max(ranges[last].second, ranges[i].second);
    } else {
      ranges[++last] = ranges[i];
    }
  }
  ranges.resize(last + 1);
}

std::optional<long long> solvePart2([[maybe_unused]] const Input& input) {
  std::vector<std::pair<long, long>> ranges = {{2026, 2026}};
  std::vector<std::pair<long, long>> newRanges;

  for (size_t i = input.size(); i > 0; i--) {
    // std::cout << "Instruction " << i << " with " << ranges.size() << " ranges\n";
    const auto& ins = input[i - 1];

    newRanges.clear();
    for (auto& range : ranges) {
      auto rangesToAdd = applyInsToRange(ins, range);
      newRanges.insert(newRanges.end(), rangesToAdd.begin(), rangesToAdd.end());
    }
    mergeRanges(newRanges);
    std::swap(ranges, newRanges);
  }

  long total = 0;
  for (auto [lo, hi] : ranges) {
    total += hi - lo + 1;
  }

  return total;
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
