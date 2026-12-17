# CampusRoute Build and Test Status

## Verified in the build environment

- Core C++17 library compiled with GCC 14.2.0 using `-Wall -Wextra -Wpedantic`.
- CMake configured and built the core-only test target successfully.
- CTest result: 1/1 test executable passed.
- Assertions cover graph vertex/path insertion, duplicate rejection, BFS, DFS, Dijkstra minimum-distance selection, hash lookup, merge sort, priority-heap dispatch, circular shuttle cycling, linked stack, doubly linked list, BST insert/find/delete, location deletion/index rebuild, sample data loading, and save/load round-trip.

## Not verified in this environment

- The Qt 6 graphical executable could not be compiled or launched here because Qt 6 Widgets is not installed in this build environment.
- Build the GUI on Windows using the matching MSYS2 UCRT64 Qt 6 packages and the instructions in `docs/BUILD_WINDOWS.md`.
- GUI interactions should be manually checked on the target laptop using `docs/TEST_PLAN.md`.

This report intentionally distinguishes tested C++ core functionality from the Qt GUI build that still needs to be run on the target Windows machine.
