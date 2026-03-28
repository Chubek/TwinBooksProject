# CMake Consumer Example

Build this example against an installed `libatn` prefix:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/your/prefix
cmake --build build -j
./build/cmake_consumer
```
