# Build and test

Use CMake 3.24 or newer and a C17 compiler. Run from the repository root. Use absolute paths for the SDK variables below. Set `-DBUILD_TESTING=OFF` for a library-only build.

## Platform libraries

```sh
cmake -S . -B build/core -DNATIVE_LIBRARIES="textlayout;gamehost"
cmake --build build/core
ctest --test-dir build/core --no-tests=error --output-on-failure
```

The tests check cursor motion across combining characters and PCM wave parsing. The virtual gamepad test requires a logged-in macOS 14 or newer desktop session. It checks button transitions, disconnect, reconnect and handler removal without a physical controller.

## Drawing

Use [Reskia](https://github.com/dolphilia/reskia) with the [source revision used for integration](https://github.com/dolphilia/reskia/tree/579b026e0c95cffa439bdd646de0e97a41c50ddb) or a compatible build. Set `RESKIA_SOURCE_DIR` to the directory containing `capi/` and `RESKIA_BUILD_DIR` to the directory containing the shared library. Ensure that its runtime dependencies can be loaded.

```sh
cmake -S . -B build/cpu -DNATIVE_LIBRARIES=draw \
  -DRESKIA_SOURCE_DIR="$RESKIA_SOURCE_DIR" -DRESKIA_BUILD_DIR="$RESKIA_BUILD_DIR"
cmake --build build/cpu
ctest --test-dir build/cpu --no-tests=error --output-on-failure
```

The CPU tests check row padding, pixel colors and rendered text. For macOS GPU rendering, use a Ganesh/GLES build of Reskia and matching [ANGLE headers and libraries](https://github.com/google/angle/tree/c5bf49e78850a5335a8fa2a7bfb53b559fbfc927). Set `ANGLE_INCLUDE_DIR` to the parent of `EGL/`, `GLES3/` and `KHR/`. Keep the matching GLES library available to the runtime.

```sh
cmake -S . -B build/gpu -DNATIVE_LIBRARIES="draw;gpusurface" \
  -DRESKIA_SOURCE_DIR="$RESKIA_SOURCE_DIR" -DRESKIA_BUILD_DIR="$RESKIA_BUILD_DIR" \
  -DANGLE_INCLUDE_DIR="$ANGLE_INCLUDE_DIR" -DANGLE_EGL_LIBRARY="$ANGLE_EGL_LIBRARY"
cmake --build build/gpu
ctest --test-dir build/gpu --no-tests=error --output-on-failure
```

The EGL lifecycle test uses a test library. On macOS, specifying the path to ANGLE's `libEGL.dylib` also enables `draw_metal`, which uses a Metal layer and reads back a red pixel. This test requires a graphical session and a working GPU. Omitting the path builds the bridge without running the hardware test.

## Audio

Place [miniaudio.h](https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h) and its [LICENSE](https://github.com/mackron/miniaudio/blob/0.11.26/LICENSE) in `MINIAUDIO_DIR`. Configuration verifies both files against the pinned SHA-256 values for 0.11.26. The selected license for miniaudio is MIT-0.

```sh
cmake -S . -B build/audio -DNATIVE_LIBRARIES="audiohost;audiomix" \
  -DMINIAUDIO_DIR="$MINIAUDIO_DIR"
cmake --build build/audio
ctest --test-dir build/audio --no-tests=error --output-on-failure
```

The joint test renders a stereo pulse through a virtual device. No microphone or physical output is required. For a standalone build, use the individual library as the source directory, for example `cmake -S libraries/libaudiomix -B build/mix -DMINIAUDIO_DIR="$MINIAUDIO_DIR"`. Each standalone build supplies its own miniaudio implementation. Use the top-level build when linking the two together.

## Desktop libraries on macOS

Use a logged-in desktop session. Build [libcocoa at the tested revision](https://github.com/dolphilia/libcocoa/tree/2148a91b2f9530eeefd5011072951de15d933835) separately. Set `COCOA_SOURCE` to its checkout and `PREFIX` to an absolute install directory.

```sh
cmake -S "$COCOA_SOURCE" -B build/cocoa -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0
cmake --build build/cocoa
cmake --install build/cocoa --prefix "$PREFIX"
cmake -S . -B build/input -DNATIVE_LIBRARIES="windowhost;imebridge" \
  -DCMAKE_PREFIX_PATH="$PREFIX" -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0
cmake --build build/input
ctest --test-dir build/input --no-tests=error --output-on-failure
```

The joint test binds the input method client to the window's input view, focuses it and detaches it. For the interactive AppKit self-test, also set `IME_BUILD_EXAMPLES=ON`, `IME_BUILD_TESTS=ON` and `IME_TEST_MACOS_GUI=ON`. Bring the test window to the front if needed.

Select `uisurface` with `UISURFACE_MACOS=ON` for native presentation. The macOS accessibility adapter needs `ACCESSIBILITYBRIDGE_MACOS=ON` and `accesskit_DIR` pointing to the extracted [AccessKit C 0.23.0](https://github.com/AccessKit/accesskit-c/releases/tag/0.23.0) package. The portable accessibility core does not require AccessKit. See the [library guide](../libraries/libaccessibilitybridge/README.md) for platform requirements.

## Saving and monitoring files

```sh
cmake -S . -B build/files -DNATIVE_LIBRARIES="atomicwrite;pathwatch" \
  -DCMAKE_PREFIX_PATH="$PREFIX" -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0
cmake --build build/files
ctest --test-dir build/files --no-tests=error --output-on-failure
```

On macOS, atomicwrite uses the external `libcocoa::darwin_files` target. On Linux and Windows, select `atomicwrite` alone and omit the macOS options. Only macOS offers `pathwatch`. The combined build runs a basic save test. Run the [standalone suite](../libraries/libatomicwrite/README.md) for fault and concurrent access tests.
