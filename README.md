# ys_osh – simple shell in C

This is a small shell project written in C.  
I made it to practice basic operating systems concepts like `fork`, `execvp`, `wait` and simple I/O redirection.

## What it can do

- Shows a prompt:
  - `ys_osh>`
- Runs normal commands:
  - `ls`
  - `ps -ael`
  - `cat file.c`
- Runs commands in the background:
  - `sleep 5 &`
- Repeats the last command:
  - `!!` → runs the most recent command again
- Input redirection:
  - `sort < input.txt`
- Output redirection:
  - `ls > out.txt`
  - `sort < input.txt > out.txt`
- Exit:
  - `exit` → closes the shell

## How to build

```bash
gcc ys_osh.c -o (optional)
