#include <iostream>
#include <optional>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "aoc.hpp"

using Input = std::vector<int>;

Input parseInput(std::istream& in) {
  Input lines;
  std::string line;
  while (std::getline(in, line)) {
    lines.push_back(std::stoi(line));
  }
  return lines;
}

using Pair = std::pair<int, int>;

int getTop3ElementProduct(const Input& input, bool reverse = true) {
  std::unordered_map<int, int> freq;
  for (int i : input) {
    freq[i]++;
  }

  if (freq.size() < 3) {
    throw std::runtime_error("There must be atleast 3 unique numbers in the input.");
  }

  auto cmp = [reverse](const auto& a, const auto& b) { return reverse ? a.second < b.second : a.second > b.second; };
  std::priority_queue<Pair, std::vector<Pair>, decltype(cmp)> pq(cmp);
  for (const auto& [num, count] : freq) {
    pq.push({num, count});
  }

  int product = 1;
  for (int i = 0; i < 3; i++) {
    auto top = pq.top();
    pq.pop();
    product *= top.first;
  }

  return product;
}

std::optional<long long> solvePart1([[maybe_unused]] const Input& input) { return getTop3ElementProduct(input, true); }

std::optional<long long> solvePart2([[maybe_unused]] const Input& input) { return getTop3ElementProduct(input, false); }

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
