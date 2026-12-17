# Core-only tests: do not require Qt. Run from project root in PowerShell.
$ErrorActionPreference = 'Stop'
cmake -S . -B build-core -DCAMPUSROUTE_BUILD_GUI=OFF -DCAMPUSROUTE_BUILD_TESTS=ON
cmake --build build-core
ctest --test-dir build-core --output-on-failure
