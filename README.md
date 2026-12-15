# Reml native libraries

[日本語](README.ja.md) · [Build and test](docs/build.md) · [License](LICENSE)

These C libraries provide text layout, drawing, GPU surfaces, game controller input and audio. Each library has its own CMake project. The top-level project builds selected libraries together. Neither path requires the Reml compiler or the IDE.

## First build

On an Apple Silicon Mac with the developer tools and CMake 3.24 or newer, run these commands from the repository root. The default selection uses Core Text and needs no additional SDK.

```sh
cmake -S . -B build/text -DNATIVE_LIBRARIES=textlayout
cmake --build build/text
ctest --test-dir build/text --no-tests=error --output-on-failure
```

## Choose libraries

Set `NATIVE_LIBRARIES` to a quoted, semicolon-separated list of the names below. Use a different build directory for each configuration.

| Selection | Purpose | Requirements |
| --- | --- | --- |
| [textlayout](libraries/libtextlayout/README.md) | Shape a line of UTF-8 text and find cursor positions | Platform text engine |
| [gpusurface](libraries/libgpusurface/README.md) | Attach an EGL surface to a native view | ANGLE headers |
| [draw](libraries/libdraw/README.md) | Render into a pixel buffer or a canvas | Reskia and automatically selected textlayout |
| [gamehost](libraries/libgamehost/README.md) | Receive frame and controller events and play sounds | Platform frameworks |
| [audiohost](libraries/libaudiohost/README.md) | Stream PCM through a system or virtual device | miniaudio 0.11.26 |
| [audiomix](libraries/libaudiomix/README.md) | Mix voices and process WAV data | miniaudio 0.11.26 |

Selecting `draw` and `gpusurface` together adds the Ganesh bridge. Selecting both audio libraries links one miniaudio implementation. See [build configurations and tests](docs/build.md) for the required inputs. The individual library guides are in Japanese.

## Scope and licensing

The combined configurations have been tested on macOS arm64. Other platforms have not been verified for this integration. This repository contains source code. External SDKs and prebuilt libraries are not included.

Choose [MIT](LICENSE-MIT) or [Apache-2.0](LICENSE-APACHE) for the original work. Third-party components retain their own terms. The [virtual gamepad test](tests/gamepad.m) comes from [Reml](https://github.com/reml-lang/reml/blob/45611fef4e2987e9936b62353907e3b9b65cb287/libraries/native/tests/gamepad.m).
