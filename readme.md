# Campus Compass

A C++ project for COP3530 (Data Structures & Algorithms). Campus Compass ingests
campus/course data from CSV files, builds a graph-style model from it, and
processes a stream of text commands against that model.

> **Learning setup:** This repo also ships an AI learning toolkit under `.github/`
> (prompts, skills, and instructions). Its documentation lives in
> [`docs/LEARNING_TOOLKIT.md`](docs/LEARNING_TOOLKIT.md).

---

## Project Layout

```
Campus-Compass/
├── src/
│   ├── main.cpp            # Entry point: loads CSVs, reads commands from stdin
│   ├── CampusCompass.h     # CampusCompass class declaration
│   └── CampusCompass.cpp   # CampusCompass class implementation
├── test/
│   ├── test.cpp            # Catch2 unit / end-to-end tests
│   └── catch/              # Amalgamated Catch2 (local copy)
├── data/
│   ├── classes.csv         # Class/node data
│   └── edges.csv           # Edge/relationship data
├── CMakeLists.txt          # Build config (fetches Catch2 v3.5.2)
└── .devcontainer/          # Dev container (C++ toolchain + Catch2)
```

## The CampusCompass Class

The public interface in `src/CampusCompass.h`:

| Member | Purpose |
|---|---|
| `CampusCompass()` | Construct and initialize the model. |
| `bool ParseCSV(const string &edges_filepath, const string &classes_filepath)` | Load the graph from `data/edges.csv` and `data/classes.csv`. Returns whether parsing succeeded. |
| `bool ParseCommand(const string &command)` | Parse and execute a single command line. Returns validity. |

`main.cpp` reads an integer line count from stdin, then that many command lines,
feeding each to `ParseCommand`.

## Building

Requires CMake 3.22+ and a C++17 compiler. Catch2 v3.5.2 is fetched
automatically by CMake, and `data/` is copied into the build directory so
runtime paths like `data/edges.csv` resolve.

```bash
cmake -S . -B build
cmake --build build
```

This produces two executables in `build/`:

- `Main`  — the program (reads commands from stdin)
- `Tests` — the Catch2 test suite

> **Note:** the build uses `-Wall -Werror` to match the Gradescope grader, so
> warnings are treated as errors. Edit `CMakeLists.txt` if you want to relax this
> locally.

## Running

```bash
# Run the program (type the line count, then commands)
./build/Main

# Or pipe input in
echo "1
insert \"Student A\" 10000001 1 1 COP3502" | ./build/Main
```

## Testing

```bash
# Run all tests via CTest
cd build && ctest

# Or run the test binary directly for detailed output
./build/Tests
```

Tests are written with [Catch2 v3](https://github.com/catchorg/Catch2). The
starter `test/test.cpp` contains intentionally failing placeholder tests
(marked `// fix me!`) plus an end-to-end example — replace these with the tests
required for the assignment.

## License

Course project. See your course policy for distribution and academic-integrity
rules.
