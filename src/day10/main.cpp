#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <future>
#include <iostream>
#include <optional>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "aoc.hpp"

namespace {

enum class GridCell { Path, Crystal, Robot, Shelter };

using Coord = std::pair<size_t, size_t>;

struct Map {
  std::vector<std::vector<GridCell>> grid;

  // Inferred from input and how it is parsed:
  //     robots[i] -> shelters[i]
  //   And there is crystal wall between each robot shelter pair
  std::vector<Coord> robots;
  std::vector<Coord> shelters;
};

constexpr GridCell parseCell(char cell) {
  switch (cell) {
    case '#': return GridCell::Crystal;
    case '.': return GridCell::Path;
    case '@': return GridCell::Robot;
    case 'S': return GridCell::Shelter;
    default: throw std::runtime_error("Grid cell must be one of '#.@S'");
  }
}

constexpr char getCellChar(GridCell cell) {
  switch (cell) {
    case GridCell::Crystal: return '#';
    case GridCell::Path: return '.';
    case GridCell::Robot: return '@';
    case GridCell::Shelter: return 'S';
  }
}

[[maybe_unused]] void printMap(Map map) {
  for (auto& row : map.grid) {
    for (auto cell : row) {
      std::cout << getCellChar(cell);
    }
    std::cout << '\n';
  }

  std::cout << "\n\n";
}

using Input = std::vector<Map>;

Map parseMap(std::vector<std::string>& mapLines) {
  Map map;
  for (size_t i = 0; i < mapLines.size(); i++) {
    std::vector<GridCell> row;
    row.reserve(mapLines[i].length());
    for (size_t j = 0; j < mapLines[i].length(); j++) {
      auto cell = parseCell(mapLines[i][j]);
      row.push_back(cell);
      if (cell == GridCell::Robot) map.robots.push_back({j, i}); // x,y
      else if (cell == GridCell::Shelter) map.shelters.push_back({j, i});
    }
    map.grid.push_back(row);
  }

  return map;
}

Input parseInput(std::istream& in) {
  Input input;

  std::vector<std::string> mapLines;

  std::string line;
  while (std::getline(in, line)) {
    if (line.empty()) { // map ends. Process the map.
      input.push_back(parseMap(mapLines));
      mapLines.clear();
    } else {
      mapLines.push_back(line);
    }
  }

  if (!mapLines.empty()) {
    input.push_back(parseMap(mapLines));
  }
  return input;
}

enum class Direction { Up, Down, Right, Left };

constexpr Direction oppDir(Direction dir) {
  switch (dir) {
    case Direction::Up: return Direction::Down;
    case Direction::Down: return Direction::Up;
    case Direction::Right: return Direction::Left;
    case Direction::Left: return Direction::Right;
  }
}

struct BFSEntryState {
  Coord pos;
  int pathLength;
  Direction fromDir;

  BFSEntryState move(Direction dir) {
    std::pair<size_t, size_t> newPos = pos;
    switch (dir) {
      case Direction::Up: newPos.second--; break;
      case Direction::Down: newPos.second++; break;
      case Direction::Right: newPos.first++; break;
      case Direction::Left: newPos.first--; break;
    }
    return {newPos, pathLength + 1, oppDir(dir)};
  }
};

GridCell cellAtOffset(const Map& map, Coord pos, Direction dir) {
  switch (dir) {
    case Direction::Up: pos.second--; break;
    case Direction::Down: pos.second++; break;
    case Direction::Right: pos.first++; break;
    case Direction::Left: pos.first--; break;
  }

  return map.grid[pos.second][pos.first];
}

int findShortestPath(const Map& map, size_t robotIdx) {
  // As per the input, for each point in the grid, there is exactly one path to the cell if going back is not allowed
  // So we can do BFS to the shelter to find shortest path
  std::queue<BFSEntryState> bfsEntries;
  bfsEntries.push({map.robots[robotIdx], 0, Direction::Up});

  while (!bfsEntries.empty()) {
    BFSEntryState entry = bfsEntries.front();
    bfsEntries.pop();

    for (auto dir : {Direction::Up, Direction::Left, Direction::Down, Direction::Right}) {
      if (dir == entry.fromDir) continue;

      switch (cellAtOffset(map, entry.pos, dir)) {
        case GridCell::Path: bfsEntries.push(entry.move(dir)); break;
        case GridCell::Shelter: return entry.pathLength + 1;
        default:;
      }
    }
  }

  throw std::runtime_error("This should not be possible, as the robot reaches some shelter via BFS");
}

std::optional<long long> solvePart1([[maybe_unused]] const Input& input) {
  long long totalScore = 1;
  for (auto& map : input) {
    int score = 0;
    for (size_t i = 0; i < map.robots.size(); i++) {
      score += findShortestPath(map, i);
    }
    totalScore *= score;
  }
  return totalScore;
}

constexpr int absDiff(size_t a, size_t b) { return a > b ? a - b : b - a; }

int estimate(const Map& map, const std::vector<Coord>& positions) {
  int maxEstimate = 0;
  for (size_t i = 0; i < positions.size(); i++) {
    auto [sx, sy] = map.shelters[i];
    auto [x, y] = positions[i];
    auto dist = absDiff(sx, x) + absDiff(sy, y);
    maxEstimate = std::max(dist, maxEstimate);
  }
  return maxEstimate;
}

struct BFSEntryState2 {
  std::vector<Coord> positions;
  int pathLength;
  int estimatedLength;

