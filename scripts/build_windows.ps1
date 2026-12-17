# Run this script from the CampusRoute project root after installing Qt 6,
# CMake and Ninja through the MSYS2 UCRT64 environment.
$ErrorActionPreference = 'Stop'
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH='C:/msys64/ucrt64'
cmake --build build
Write-Host "Build complete. Run with: .\build\CampusRoute.exe" -ForegroundColor Green
