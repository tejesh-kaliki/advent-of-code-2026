# Advent of Code 2026

Solutions in C++20.

## Daily flow

```sh
make new          # creates the next day from the template
make open         # open the puzzle page
make paste        # copy the example on the page first
make test1        # part 1 on the example
make run1         # part 1 on the full input
make test2        # part 2 on the example
make run2         # part 2 on the full input
```

Commands use the newest day; add `DAY=n` for another one. `make help` lists everything.

If part 2 has a different example, copy it and run `make paste PART=2`.
It is saved as `test_inputs/dayNN_part2.txt` and used by `make test2`.

## Input download

1. Log in to adventofcode.com.
2. In the browser dev tools, copy the value of the `session` cookie.
3. Save it to a file named `.session` in the repo root (gitignored), or export `AOC_SESSION`.

Without it, save each input to `inputs/dayNN.txt` by hand.
`inputs/` is gitignored because Advent of Code asks people not to publish their inputs.

## Layout

```
src/dayNN/main.cpp   one program per day
include/aoc.hpp      shared runner: reads the file, runs the parts, times them
templates/main.cpp   starting point for `make new`
test_inputs/         example inputs
inputs/              full inputs (not committed)
```

Each part returns `std::optional`; `std::nullopt` prints "not solved yet".
For a text answer, change the return type to `std::optional<std::string>`.
