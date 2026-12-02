-- Day 2 in Lean. Run from this folder:
--   lean --run Day02.lean ../test_inputs/day02/obbvb.txt

inductive Waypoints where
    | red
    | orange
    | yellow
    | green
    | blue
    | violet
    deriving Repr, DecidableEq

def position : Waypoints -> Nat
  | .red => 1
  | .orange => 2
  | .yellow => 3
  | .green => 4
  | .blue => 5
  | .violet => 6

theorem position_bounds (w: Waypoints) : 1 ≤ position w ∧ position w ≤ 6 := by
  unfold position
  split <;> decide

def distance (cur dest : Waypoints) : Nat :=
  let curPos := position cur
  let destPos := position dest
    if curPos >= destPos then (destPos + 6) - curPos else destPos - curPos

theorem distance_bounds (cur dest : Waypoints) :
    1 ≤ distance cur dest ∧ distance cur dest ≤ 6 := by
  have h1 := position_bounds cur
  have h2 := position_bounds dest

  unfold distance
  dsimp
  split <;> omega


#guard distance .red .yellow == 2
#guard distance .red .red == 6
#guard distance .green .yellow == 5

def charToWaypoint : Char -> Option Waypoints
  | 'r' => some .red
  | 'o' => some .orange
  | 'y' => some .yellow
  | 'g' => some .green
  | 'b' => some .blue
  | 'v' => some .violet
  | _ => none

def score (cur : Waypoints) : List Waypoints -> Nat
  | [] => 0
  | x :: rest => score x rest + distance cur x

theorem score_le (cur : Waypoints) (wps : List Waypoints) :
  score cur wps ≤ 6 * wps.length := by
  induction wps generalizing cur with
    | nil =>
      unfold score
      omega
    | cons x rest ih =>
      have h1 := distance_bounds cur x
      have h2 := ih x
      unfold score
      simp only [List.length_cons]
      omega


def part1 (program : String) : Option Nat :=
  match program.toList.mapM charToWaypoint with
    | some waypoints => some (score .red waypoints)
    | none => none

def main (args : List String) : IO Unit := do
  let [path] := args | throw <| IO.userError "usage: lean --run Day02.lean <input file>"
  let program := (← IO.FS.readFile path).trimAscii.toString
  match part1 program with
  | some answer => IO.println s!"Part 1 answer: {answer}"
  | none => IO.println "Part 1: not solved yet"

#guard part1 "obbvb" == some 16
#guard part1 "vvvvvv" == some 35
