#!/usr/bin/env bash
# Usage: run_tests.sh <binary> <padded day> <part>...
#
# Test inputs for day NN:
#   test_inputs/dayNN.txt         main example
#   test_inputs/dayNN_part2.txt   optional: replaces the main example for part 2
#   test_inputs/dayNN/*.txt       optional: any number of extra examples
#
# A matching .expected file holds "<part 1> <part 2>", with "-" to skip a part.
# Without one, the answer is printed but not checked.
set -u

bin=$1
day=$2
shift 2

passed=0 failed=0 unchecked=0

for part in "$@"; do
  main="test_inputs/day$day.txt"
  if [ "$part" = 2 ] && [ -s "test_inputs/day${day}_part2.txt" ]; then
    main="test_inputs/day${day}_part2.txt"
  fi

  for file in "$main" "test_inputs/day$day"/*.txt; do
    [ -s "$file" ] || continue

    want=''
    expected="${file%.txt}.expected"
    if [ -f "$expected" ]; then
      first='' second=''
      read -r first second < "$expected" || true
      if [ "$part" = 1 ]; then want=$first; else want=$second; fi
    fi
    [ "$want" = - ] && continue

    if ! output=$("$bin" "$file" "$part"); then
      echo "FAIL  part $part  $file: program exited with an error"
      failed=$((failed + 1))
      continue
    fi
    got=$(printf '%s\n' "$output" | sed -n "s/^Part $part answer: \(.*\)  (.*)$/\1/p")
    got=${got:-not solved yet}

    if [ -z "$want" ]; then
      echo "----  part $part  $file: $got"
      unchecked=$((unchecked + 1))
    elif [ "$got" = "$want" ]; then
      echo "PASS  part $part  $file: $got"
      passed=$((passed + 1))
    else
      echo "FAIL  part $part  $file: got $got, expected $want"
      failed=$((failed + 1))
    fi
  done
done

if [ $((passed + failed + unchecked)) = 0 ]; then
  echo "No test inputs for day $day. Copy an example, then: make paste"
  exit 1
fi

echo "$passed passed, $failed failed, $unchecked unchecked"
[ "$failed" = 0 ]
