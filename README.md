# Library Manager

A small C++17 console application for managing a library's book collection.

## Features

- Add a book with an integer ID, title, and author
- Display all books and their availability
- Search for a book by ID
- Issue an available book and return an issued book

## Build and run

From the repository root, build a release executable with GCC:

```sh
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o library
./library
```

On Windows, use `-o library.exe` and run `.\library.exe`.

The program keeps its collection in memory for the current run; it does not
persist books after exiting.

## Git workflow

The project history uses `main`, `feature/search`, `feature/issue-return`, and
`fix/invalid-id`. Feature work is merged to `main` and marked with the release
tags `v1.0.0`, `v1.1.0`, `v1.2.0`, and `v1.2.1`.

## Reflection

Separate branches let me develop and review each feature without mixing
unfinished work into the stable `main` branch. They also make the history easier
to understand: each branch records the purpose and progression of one change.

The merge conflict showed me that Git can combine changes automatically only
when edits do not overlap. Both branches changed the same menu section, so Git
needed a person to choose how the options fit together. I resolved it by keeping
all menu actions, then tested the merged program to ensure neither feature was
lost.

Semantic version numbers use `MAJOR.MINOR.PATCH`. `v1.0.0` is the first working
add-and-display release. `v1.1.0` adds search, and `v1.2.0` adds issue/return;
these are backward-compatible feature releases, so the minor number increases.
`v1.2.1` is a backward-compatible bug-fix release, so only the patch number
increases.
