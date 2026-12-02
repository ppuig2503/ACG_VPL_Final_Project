# ACG_RayTracing
# Advanced Computer Graphics Ray Tracing Part

## Run and configure the final project

The Cornell Box renderer supports Virtual Point Lights (VPL), Next Event
Estimation (NEE) and Pure Path Tracing (PPT). On Windows, build and run from
the repository root in PowerShell:

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\ACG.exe --help
.\build\Release\ACG.exe --show-config --grouped-visibility
.\build\Release\ACG.exe --grouped-visibility
```

In Visual Studio, select **Release** before running. For a single-config
CMake generator, configure with `-DCMAKE_BUILD_TYPE=Release`.

| Argument | Scene and render |
|---|---|
| `--exact-visibility` | Test 1. Blue glossy sphere, exact VPL visibility, 250 light paths, 32 SPP. |
| `--nee` | Test 2. Blue glossy sphere, NEE, 2,300 SPP. |
| `--grouped-visibility` | Test 3. Same settings as test 1, with grouped visibility. |
| `--compare-visibility` | Test 4. Exact and grouped visibility on the same VPLs, 180 × 128, 1,024 paths, 1 SPP. |
| `--test-5` | Glass sphere, PPT, 4,096 SPP. |
| `--test-6` | Glass sphere, NEE, 4,096 SPP. |
| `--test-7` | Glass sphere, exact VPL visibility, 250 paths, 32 SPP. |
| `--reduced-paths` | Blue glossy sphere, grouped VPL visibility, 125 paths, 32 SPP. |
| `--reduced-spp` | Blue glossy sphere, grouped VPL visibility, 250 paths, 16 SPP. This is the default. |
| `--nee-pilot` | Blue glossy sphere, NEE, 32 SPP. Prints timing only. |
| `--custom` | Uses the `customSettings` block in [src/main.cpp](src/main.cpp). |

Presets use **720 × 512** and a camera depth limit of **4** unless stated
otherwise. The VPL presets use a maximum of **4 surface hits per light path**
and **`G_max = 0.1`**. Grouping uses **4 × 4 pixel tiles**, a maximum
distance of **0.15 world units** to the representative on the same shape,
and a minimum normal dot product of **0.99**.

To set up a new run:

1. In the **Render configuration** block in `src/main.cpp`, edit
   `customSettings`. Choose the integrator, sphere material, resolution,
   SPP and camera depth. For VPL, also set the number and depth of the light
   paths, the geometric clamp and the visibility mode.
2. Set `defaultMode` to `"--custom"` to run it from the IDE without arguments,
   or pass `--custom` in the terminal. Rebuild in Release after editing.
3. Use `--show-config --custom` to check the settings without rendering.
   The same command accepts any preset name.
4. Run from the directory where you want the images. A regular render writes
   `output.bmp` and `output.exr` and overwrites files with those names. Copy
   them before the next run to keep a comparison.

SPP counts camera evaluations per pixel and mainly controls direct-light
noise for the current VPL camera. Light paths generate a shared set of VPLs
once per render and affect indirect illumination. `FINAL_TIME(s)` includes
VPL generation when applicable and excludes file writing.

The comparison mode generates the VPLs once and disables direct-light
sampling in both passes. It reports per-pass time, shadow rays, linear RGB
RMSE and relative L2 error against the exact VPL image. It prints metrics
without writing images. Separate normal runs draw fresh random samples.
The comparison measures the effect of grouping on VPL visibility. The
glass caustic on the receiving floor remains a limitation of the VPL
estimator used here.

## Build Guide:
 
Clone and initialize the repository 

The framework provided is compatible with all operating systems.
The steps for each platform are mandatory to be able to build the framework.
The mandatory C++ IDEs are the following:

* MS Visual Studio Community (Windows)
* XCode (Mac)
* Visual Studio Code (Linux, optional for other platforms)

Detailed installation information can be seen below.

## Windows

MS Visual Studio Community can be downloaded from [here](https://visualstudio.microsoft.com/es/free-developer-offers/). Make sure you select **"Desktop Development with C++"**.

In addition you need to install *CMake* which can be downloaded from [here](https://cmake.org/download/). Select "Windows x64 Installer" for the last version. Remember to set **"Add CMake to PATH"** when asked while installing, otherwhise you won't be able to call CMake from the terminal.

Once you have all required open a Windows Terminal, go to the project folder and do this steps:
```console
cd ACG_RayTracing

mkdir build

cd build

cmake ..

```

This will generate a Visual Studio project inside the folder ``build/`` (.sln) that you can use to compile and debug the framework.

### How to solve errors in Windows build

> [!Caution]
> CMake: The C Compiler is not able to compile a simple test program

This may happens because the path of the project is too long. Try to clone the project in a less deep directory and build again. If the error persist, open the file CMakeLists.txt and add the following code in the second line of the file:
```console
set(CMAKE_TRY_COMPILE_TARGET_TYPE "STATIC_LIBRARY")
```

## Mac

You need XCode installed in your system (you may need to update MacOS version), Homebrew to install the missing libraries and also *CMake*. 

To install Homebrew open a terminal and run this command:
```console
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

Continue by installing *cmake* using this command:
```console
brew install cmake
```

Once you have all required open a MacOS Terminal, go to the project folder and do this steps:
```console
mkdir build && cd build
cmake -G "Xcode" ..
```

This will generate a XCode project inside the folder ``build/`` that you can use to compile and debug the framework.

### How to solve errors in Mac build

If this process leads to cmake errors, run this command an try again:
```console
sudo xcode-select --reset
```

If the error says that it cannot find C/C++ compilers, find them using:
```console
xcrun -find c++
xcrun -find cc
```

Then, try to build again (inside the build directory) specifying the paths:
```console
cmake -D CMAKE_C_COMPILER="<Path_of_C_compiler>" -D CMAKE_CXX_COMPILER="<Path_of_C++_compiler>" -G Xcode ..
```

## Linux

Install *cmake* and needed libraries using this command:
```console
sudo apt install cmake
sudo apt install build-essential
sudo apt install -y libglu1-mesa-dev freeglut3-dev mesa-common-dev libgl1-mesa-dev
```

Once you have all required open a Linux Terminal, go to the project folder and do this steps:
```console
mkdir build && cd build
cmake ..
```

This will generate a Makefile inside the folder ``build/`` that you can use to compile framework.

Use ``make`` to compile. You can speed-up compilation using more threads with ``-j(num threads)``, for example: ``make -j8``.

### Visual Studio Code (Linux, optional for other platforms)

After installing all the libs for your platform, if you need a more light weight IDEs which can be used in any platform (included Linux), this is your better option.

Visual Studio Code can be downloaded for each platform [here](https://code.visualstudio.com/download).

#### Configuring VSCode

After the VSCode and the requirements for each platform are installed **(the steps for each platform are mandatory!)**, the following extensions are needed to work with C++ code:

```
C/C++
C/C++ Extension Pack
C/C++ Themes
Cmake Tools
```

Check [this link](https://gourav.io/blog/setup-vscode-to-run-debug-c-cpp-code) to learn how to debug the framework in Visual Studio Code.

First, open the project folder where the CMakeLists.txt is located, then open the CMake tab on the left, configure and build the project.

