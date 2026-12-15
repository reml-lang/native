# Moving from a standalone repository

Use the [library list](../README.md) to find the folder under `libraries/`. For example, to use libwindowhost, set the source directory to `libraries/libwindowhost` instead of the root of its old checkout. Use a new build directory. The public headers, C API and installed CMake target names are unchanged.

```sh
cmake -S libraries/libwindowhost -B build/window -DCMAKE_PREFIX_PATH="$PREFIX"
cmake --build build/window
ctest --test-dir build/window --no-tests=error --output-on-failure
cmake --install build/window --prefix "$WINDOW_PREFIX"
```

Set the variables to absolute paths. On macOS, [install libcocoa](build.md) in `PREFIX` first. Pass both prefixes to consumers. For multiple libraries, use the [top-level build](build.md). Pin the repository revision and the library path together. To inspect the exact source tree, run `git rev-parse HEAD:libraries/libwindowhost`.

Previously obtained copies keep their original terms. The [license choice](../LICENSE) applies to the versions in this repository. External libraries and SDKs retain their own licenses.
