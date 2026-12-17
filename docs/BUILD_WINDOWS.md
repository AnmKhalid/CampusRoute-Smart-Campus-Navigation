# Build on Windows (MSYS2 UCRT64 + Qt 6)

Your existing GCC is from MSYS2 UCRT64. Use the matching UCRT64 Qt package/toolchain rather than mixing unrelated MinGW builds.

## 1. Install Qt 6 and CMake in MSYS2

Open **MSYS2 UCRT64** terminal (not the MSYS shell) and run:

```bash
pacman -Syu
```

If the terminal closes after updating, reopen **MSYS2 UCRT64**, then run:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

## 2. Configure and build

In the UCRT64 terminal, change directory to the project folder. Example:

```bash
cd /e/BESE/BESE\ MCS/5th\ semester/3RD\ SEMESTER/DSA/CampusRoute
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=/ucrt64
cmake --build build
```

Run the application:

```bash
./build/CampusRoute.exe
```

The build copies the sample `data` folder beside the executable.

## 3. Build tests without Qt (optional)

If you want to compile and run only the core algorithm tests:

```bash
cmake -S . -B build-core -G Ninja -DCAMPUSROUTE_BUILD_GUI=OFF -DCAMPUSROUTE_BUILD_TESTS=ON
cmake --build build-core
ctest --test-dir build-core --output-on-failure
```

The project uses C++17. Do not use a Qt binary built for a different compiler toolchain than the GCC in your UCRT64 environment.
