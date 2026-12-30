# Unix Epoch Clock

Unix time supplies an integer count anchored at midnight UTC on 1 January 1970. It is widely used for timestamps and elapsed-time arithmetic. This interface accepts microseconds and presents completed POSIX seconds. The count remains independent of the local civil offset.

The InfiltratorOS clock resource `unix` implements the [Unix Epoch Clock reference](docs/reference/README.md). The reference covers the selected historical convention, calculations, numerical limits, worked examples, vocabulary, public interface and sources.

- [Offline reconstruction and independent testing](docs/reference/REBUILD.md)
- [Feature and evidence register](docs/reference/COVERAGE.md)
- [Illustrated reading guide](docs/GUIDE.pdf)
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Unix Epoch Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

Every POSIX day contributes 86400 nominal seconds. A separate leap second label cannot be recovered. Clock adjustments can repeat a value. This count supplies no monotonic ordering guarantee for a running machine.
