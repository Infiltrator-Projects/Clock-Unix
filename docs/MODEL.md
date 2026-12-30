# Unix Epoch Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

Unix time supplies an integer count anchored at midnight UTC on 1 January 1970. It is widely used for timestamps and elapsed-time arithmetic. This interface accepts microseconds and presents completed POSIX seconds. The count remains independent of the local civil offset.

The result is floor(U/1000000). With truncating integer division subtract one when the signed remainder is negative. Do not subtract 999999 from the most negative input. For a displayed integer N the left endpoint is N×1000000 and the right endpoint is excluded at (N+1)×1000000. Use wider intermediates when reconstructing the outer intervals.
