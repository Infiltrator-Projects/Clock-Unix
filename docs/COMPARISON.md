> These timings describe a prior release. For the current workload see the [benchmark procedure](reference/REBUILD.md).

# Unix Epoch Clock on Linux x86-64

The released C 1.0.12 module occupied 14,472 bytes. The stripped C++20 1.0.13 portable module occupies 13,504 bytes, a reduction of 6.7%. The trained native module occupies 13,504 bytes on this host. Both builds have zero dynamic imports and zero required libraries.

## Portable benchmark

| Operation | Original ns | C++20 ns | Old / new |
| --- | ---: | ---: | ---: |
| Format, default | 232.18 | 175.33 | 1.32× |
| Format, fine request | 255.92 | 159.27 | 1.61× |
| Next tick, default | 4.69 | 4.69 | 1.00× |
| Next tick, fine request | 4.69 | 4.69 | 1.00× |

Each value is the median thread CPU time per call over 15 alternating batches of 30,000 calls. Both modules used the same Common loader, instants and coordinates. Formatting used Australian English and alternated horizontal and vertical layouts. The fine request sets the host precision flag. A clock with fixed units can return the same result for both requests. Ratios greater than one favour the rewrite. Batch times varied on this shared build host. Small differences can be noise. [The raw data](../VALIDATION-RESULTS.json) includes the measured ranges.

## Reproduction

Extract the original module from the [1.0.12 release](https://github.com/Infiltrator-Projects/Clock-Unix/releases/tag/v1.0.12) and check its digest against the [review](FORENSIC-AUDIT.md). Run `make -s benchmark BASELINE="/absolute/path/to/Unix Epoch Clock.so"` in this checkout. The [correctness tests](VALIDATION.md) run separately from the benchmark.
