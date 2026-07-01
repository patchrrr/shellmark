# shellmark

Shellcode entropy analyzer and block mapper.

Reads raw shellcode bytes, maps executable memory, and calculates entropy per block to identify encrypted or encoded sections.

## Build

```bash
clang main.c -o shellmark
```

## Usage

```bash
shellmark payload.bin
```

## Output

Block-by-block entropy with a visual map. High entropy blocks are flagged as potentially encrypted or compressed.
