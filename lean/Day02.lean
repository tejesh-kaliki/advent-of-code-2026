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

theorem position_bounds (w : Waypoints) : 1 ≤ position w ∧ position w ≤ 6 := by
  unfold position
  split <;> decide

def distance (cur dest : Waypoints) : Nat :=
  let curPos := position cur
  let destPos := position dest
    if curPos >= destPos then (destPos + 6) - curPos else destPos - curPos

theorem distance_bounds (cur dest : Waypoints) : 1 ≤ distance cur dest ∧ distance cur dest ≤ 6 := by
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

theorem score_le (cur : Waypoints) (wps : List Waypoints) : score cur wps ≤ 6 * wps.length := by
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

def best (waypoints : List Waypoints) : Nat :=
  let last_waypoint := ((waypoints.map position).filter (· != 1)).min?
  match last_waypoint with
  | none => (waypoints.length * 6)
  | some x => ((waypoints.length - 1) * 6 + x - 1)

def wraps_any (cur : Waypoints) (waypoints : List Waypoints) : Nat :=
  match waypoints with
  | [] => 0
  | x :: rest => wraps_any x rest + (if position x > position cur then 0 else 1)

def wraps (waypoints : List Waypoints) : Nat :=
  wraps_any .red waypoints

def final_any (cur : Waypoints) (waypoints : List Waypoints) : Waypoints :=
  waypoints.getLastD cur

def final (waypoints : List Waypoints) : Waypoints :=
  final_any .red waypoints

#guard final_any .red [.violet, .orange] == .orange

#guard final_any .violet [] == .violet

theorem score_eq (cur : Waypoints) (wps : List Waypoints) :
    score cur wps + position cur = 6 * (wraps_any cur wps) + position (final_any cur wps) := by
  induction wps generalizing cur with
  | nil =>
    unfold score final_any wraps_any
    simp only [List.getLastD_nil]
  | cons x rest ih =>
    have h1 := ih x
    have h2 := position_bounds cur
    unfold final_any at h1
    unfold wraps_any score final_any distance
    simp only [List.getLastD_cons]
    split <;> split <;> omega

theorem wraps_le (cur : Waypoints) (wps : List Waypoints) : wraps_any cur wps ≤ wps.length := by
  induction wps generalizing cur with
  | nil => simp [wraps_any]
  | cons x rest ih =>
    have h1 := ih x
    unfold wraps_any
    split <;> simp <;> omega

theorem min_perm (a b : List Nat) (h : a.Perm b) : a.min? = b.min? := by
  cases ha : a.min? with
  | none =>
    rw [List.min?_eq_none_iff] at ha
    subst ha
    rw [<- h.nil_eq]
    rfl
  | some m =>
    rw [List.min?_eq_some_iff] at ha
    symm
    rw [List.min?_eq_some_iff]
    constructor
    · rw [h.mem_iff] at ha
      exact ha.1
    · intro x hx
      rw [<- h.mem_iff] at hx
      exact ha.2 x hx

theorem best_perm (w1 w2 : List Waypoints) (h : w1.Perm w2) : best w1 = best w2 := by
  have h1 := h.length_eq
  have h2 := h.map position
  have h3 := h2.filter (· != 1)
  have h4 := min_perm _ _ h3
  unfold best
  simp
  rw [h4]
  split <;> omega

theorem all_red_filter (wps : List Waypoints) (h : ¬∃ x ∈ wps, x ≠ .red) :
    (wps.map position).filter (· != 1) = [] := by
  rw [List.filter_eq_nil_iff]
  intro n hn
  rw [List.mem_map] at hn
  obtain ⟨x, hx, hxn⟩ := hn
  simp
  by_cases hc : x = .red
  · simp [position] at hxn
    subst hc
    simp at hxn
    exact hxn.symm
  · exact absurd ⟨x, hx, hc⟩ h

theorem non_red_filter (wps : List Waypoints) (h : ∃ x ∈ wps, x ≠ .red) :
    (wps.map position).filter (· != 1) ≠ [] := by
  obtain ⟨x, hx, hr⟩ := h
  simp [position]
  refine ⟨x, hx, ?_⟩
  cases x <;> simp
  simp at hr

theorem wraps_red (wps : List Waypoints) (h : ∃ x ∈ wps, x ≠ .red) :
    wraps_any .red wps + 1 ≤ wps.length := by
  induction wps with
  | nil => simp at h
  | cons x rest ih =>
    by_cases hx : x = .red
    · subst hx
      simp at h
      have h2 := ih h
      unfold wraps_any
      simp
      exact h2
    · unfold wraps_any position
      simp
      have hw := wraps_le x rest
      cases x
      · simp at hx
      all_goals exact hw

