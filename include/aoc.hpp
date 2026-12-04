#pragma once

#include <chrono>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>

namespace aoc {

// Runs one part and prints its answer. An empty optional means "not solved yet".
template <typename Input, typename Solver>
void runPart(int part, const Input& input, Solver solve) {
  const auto start = std::chrono::steady_clock::now();
  const auto answer = solve(input);
  const std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start;

  std::cout << "Part " << part << " answer: ";
  if (answer) std::cout << *answer << "  (" << elapsed.count() << " ms)\n";
  else std::cout << "not solved yet\n";
}

// Usage: <binary> <input file> [1|2]. Without a part, both parts run.
template <typename Parser, typename Solver1, typename Solver2>
int run(int argc, char** argv, Parser parse, Solver1 part1, Solver2 part2) {
  const std::string part = argc > 2 ? argv[2] : "";
  if (argc < 2 || (!part.empty() && part != "1" && part != "2")) {
    std::cerr << "Usage: " << argv[0] << " <input file> [1|2]\n";
    return 1;
  }

  std::ifstream file(argv[1]);
  if (!file) {
    std::cerr << "Could not open file " << argv[1] << "\n";
    return 1;
  }

  // Includes reading the file, since the parser pulls from the stream.
  const auto start = std::chrono::steady_clock::now();
  const auto input = parse(file);
  const std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start;
  std::cout << "Parse  (" << elapsed.count() << " ms)\n";

  if (part != "2") runPart(1, input, part1);
  if (part != "1") runPart(2, input, part2);
  return 0;
}

} // namespace aoc
