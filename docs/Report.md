# Campus Compass — Project Documentation

**Name:** An Tran
**Course:** COP3530

---

## Notation

Throughout the analysis:

| Symbol | Meaning |
|---|---|
| `V` | number of vertices (locations) in the graph |
| `E` | number of edges in the graph |
| `S` | number of students currently stored |
| `C` | number of classes loaded from `classes.csv` |
| `k` | number of classes a single student is enrolled in (constrained to `1 ≤ k ≤ 6`) |

**Data structures used (all members of the `CampusCompass` graph class):**

- `graph` — `unordered_map<int, vector<Edge>>`: an adjacency list. Each `Edge` stores `{neighborID, weight, closed}`. Average `O(1)` lookup of a vertex's neighbor list.
- `classes` — `unordered_map<string, Class>`: class code → `Class`, where each `Class` holds an `unordered_set<int>` of enrolled student IDs.
- `students` — `unordered_map<int, Student>`: student ID → `Student`, where each `Student` holds a `set<string>` of enrolled class codes (ordered, so iteration is lexicographic).

Hash-map operations (`find`, `insert`, `erase`, `operator[]`) are `O(1)` average and are treated as such below; the `set<string>` inside a `Student` costs `O(log k)` per operation.

---

## Time Complexity of Each Command

### `insert`  →  `O(k)`
Calls `students.emplace(...)` (`O(1)` average), then iterates the student's `k` class codes, inserting the student ID into each class's `enrolledStudents` set (`O(1)` average each). The dominant term is the loop over `k` classes.
**Worst case: `O(k)`** (≤ `O(6)`, i.e. effectively constant given the constraint).

### `remove`  →  `O(k)`
`students.find` is `O(1)`. The method then iterates the removed student's `k` enrolled classes and erases the student ID from each class's `enrolledStudents` set (`O(1)` average each), then erases the student. Work is proportional to the student's class count.
**Worst case: `O(k)`.**

### `dropClass`  →  `O(k)`
Validates the student and class (`O(1)` average lookups), erases the class from the student's `set<string>` (`O(log k)`) and the student from the class's set (`O(1)`). If the student is left with zero classes, it calls `remove`, which is `O(k)`.
**Worst case: `O(k)`** (dominated by the possible `remove` call).

### `replaceClass`  →  `O(log k)`
Validates the student and both class codes (`O(1)` average). Then performs a fixed number of operations: enroll/unenroll on the student's `set<string>` (`O(log k)` each) and insert/erase on two classes' `enrolledStudents` sets (`O(1)` average each). No loop over the whole data set.
**Worst case: `O(log k)`**, effectively constant.

### `removeClass`  →  `O(m · log k)` ≈ `O(S)` worst case
`classes.find` is `O(1)`. It copies the class's enrolled-student set (call its size `m`, `m ≤ S`), then loops over those `m` students; for each it unenrolls the class from that student's `set<string>` (`O(log k)`) and, if that student now has zero classes, erases the student (`O(1)` average).
**Worst case: `O(m · log k)`**, where `m` is the number of enrolled students; since `m ≤ S` and `k ≤ 6`, this is **`O(S)`** in the worst case.

### `toggleEdgesClosure`  →  `O(N · deg)` ≈ `O(N · V)` worst case
The command parser reads `N` edges and, for each, calls the single-edge toggle. Each toggle validates the edge (`hasDirectEdge`, which scans one vertex's neighbor list) and flips the `closed` flag on both directions of the undirected edge by scanning `graph[v1]` and `graph[v2]`. Scanning a neighbor list costs `O(deg)` where `deg` is that vertex's degree (at most `V-1`).
**Worst case: `O(N · V)`** (for `N` edges, each touching two adjacency lists of up to `V-1` entries). With a bounded degree it is effectively `O(N)`.

### `checkEdgeStatus`  →  `O(deg)` ≈ `O(V)` worst case
Calls `hasDirectEdge` (scans one neighbor list) and then scans `graph[v1]` once to read the edge's `closed` flag.
**Worst case: `O(V)`** (when the vertex's degree approaches `V-1`); effectively `O(deg)`.

### `isConnected`  →  `O((V + E) log V)`
Runs the full Dijkstra helper `shortestTimes` from `v1`, then checks whether `v2`'s distance is not `-1`. The Dijkstra dominates.
**Worst case: `O((V + E) log V)`.**

### `printShortestEdges`  →  `O((V + E) log V + k)`
Validates the student (`O(1)`), runs `shortestTimes` (Dijkstra) once from the residence (`O((V + E) log V)`), then iterates the student's `k` classes in lexicographic order (the `set<string>` is already sorted, so no extra sort) building the output, each lookup `O(1)` average.
**Worst case: `O((V + E) log V + k)`**, dominated by Dijkstra → **`O((V + E) log V)`**.

### `printStudentZone`  →  `O((V + E) log V)`
1. **Shortest paths:** runs Dijkstra from the residence with parent pointers — `O((V + E) log V)`.
2. **Build the zone vertex set:** for each of the `k` reachable classes, walks parent pointers back to the residence. Each path has at most `V` vertices, so collecting the vertices is `O(k · V)`.
3. **MST (Prim's):** runs Prim's over the induced subgraph restricted to the zone vertices using a priority queue — bounded by `O((V + E) log V)`.
Summing the three phases, the two graph traversals dominate.
**Worst case: `O((V + E) log V)`.**

### Extra Credit — `verifySchedule`
**Not implemented in this submission.** _(If you implement it: it would sort the student's `k` classes by start time (`O(k log k)`), then for each consecutive pair run a shortest-path query between their two class locations and compare the travel time against the time gap. Each shortest-path query is `O((V + E) log V)`, and there are `k-1` of them, so the worst case would be `O(k · (V + E) log V)`.)_

---

## What I Learned / What I Would Do Differently

I learned how a single graph representation (a weighted, undirected adjacency list with a per-edge "closed" flag) can serve many different commands — reachability, shortest path, and MST — just by reinterpreting the same structure, and how a two-way link between students and classes keeps both sides consistent during inserts, drops, and removals. If I started over, I would factor out a single lower-level "unlink one student from one class" helper that does *not* auto-delete empty students, and build `dropClass`, `removeClass`, and `replaceClass` on top of it; reusing the higher-level `dropClass` (which deletes a student when their class count hits zero) as a building block caused several bugs where a student disappeared mid-operation. I would also settle the semantics of `isConnected` (direct edge vs. reachability) before writing tests, since changing it later forced a test rewrite.

## Project Difficulty, Intuition, and Overall Thoughts

The project was moderately difficult: the individual algorithms (Dijkstra, Prim's) are standard, but the real challenge was input validation and keeping the student/class/graph structures consistent across every command. The MST-based `printStudentZone` was the least intuitive part, because it required chaining shortest-path parent tracking into a sub-graph and then an MST, so getting the intermediate vertex set right mattered more than the MST itself. Overall it was a strong exercise in combining graph theory with careful data-structure bookkeeping and strict I/O formatting, and the provided visualizer made it much easier to reason about reachability and to design edge-closure test cases.
