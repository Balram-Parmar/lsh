# lsh

A small Unix shell written in C.

`lsh` follows the classic shell lifecycle: read a command, split it into
arguments, then either run a builtin or `fork()` + `execvp()` an external
program and `waitpid()` for it.

## Features

- Interactive prompt (`> `)
- Dynamically sized input buffer, so lines are not limited to a fixed length
- Whitespace-separated arguments (spaces, tabs, CR/LF)
- Builtins: `cd`, `help`, `exit`
- External commands looked up on `PATH`
- Clean exit on `exit` or end-of-file (Ctrl-D)
- Deliberately minimal: no quoting, escaping, piping, redirection, or globbing

## Project layout

```
.
├── include/lsh.h        Shared declarations and constants
├── src/
│   ├── main.c           Program entry point
│   ├── loop.c           Read -> parse -> execute loop
│   ├── read_line.c      Dynamically growing line reader
│   ├── split_line.c     Tokenizer (strtok)
│   ├── launch.c         fork/execvp/waitpid
│   ├── execute.c        Builtin dispatch, fallback to launch
│   └── builtins.c       cd, help, exit
├── tests/run_tests.sh   Integration tests
├── Makefile
└── README.md
```

Each source file has one job, and `include/lsh.h` is the shared interface.

## Build

Requirements: a C99 compiler and a POSIX environment (Linux, macOS, BSD, WSL).

```sh
make
```

This produces `./lsh`. To run the tests:

```sh
make test
```

To install (defaults to `/usr/local/bin`):

```sh
make install
# or
make install PREFIX="$HOME/.local"
```

## Usage

```console
$ ./lsh
> echo hello
hello
> cd /tmp
> pwd
/tmp
> help
lsh - a small Unix shell
Type program names and arguments, and hit enter.
The following are built in:
  cd
  help
  exit
Use the man command for information on other programs.
> exit
```

Commands can also be piped in:

```sh
printf 'echo hi\npwd\nexit\n' | ./lsh
```

## How it works

1. **Read** (`read_line.c`) — reads characters one at a time, growing the buffer
   with `realloc()` as needed. Returns `NULL` on EOF.
2. **Parse** (`split_line.c`) — uses `strtok()` to build a NULL-terminated
   `argv`-style array, growing it as needed.
3. **Execute** (`execute.c`) — checks the first token against the builtin table.
   Builtins run in the shell process (so `cd` can change the shell's own
   directory); everything else goes to `launch.c`.
4. **Launch** (`launch.c`) — `fork()`, `execvp()` in the child, and `waitpid()`
   in the parent until the child exits or is signaled.

## Notes

- `_POSIX_C_SOURCE=200809L` is defined in the `Makefile` so POSIX APIs are
  visible with `-std=c99`.
- The shell builds with `-Wall -Wextra -Wpedantic` and should be warning-free.
- `read_line` returns `NULL` at EOF so the loop terminates cleanly.
- The `Makefile` tracks header dependencies automatically (`-MMD -MP`).
- The test suite covers external commands, builtins, `cd`, empty input, long
  lines, large argument lists, `exit`, and EOF handling.

## Author

xor
