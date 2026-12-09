# 🎄 Advent of Code 2026

*by Matthias Sars, <https://www.matthiassars.eu>*

My solutions for [Advent of Code 2026](https://adventofcode.com/2026), written in C++23.

## Instructions

### Running

The Makefile expects input files at `./inputs/<day>.txt`, where `<day>` consists of two digits, e.g. `./inputs/07.txt`.

Run it with `make run-<day>`, e.g. `make run-07`. Two lines should be printed: the answer for part 1 and the answer for part 2.

### Running Tests

For testing, the Makefile expects test input files at `./inputs/test<day>-<part>-*.txt`, where `<part>` can be either `1` or `2` and `*` can be anything, e.g. `./inputs/test07-2-0.txt`.

Run it with `make test-<day>-<part>`, e.g. `make test-07-2`.

### Dependencies

Day 7 uses the library [Eigen](https://libeigen.gitlab.io/) for part 2.
