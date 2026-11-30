#!/usr/bin/env bash
# Usage: fetch_input.sh <year> <day> <output file>
# Reads the session cookie from $AOC_SESSION, or from .session in the repo root.
set -euo pipefail

year=$1 day=$2 out=$3
root=$(cd "$(dirname "$0")/.." && pwd)

# AoC asks that inputs are downloaded once, not repeatedly.
if [[ -s $out ]]; then
  echo "$out already exists, not downloading again"
  exit 0
fi

session=${AOC_SESSION:-}
if [[ -z $session && -f $root/.session ]]; then
  session=$(tr -d '[:space:]' < "$root/.session")
fi
session=${session#session=}
if [[ -z $session ]]; then
  echo "No session cookie. Put it in .session (see README), or save the input to $out yourself." >&2
  exit 1
fi

mkdir -p "$(dirname "$out")"
tmp=$(mktemp)
trap 'rm -f "$tmp"' EXIT

# The cookie goes through stdin so it does not show up in the process list.
status=$(printf 'cookie = "session=%s"\n' "$session" |
  curl --silent --show-error --config - \
    --user-agent "${AOC_USER_AGENT:-aoc-makefile-fetcher (curl)}" \
    --output "$tmp" --write-out '%{http_code}' \
    "https://adventofcode.com/$year/day/$day/input")

case $status in
  200) mv "$tmp" "$out"; echo "Saved $out ($(wc -l < "$out" | tr -d ' ') lines)" ;;
  404) echo "Day $day is not unlocked yet (HTTP 404)" >&2; exit 1 ;;
  400 | 500) echo "Request rejected (HTTP $status). The session cookie is probably wrong or expired." >&2; exit 1 ;;
  *) echo "Download failed (HTTP $status)" >&2; exit 1 ;;
esac
