# mbf13weight: monotone Boolean functions of 13 variables by weight

Exact count of the monotone Boolean functions on 13 variables with exactly k true points, for small k, by growing
every function of weight k by one valid point and removing repeats (May-Aug 2025).

- `gen/main.cpp` + `gen/mbf_stat.hpp`: reads level k (`data/mbf13weight_k.out`, one record = the k true points as
  uint16, 2k bytes) and writes every one-point extension to `data/mbf13weight_{k+1}.bin` (with repeats).
  `./main 0` starts from the empty function. The dimension is `MbfStat(13)` in `mbf_stat.hpp`.
- `sort.c IN OUT K`: in-memory sort + de-duplicate, `.bin` -> `.out`. `external_sort.cpp` (and the older
  `old/external_sort.c`): the same out of core, used for k = 14 (the 55 GB `.bin` does not fit in RAM).
- `src.java/mbf13walk/`: the first (Java) version.

Not optimized (every function is generated once per extra point and then sorted). The data files (81 GB here, 77 GB
on pop-os) were deleted on 2026-12-19; rerun to regenerate.

## Results: number of functions with k true points

| k | functions | records written with repeats |
|---:|---:|---:|
| 1 | 1 | - |
| 2 | 13 | 13 |
| 3 | 78 | 156 |
| 4 | 364 | 936 |
| 5 | 1,573 | 4,576 |
| 6 | 6,435 | 21,021 |
| 7 | 25,597 | 92,664 |
| 8 | 99,957 | 399,113 |
| 9 | 385,528 | 1,690,832 |
| 10 | 1,473,901 | 7,073,352 |
| 11 | 5,595,161 | 29,272,672 |
| 12 | 21,122,608 | 120,010,891 |
| 13 | 79,317,394 | 487,666,764 |
| 14 | 296,417,408 | 1,964,948,284 |

Counts are file size / record size of the de-duplicated `.out` files (k = 14 from pop-os, made with `external_sort`).