  std::optional<BFSEntryState2> move(const Map& map, Direction dir) {
    std::vector<std::pair<size_t, size_t>> newPositions;
    bool allSame = true;
    for (size_t i = 0; i < positions.size(); i++) {
      std::pair<size_t, size_t> newPos = positions[i];
      switch (dir) {
        case Direction::Up: newPos.second--; break;
        case Direction::Down: newPos.second++; break;
        case Direction::Right: newPos.first++; break;
        case Direction::Left: newPos.first--; break;
      }
      if (map.grid[newPos.second][newPos.first] == GridCell::Crystal) newPos = positions[i];
      else allSame = false;

      newPositions.push_back(newPos);
    }

    if (allSame) return std::nullopt;

    return {{newPositions, pathLength + 1, pathLength + 1 + estimate(map, newPositions)}};
  }
};

struct VectorHash {
  size_t operator()(const std::vector<Coord>& v) const {
    size_t seed = 0;

    for (const auto& [a, b] : v) {
      seed ^= std::hash<size_t>{}(a) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
      seed ^= std::hash<size_t>{}(b) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }

    return seed;
  }
};
struct CompareEstimate {
  bool operator()(const BFSEntryState2& a, const BFSEntryState2& b) const {
    if (a.estimatedLength != b.estimatedLength) return a.estimatedLength > b.estimatedLength;
    return a.pathLength < b.pathLength;
  }
};

int findShortestPathPart2(const Map& map) {
  std::unordered_map<std::vector<Coord>, int, VectorHash> visitedStates;
  std::priority_queue<BFSEntryState2, std::vector<BFSEntryState2>, CompareEstimate> entries;
  entries.push({map.robots, 0, estimate(map, map.robots)});
  visitedStates[map.robots] = 0;

  while (!entries.empty()) {
    BFSEntryState2 entry = entries.top();
    entries.pop();

    if (entry.positions == map.shelters) return entry.pathLength;
    if (entry.pathLength > visitedStates[entry.positions]) continue;

    for (auto dir : {Direction::Up, Direction::Left, Direction::Down, Direction::Right}) {
      auto newState = entry.move(map, dir);
      if (newState == std::nullopt) continue;

      auto it = visitedStates.find(newState->positions);
      if (it == visitedStates.end() || it->second > newState->pathLength) {
        visitedStates[newState->positions] = newState->pathLength;
        entries.push(newState.value());
      }
    }
  }

  throw std::runtime_error("This should not be possible, as the robot must reach some shelter");
}

std::optional<long long> solvePart2([[maybe_unused]] const Input& input) {
  std::vector<std::future<int>> results;
  for (size_t i = 0; i < input.size(); i++) {
    results.push_back(std::async(std::launch::async, findShortestPathPart2, std::cref(input[i])));
  }

  long long totalScore = 1;
  for (auto& result : results) totalScore *= result.get();
  return totalScore;
}

} // namespace

int main(int argc, char** argv) { return aoc::run(argc, argv, parseInput, solvePart1, solvePart2); }
