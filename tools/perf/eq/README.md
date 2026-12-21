# Equality checks of the perf branch

Each file compares the b1107 form of a hot function with the faster form, bit for bit, on random and edge inputs.
Build with an x64 MSVC environment from this folder: `cl /O2 /EHsc /std:c++20 /I../../../src/x64/clean /I../../../src/x64 /I../../.. NAME.cpp`, then run NAME.exe (exit 0 = equal).

* classify_eq.cpp: own/hot_node.h `classify` (four planes at a time) against the plane-by-plane loop, 4 million cases with NaN, infinities and denormals. A wrong bit mask (0x33 -> 0x31) gives 66,442 differences.
* ocean_eq.cpp: the cell and rest of `sampleGrid` (own/ocean/spectrum.cpp) and the ring triangles of `writeRings` (own/ocean/field.cpp) as copies of both forms. Equal except the sign bit of a NaN coordinate when a ring's radius is itself NaN.

The job pool has its own stress test: src/x64/clean/tests/frame_queue_test.cpp (one million rounds; a skipped job stops it at once).
