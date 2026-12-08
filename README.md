# RepairReplace — C++17 edition

A desktop and command-line port of the original Java Repair vs Replace Decision Helper. Every application source file is C++17; the desktop interface uses GTK3 and Cairo instead of Java Swing/AWT. There is no Java, Python, HTML, browser, JVM or server dependency in the converted application. GTK3 is an external native GUI library, not a Java dependency.

## Build and launch

### Windows (MSYS2 UCRT64)

1. Install MSYS2 from https://www.msys2.org/ and open **MSYS2 UCRT64** (not the plain MSYS shell).
2. Update MSYS2: `pacman -Syu`. If requested, close and reopen UCRT64, then repeat the update.
3. Install the C++ build tools and native GUI library:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-gtk3 mingw-w64-ucrt-x86_64-pkgconf
```

4. Extract this ZIP, open the extracted `RepairReplace_CPP` directory in UCRT64, and run:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/RepairReplaceGUI.exe
```

The command-line edition: `./build/RepairReplaceCLI.exe`. Launch the executables from UCRT64 so that GTK DLLs are on PATH. No Windows executable is prebuilt or bundled; the commands compile it on your machine. The Windows build was not tested in the Linux conversion environment.

### Ubuntu / Debian Linux

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libgtk-3-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/RepairReplaceGUI
```

Run the terminal version with `./build/RepairReplaceCLI`.

### macOS

Install the Xcode command-line tools and Homebrew if not already present, then use:

```bash
brew install gtk+3 cmake pkgconf
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/RepairReplaceGUI
```

The macOS build was not tested in the Linux conversion environment. Use a current C++17-capable compiler with floating-point `std::to_chars` support.

### CLI only (no GUI dependencies)

```bash
cmake -S . -B build-cli -DBUILD_GUI=OFF
cmake --build build-cli
./build-cli/RepairReplaceCLI
```

Or build it directly with GCC/MinGW:

```bash
g++ -std=c++17 -ffp-contract=off src/Main.cpp src/Device.cpp src/CostCalculator.cpp src/EnvironmentalCalculator.cpp src/DecisionReport.cpp -o RepairReplaceCLI
```

### Optional Linux runtime-only build

If GTK3, GDK3, GObject and Cairo shared libraries already exist but the development headers are not installed, an optional small ABI declaration subset enables a Linux build:

```bash
cmake -S . -B build-runtime -DRR_GTK_RUNTIME_ONLY=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-runtime
./build-runtime/RepairReplaceGUI
```

Prefer the normal GTK3 development-header build for regular use. The runtime-only mode is how the Linux GUI was compiled and exercised during conversion.

## Project structure

| Original Java class | C++ counterpart |
| --- | --- |
| Device.java | src/Device.h and Device.cpp |
| CostCalculator.java | src/CostCalculator.h and CostCalculator.cpp |
| EnvironmentalCalculator.java | src/EnvironmentalCalculator.h and EnvironmentalCalculator.cpp |
| CostChart.java | src/CostChart.h and CostChart.cpp |
| RepairReplaceGUI.java | src/RepairReplaceGUI.h and RepairReplaceGUI.cpp |
| Main.java | src/Main.cpp |
| (shared logic extracted from Main/GUI) | src/DecisionReport.h and DecisionReport.cpp |

`CMakeLists.txt` builds the two separate applications (each has its own main function), the shared core, and the tests. `GtkCompat.h` selects official GTK headers normally and contains the optional runtime-only compatibility declarations. Do not compile every .cpp together into a single executable: that would create two main functions.

## Logic retained

- For each lifespan cycle starting strictly before the comparison horizon, charge the entire initial cost and add maintenance only for service years not covered by that cycle's warranty. The last partial cycle still pays full initial cost.
- Repair disposal estimate is always zero, exactly as in the Java model. Replacement includes the original discarded device and another disposal at each replacement strictly before the horizon. The user-defined penalty is multiplied by the disposal count.
- Adjusted cost = financial cost + environmental penalty. Lower cost wins; exact equality is a tie. The GUI includes the independent financial-only result.
- Sensitivity: optimistic repair lifespan = 1.5 times the entered lifespan; expected = the entered lifespan; pessimistic = 0.5 times the lifespan. All other inputs and the replacement cost remain fixed.
- GUI inputs, defaults, text labels, report wording, 850 × 900 initial window, chart labels and bar colors are retained. GTK widgets naturally differ slightly in font rendering, scrollbar styling, and borders compared with Swing. The GUI accepts a positive whole comparison period between 1 and 1000 inclusive.

Intentional defensive differences: the CLI rejects malformed and non-finite input rather than terminating with a Java Scanner exception. Both calculators refuse inputs requiring more than ten million cycles (or a floating-point step that cannot advance), instead of potentially hanging. The finite, ordinary-input calculation order is unchanged. The app uses C locale numeric parsing/formatting to reproduce the original English-language output. No changes were made to the original environmental model's assumptions.

## Default example

| | Repair | Replace |
|---|---:|---:|
| Financial cost | Rs. 6000.00 | Rs. 9500.00 |
| Estimated disposals | 0 | 1 |
| Adjusted cost | Rs. 6000.00 | Rs. 10000.00 |

Recommendation: REPAIR. Sensitivity adjusted repair costs: optimistic Rs. 6000.00, expected Rs. 6000.00, pessimistic Rs. 8000.00. All three recommend REPAIR for the defaults.

## Tests

```bash
ctest --test-dir build --output-on-failure
```

For the CLI-only or runtime-only build, substitute its directory for `build`. `tests/test_core.cpp` exercises the default case, fractional final cycle, full warranty coverage, disposal boundaries, tie/replacement recommendations, decimal formatting and tiny-lifespan guard. `tests/report_probe.cpp` reads repeated ten-value cases in the original input order and emits the complete GUI report (for regression comparison).

Conversion verification: compiled the original supplied Java source, invoked its original GUI comparison method, and compared its report text against the C++ implementation on 157 cases (default, edge cases, and seeded randomized cases). All 157 matched exactly. Also compared the entire CLI output in 20 cases; all matched. Built both C++ executables and ran the desktop GUI on Linux, including the default comparison button callback and chart rendering. Windows/macOS compilation and pixel-perfect cross-platform GUI parity were not verified.
# RepairReplaceCPP
