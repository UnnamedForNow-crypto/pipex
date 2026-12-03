# Pipex

A small C project from 42 about pipes, processes and file redirection.

The goal is to reproduce this shell command:

```bash
< infile cmd1 | cmd2 > outfile
```

## What is a pipe?

A pipe connects two processes. The output of the first command becomes the input of the second command.

![How a pipe works](images/pipe.png)

`pipe(fd)` gives us two file descriptors:
- `fd[0]`: read from the pipe.
- `fd[1]`: write to the pipe.

## What is fork?

`fork()` creates a child process.

![How fork works](images/fork.png)

- `0`: returned in the child.
- Positive PID: returned in the parent.
- `-1`: fork failed.

In Pipex we create two children, one for each command. The parent closes its pipe descriptors and waits for both children.

## How it works

![Pipex data flow](images/pipeline.png)

- `dup2()` redirects stdin and stdout.
- `execve()` executes the command.
- `close()` closes unused file descriptors.
- `waitpid()` waits for the children.

## How to run

```bash
make
./pipex infile "cmd1" "cmd2" outfile
```

## Tests

Create a small input file:

```bash
printf 'hello\nworld\nhello 42\n' > infile
```

### Test 1

```bash
./pipex infile "cat" "wc -l" outfile
cat outfile
# 3
```

### Test 2

```bash
./pipex infile "grep hello" "wc -l" outfile
cat outfile
# 2
```

Compare with the shell:

```bash
< infile grep hello | wc -l > expected
diff outfile expected
```

No output from `diff` means both files are identical.

### Test 3: Invalid command

```bash
./pipex infile "cat" "xxxxx" outfile
echo $?
# 127
```

### Test 4: Memory leaks

```bash
valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes ./pipex infile "cat" "wc -l" outfile
valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes ./pipex infile "cat" "xxxxx" outfile
```

Check for zero memory errors and no leaked memory or file descriptors created by Pipex.

## Files

- `pipeline.c`: pipe, fork and redirection.
- `command_execution.c`: command execution and PATH.
- `string_split.c`: split commands into arguments.
- `string_utils.c` and `string_length.c`: string helpers.
- `pipex.h`: declarations.
- `Makefile`: compilation.
