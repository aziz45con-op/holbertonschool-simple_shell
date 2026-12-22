# Simple Shell

A simple UNIX command line interpreter written in C, built as part of the
Holberton School curriculum. It reads commands from the standard input and
runs them, like a minimal version of `/bin/sh`.

## Features

- Interactive mode with the prompt `#cisfun$ `
- Non-interactive mode (commands piped in or read from a file)
- Commands with arguments, separated by spaces or tabs
- Searches the `PATH` to find commands, and does not call `fork` when the
  command does not exist
- Built-in `exit`, which exits the shell
- Built-in `env`, which prints the current environment
- Exits on end-of-file (`Ctrl+D`)
- Error messages in the same format as `sh`, using the program name
  (`argv[0]`) and the line number
- Returns the exit status of the last command run

## Requirements

- Ubuntu 20.04 LTS
- `gcc` with the options `-Wall -Werror -Wextra -pedantic -std=gnu89`
- Code written in the Betty style

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

### Interactive mode

```sh
$ ./hsh
#cisfun$ ls -l /tmp
total 0
#cisfun$ /bin/pwd
/home/user/simple_shell
#cisfun$ qwerty
./hsh: 3: qwerty: not found
#cisfun$ 
$
```

### Non-interactive mode

```sh
$ echo "/bin/ls" | ./hsh
README.md  hsh  path.c  shell.h  simple_shell.c
$ cat commands
ls
pwd
$ cat commands | ./hsh
README.md  commands  hsh  path.c  shell.h  simple_shell.c
/home/user/simple_shell
```

## Files

| File | Description |
| ---- | ----------- |
| `shell.h` | Header file: includes, macros and prototypes |
| `simple_shell.c` | Main loop, line parsing, running commands |
| `path.c` | Finding commands in the `PATH` |
| `builtin_env.c` | The `env` built-in |
| `man_1_simple_shell` | Manual page of the shell |
| `AUTHORS` | List of contributors |

## Manual page

```sh
man ./man_1_simple_shell
```

## Authors

See the [AUTHORS](AUTHORS) file.
