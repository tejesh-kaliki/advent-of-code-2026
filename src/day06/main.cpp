#include <algorithm>
#include <climits>
#include <iostream>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "aoc.hpp"

namespace {

struct Input {
  std::unordered_map<int, std::set<int>> edges;

  int maxNum;
};

Input parseInput(std::istream& in) {
  Input input;
  int maxNum = 0;

  std::string line;
  while (std::getline(in, line)) {
    size_t pos = line.find('-');
    if (pos == std::string::npos) throw std::runtime_error("Each line must contain '-'");

    int src = std::stoi(line.substr(0, pos));
    maxNum = std::max(src, maxNum);

    std::set<int> connectsTo;
    std::stringstream ss(line.substr(pos + 1));
    std::string token;

    while (std::getline(ss, token, ',')) {
      int dst = std::stoi(token);
      maxNum = std::max(dst, maxNum);
      input.edges[src].insert(dst);
      input.edges[dst].insert(src);
    }
  }

  input.maxNum = maxNum;
  return input;
}

std::optional<int> solvePart1([[maybe_unused]] Input& input) {
  std::set<int> allNumsSeen;
  std::set<int> currentLayer;
  for (auto& [num, connectsTo] : input.edges) {
    if (connectsTo.size() < 4) {
      currentLayer.insert(num);
    }
  }
  allNumsSeen.insert(currentLayer.begin(), currentLayer.end());

  std::set<int> nextLayer;
  while (true) {
    for (auto num : currentLayer) {
      for (auto dst : input.edges.at(num)) {
        if (!allNumsSeen.contains(dst)) {
          nextLayer.insert(dst);
        }
      }
    }

    allNumsSeen.insert(nextLayer.begin(), nextLayer.end());

    if (nextLayer.size() == 0) {
      break;
    }

    std::swap(currentLayer, nextLayer);
    nextLayer.clear();
  }

  if (currentLayer.size() != 1) throw std::runtime_error("Must have exactly one element in current layer");

  for (int num : currentLayer) {
    return num;
  }

  throw std::runtime_error("Must have exactly one element in current layer");
}

std::optional<long long> solvePart2(Input& input) {
  std::vector<uint8_t> edgeCounts(input.maxNum + 1);

  // Find any one corner
  int corner = -1;
  for (auto& [num, edges] : input.edges) {
    edgeCounts[num] += edges.size();
    if (edges.size() == 2 && corner == -1) {
      corner = num;
      for (int edge : edges) {
        input.edges[edge].erase(num);
      }
    }
  }

  std::cout << corner << '\n';
  int nextNum;
  for (int num : input.edges.at(corner)) {
    std::cout << num << " (" << int(edgeCounts[num]) << "); ";
    nextNum = num;
  }

  for (int num : input.edges.at(nextNum)) {
    std::cout << num << " (" << int(edgeCounts[num]) << "); ";
    nextNum = num;
  }

  std::cout << '\n';

  return std::nullopt;
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
