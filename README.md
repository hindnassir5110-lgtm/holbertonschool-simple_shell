# holbertonschool-simple_shell

A simple UNIX command interpreter written in C.

## Compilation

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh

## Usage

Interactive mode:

    $ ./hsh
    ($) /bin/ls
    ($) exit

Non-interactive mode:

    $ echo "/bin/ls" | ./hsh

## Features

- Runs commands with arguments, using the PATH to find programs
- Built-ins: `exit`, `env`
- Same error format as `/bin/sh`: `./hsh: 1: qwerty: not found`

## Files

- `main.c` - main loop and `env` built-in
- `shell.c` - line parsing, PATH lookup and command execution
- `shell.h` - prototypes

## Examples

Command with an argument:

    ($) ls -l

Unknown command:

    $ echo "qwerty" | ./hsh
    ./hsh: 1: qwerty: not found

Press Ctrl+D to leave the shell.

## Authors

- Abdullah Alqahtani
- Hind Alotaibi
