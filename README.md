# MD5 and RIPEMD-160

From-scratch implementations of the MD5 and RIPEMD-160 cryptographic hash functions in modern C++.

## Features

- Pure C++ (no external libraries)
- MD5 implementation (header-only, constexpr-friendly)
- RIPEMD-160 implementation
- Interactive demo for RIPEMD-160

## Build

```bash
g++ -std=c++20 -O2 main.cpp ripemd160.cpp -o hash
```

Or use any C++20-compatible compiler.

## Run

```bash
./hash
```

Enter a string to get its RIPEMD-160 hash. Press Enter on an empty line to exit.

Example:

```
> hello
> 108f07b8382412612c048d07d13f8141184459d8
```