theorem wrap_is_non_increasing (cur : Waypoints) (wps : List Waypoints)
    (h : wraps_any cur wps = wps.length) :
    position (final_any cur wps) ≤ position cur ∧
      ∀ z ∈ wps, position (final_any cur wps) ≤ position z := by
  induction wps generalizing cur with
  | nil =>
      unfold final_any
      simp
  | cons x rest ih =>
      simp only [final_any, List.getLastD_cons]
      simp only [final_any] at ih
      simp only [wraps_any, List.length_cons] at h
      have hw := wraps_le x rest
      split at h
      · omega
      simp at h
      have hx := ih x h
      constructor
      · omega
      · intro y
        simp
        rw [<- List.getLastD_eq_getLast?]
        intro hy
        cases hy with
        | inl heq =>
            subst heq
            omega
        | inr hmem =>
            have hx2 := hx.2 y hmem
            omega

theorem final_le_least_non_red (z : Waypoints) (wps : List Waypoints)
    (h : wraps_any .red wps + 1 = wps.length) (h2 : z ∈ wps ∧ z ≠ .red) :
    position (final_any .red wps) ≤ position z := by
      induction wps with
      | nil => simp at h
      | cons x rest ih =>
          simp only [final_any, List.getLastD_cons]
          simp only [wraps_any] at h
          split at h
          · simp at h
            have hw := wrap_is_non_increasing x rest h
            simp only [final_any] at hw
            cases List.mem_cons.mp h2.1 with
            | inl heq =>
              subst heq
              exact hw.1
            | inr hmem => exact hw.2 z hmem

          simp at h
          rename_i hnot
          have hx : x = .red := by
            cases x <;> simp [position] at hnot <;> rfl

          simp [hx] at *
          obtain ⟨hz, hne⟩ := h2
          simp [hne] at hz
          simp [final_any] at ih
          exact ih h hz hne

theorem score_le_best (wps : List Waypoints) : score .red wps ≤ best wps := by
  have h1 := score_eq .red wps
  unfold best
  by_cases h : ∃ x ∈ wps, x ≠ .red
  · have hr := non_red_filter wps h
    simp
    split
    · rename_i hm
      rw [List.min?_eq_none_iff] at hm
      exact absurd hm hr
    · rename_i n hm
      rw [List.min?_eq_some_iff] at hm
      have hmem := hm.1
      rw [List.mem_filter, List.mem_map] at hmem
      obtain ⟨⟨y, hy, hpos⟩, hne⟩ := hmem
      have n_bounds := position_bounds y
      simp at hne
      by_cases hw : wraps_any .red wps + 1 = wps.length
      · rw [hpos] at n_bounds
        have hpb := position_bounds (final_any .red wps)
        have hrv : position .red = 1 := by
          unfold position
          simp
        have key : position (final_any .red wps) ≤ n := by
          rw [<- hpos]
          apply final_le_least_non_red
          · exact hw
          · have hy_ne : y ≠ .red := by
              intro hred
              rw [hred] at hpos
              rw [hrv] at hpos
              omega
            exact ⟨hy, hy_ne⟩
        rw [hrv] at h1
        simp
        omega
      · have hwr := wraps_red wps h
        have hpb := position_bounds (final_any .red wps)
        omega
  · have hr := all_red_filter wps h
    rw [hr]
    simp
    have hs := score_le .red wps
    omega

theorem best_is_upper_bound_for_all_reordering (w1 w2 : List Waypoints) (h : w1.Perm w2) :
    score .red w1 ≤ best w2 := by
  have h1 := score_le_best w1
  rw [<- best_perm w2 w1 h.symm] at h1
  exact h1

def part2 (program : String) : Option Nat :=
  match program.toList.mapM charToWaypoint with
  | some waypoints => best waypoints
  | none => none

def main (args : List String) : IO Unit := do
  let [path] := args | throw <| IO.userError "usage: lean --run Day02.lean <input file>"
  let program := (← IO.FS.readFile path).trimAscii.toString
  match part1 program with
  | some answer =>
    IO.println s!"Part 1 answer: {answer}"
  | none =>
    IO.println "Part 1: not solved yet"
  match part2 program with
  | some answer =>
    IO.println s!"Part 2 answer: {answer}"
  | none =>
    IO.println "Part 2: not solved yet"

#guard part1 "obbvb" == some 16

#guard part1 "vvvvvv" == some 35

#guard part2 "rybryb" == some 32

#guard part2 "vrvbvg" == some 33

#guard part2 "groovyyoyo" == some 55

#guard part2 "roygbvroygbvroygbv" == some 103

#guard part2 "rrr" == some 18 -- all red

#guard part2 "ov" == some 7 -- tells min and max apart

#guard part2 "rx" == none -- invalid character
