# Advent of Code 2026 🦌🔔
This repo contains my solutions for different years:
- 2023 solutions in Golang [here](./2023/).
- 2024 solutions in Rust [here](./2024/).
- 2025 solutions in C [here](./2025/).

Current year is being done using C (GNU23).

## Days, stars and solutions 
> Benchmarks are run on an "13th Gen Intel(R) Core(TM) i5-1335U CPU".

| Day | Solution | Stars | Parse benchmark | Part 1 benchmark | Part 2 benchmark |
|-----|----------|-------|-------------------|-----------------|------------------|
| [Day 1:](https://adventofcode.com/2026/day/1) Dusty Shed | [Here](./2026/solutions/day01.c) | ⭐⭐ | 26µs | 21µs | 16ns |
| [Day 2:](https://adventofcode.com/2026/day/2) Fulminating Farmland | [Here](./2026/solutions/day02.c) | ⭐⭐ | 19ns | 4µs | 69µs |
| [Day 3:](https://adventofcode.com/2026/day/3) Foggy Forest | [Here](./2026/solutions/day03.c) | ⭐⭐ | 8µs | 109µs | 15ms |
| [Day 4:](https://adventofcode.com/2026/day/4) Perilous Pier | [Here](./2026/solutions/day04.c) | ⭐⭐ | 129µs | 196µs | 570µs |
| [Day 5:](https://adventofcode.com/2026/day/5) Rhythmic Factory | [Here](./2026/solutions/day05.c) | ⭐⭐ | 619ns | 10µs | 828µs |
| [Day 6:](https://adventofcode.com/2026/day/6) Obscured Airfield | [Here](./2026/solutions/day06.c) | ⭐⭐ | 87µs | 148µs | 25ns |
| [Day 7:](https://adventofcode.com/2026/day/7) Lava Flows | [Here](./2026/solutions/day07.c) | ⭐ | 80µs | 7µs | - |

## Run it yourself
### Run a day
While being at the [2026](./2026/) directory:
```
make build
./aoc --day=<N> [--sample] [--bench=<N>]
```
> --day=\<N\>: Day to run `(1-25)`.

> --sample: Optional. If set, the input file will be the `sample.txt` located in the [inputs](./2026/inputs) folder.

> --bench=\<N\>: Optional. If set, runs the puzzle `N` times and outputs only the average execution times.

#### Example output
![Output screenshot](https://github.com/user-attachments/assets/979c7140-057b-4b7c-a6bd-64df2f41209b)
