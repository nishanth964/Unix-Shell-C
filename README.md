# Unix-Shell-C

A Unix-style command-line shell implemented from scratch in C.

This project explores the fundamentals of Unix systems programming, including command parsing, process management, executable lookup, file descriptors, and I/O redirection.

The goal is to understand how a shell works internally by building its core functionality from the ground up.

**Language:** C  
**Platform:** macOS / Linux  
**Status:** Actively Developed

---

## Architecture

The shell processes user commands through the following components:

```text
                 ┌──────────────────┐
                 │    User Input    │
                 └────────┬─────────┘
                          │
                          ▼
                 ┌──────────────────┐
                 │   Command Parser │
                 └────────┬─────────┘
                          │
                 ┌────────┴─────────┐
                 │                  │
                 ▼                  ▼
        ┌────────────────┐  ┌──────────────────┐
        │ Built-in       │  │ External Command │
        │ Commands       │  │ Executor         │
        └────────────────┘  └────────┬─────────┘
                 │                  │
                 │                  ▼
                 │          ┌──────────────────┐
                 │          │ Process          │
                 │          │ Management       │
                 │          └────────┬─────────┘
                 │                   │
                 └─────────┬─────────┘
                           │
                           ▼
                 ┌──────────────────┐
                 │      Output      │
                 └──────────────────┘
```

## Development Progress

### Completed

- [x] Interactive command-line shell.
- [x] Command input and parsing.
- [x] Single-quoted strings.
- [x] Double-quoted strings.
- [x] Adjacent quoted and unquoted argument concatenation.
- [x] Handling whitespace within quoted strings.
- [x] Built-in commands:
  - `echo`
  - `cd`
  - `pwd`
  - `type`
  - `exit`
- [x] External command execution.
- [x] Executable lookup using the `PATH` environment variable.
- [x] Process creation and management.

### In Progress

- [ ] Standard output redirection (`>`).
- [ ] Explicit standard output redirection (`1>`).
- [ ] File creation and truncation during redirection.

### Upcoming

- [ ] Standard input redirection (`<`).
- [ ] Standard error redirection (`2>`).
- [ ] Output redirection append mode (`>>`).
- [ ] Pipes (`|`).
- [ ] Multiple command pipelines.
- [ ] Further shell functionality.

---

## Project Structure

```text
Unix-Shell-C/
│
├── src/
│   ├── main.c
│   ├── builtins.c
│   └── external_executor.c
│
├── shell
├── README.md
└── LICENSE
```

| File | Description |
|---|---|
| `main.c` | Main shell loop and command parsing |
| `builtins.c` | Implementation of built-in commands |
| `external_executor.c` | External command execution and process management |

## Getting Started

### Requirements

- GCC or Clang
- macOS or Linux
- Git

### Clone the Repository

```bash
git clone https://github.com/nishanth964/Unix-Shell-C.git
cd Unix-Shell-C
```

### Compile

```bash
gcc src/main.c src/builtins.c src/external_executor.c -o shell
```

### Run

```bash
./shell
```

### Example Usage

```bash
$ pwd
$ echo Hello World
$ cd ..
$ type echo
$ ls
$ exit
```

## Concepts Explored

This project provides hands-on experience with:

- **Command Parsing:** Tokenization, quoting, and argument handling.
- **Process Management:** Process creation, execution, and synchronization.
- **System Calls:** Working with Unix system interfaces.
- **File Descriptors:** Understanding standard input, output, and error streams.
- **Executable Lookup:** Locating programs through environment variables.
- **I/O Redirection:** Changing where processes receive input and send output.
- **Pipes:** Connecting the output of one process to the input of another.

## References

- [POSIX System Interfaces](https://pubs.opengroup.org/onlinepubs/9799919799/)
- [GNU Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html)
- [Linux man-pages](https://man7.org/linux/man-pages/)

---

*Built from scratch in C as an ongoing exploration of Unix systems programming.*
