# Unix-Shell-C

A Unix-style command-line shell built from scratch in C, designed to explore the fundamentals of operating systems, process management, command parsing, and Unix system calls.

The project focuses on understanding how a shell works internally — from interpreting user input to executing programs and managing processes.

**Status:** 🚧 In Development

## Architecture

The shell follows a simple execution pipeline:

```mermaid
flowchart TD
    A["User Input"] --> B["Input Reader"]
    B --> C["Command Parser"]
    C --> D{"Built-in or External?"}
    D -->|Built-in| E["Built-in Executor"]
    D -->|External| F["Executable Lookup"]
    F --> G["Process Creation"]
    G --> H["Program Execution"]
    E --> I["Output"]
    H --> I
    I --> J["Next Command"]
    J --> B

    style A fill:#2563eb,color:#fff
    style C fill:#7c3aed,color:#fff
    style E fill:#15803d,color:#fff
    style H fill:#15803d,color:#fff
```

## Features

### Implemented

- **Command Parsing**
  - Tokenization of command-line input.
  - Single-quoted strings.
  - Double-quoted strings.
  - Adjacent quoted and unquoted argument concatenation.
  - Handling of whitespace within quoted strings.

- **Built-in Commands**
  - `echo` – Print text to standard output.
  - `cd` – Change the current working directory.
  - `pwd` – Display the current working directory.
  - `type` – Identify command types.
  - `exit` – Exit the shell.

- **External Command Execution**
  - Executable lookup using the system's PATH.
  - Process creation and management.
  - Execution of external programs.

### In Progress

- **I/O Redirection**
  - Standard output redirection (`>`).
  - Explicit standard output redirection (`1>`).
  - File creation and truncation.

### Planned

- Input redirection (`<`).
- Standard error redirection (`2>`).
- Pipes (`|`).
- Additional shell functionality.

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

| File | Responsibility |
|---|---|
| `main.c` | Main shell loop and command parsing |
| `builtins.c` | Implementation of built-in commands |
| `external_executor.c` | External executable handling and process execution |

## Requirements

- GCC or another C compiler.
- Unix-like operating system (macOS or Linux).
- Git.

## Build

Clone the repository:

```bash
git clone https://github.com/nishanth964/Unix-Shell-C.git
```

Navigate into the project:

```bash
cd Unix-Shell-C
```

Compile:

```bash
gcc src/main.c src/builtins.c src/external_executor.c -o shell
```

## Run

Start the shell:

```bash
./shell
```

Example commands:

```bash
$ pwd
$ echo Hello World
$ cd ..
$ type echo
$ ls
$ exit
```

## Learning Objectives

This project is an exploration of low-level systems programming concepts, including:

- How command-line shells parse and interpret user input.
- How processes are created and managed using Unix system calls.
- How programs are located and executed.
- How file descriptors and standard I/O streams work.
- How shell features such as redirection and pipes are implemented.
- How C interacts with the operating system.

## References

- [POSIX System Interfaces](https://pubs.opengroup.org/onlinepubs/9799919799/functions/contents.html)
- [GNU Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html)
- [Linux man-pages](https://man7.org/linux/man-pages/)

---

**Built as a hands-on systems programming project in C.**
