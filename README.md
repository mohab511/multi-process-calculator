# Multi-Process Calculator (C / Linux)

A command-line calculator written in C for Linux that isolates every arithmetic operation into its own standalone executable and runs it as a child process using POSIX process primitives (`fork`, `execl`, and `waitpid`).

## Architecture

The parent interactive shell (`calculator.c`) performs **no arithmetic itself**. Instead, it:

1. Parses and validates user commands and integer arguments (`strtol`).
2. Spawns a child process via `fork()`.
3. Replaces the child process image with the corresponding worker binary (`./add`, `./sub`, `./mul`, or `./negate`) using `execl()`.
4. Waits synchronously for completion using `waitpid()` and inspects child termination macros (`WIFEXITED`, `WEXITSTATUS`).

### Files

| File | Description |
| --- | --- |
| `calculator.c` | Interactive parent shell, argument validation, `fork()` / `execl()` / `waitpid()` orchestration |
| `add.c` | Standalone child executable computing `a + b` |
| `sub.c` | Standalone child executable computing `a - b` |
| `mul.c` | Standalone child executable computing `a * b` |
| `negate.c` | Standalone child executable computing `-a` |
| `Makefile` | Builds all five executables on Linux / WSL |

## Build and Run (Linux / WSL)

```bash
make
./calculator
```

## Example Session

```text
calculator> add 12 30
42
[child succeeded]
calculator> sub 10 25
-15
[child succeeded]
calculator> mul 6 7
42
[child succeeded]
calculator> negate 19
-19
[child succeeded]
calculator> exit
```
