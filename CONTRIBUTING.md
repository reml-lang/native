# Working on the native libraries

External contributions and general bug reports are not being accepted at this time. Check the [security policy](SECURITY.md) before reporting a security concern.

For maintainers, keep each library usable from its own directory. Describe any C API, ABI, installed target or dependency changes. Add a reproducer, run the library's tests and installed consumer examples, then run the affected [combined builds](docs/build.md). Record the operating system and distinguish compilation from execution.

Keep application-specific changes in the consuming project. Coordinate shared fixes with the maintainer of the pinned copy, including the library path, revision and tests. Do not bundle downloaded SDKs or build outputs.
