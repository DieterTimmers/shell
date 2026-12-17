# Shell Roadmap

Build a simple shell in C++ in four steps. Steps 1 to 3 handle a single command per line; step 4 adds operators that combine commands.

## Step 1: Read input

- Read characters from the user, like an existing shell.
- Enter ends the line; the shell then shows a new prompt.

## Step 2: Turn text into a command

- Turn one line of text into one program that runs.
- Find out how the shell asks the kernel to start a program.

## Step 3: Output and errors

- Find out how stdout and stderr of the program reach the terminal.
- Get the exit status of the program.

## Step 4: Special characters

- `;`: run commands one after another.
- `&&`: run the next command only if the previous one exited with status 0. Uses the exit status from step 3.
- `|`: the stdout of the left command becomes the stdin of the right command.
- Heredoc (`<<EOF`): read more lines as input until the delimiter. Reuses the input reading from step 1.

## Open questions

- Ctrl-D (EOF) as a way to stop: not done yet.
- Do both sides of a `|` run one after another, or at the same time?

## Next steps

- `&&` does not work yet: in `main`, a non-zero exit code prints the error but the loop continues with the next command. Test with `false && echo hoi`; decide where the loop must stop.
- `process_command` has no `return` on the signal path (the `else` branch): undefined behavior. Decide which number a signal-killed child returns.
- Empty input (only Enter, or a trailing space) makes `interpret_line()` push an empty `word` at the end, so `execvp` gets `""` and prints "command not found". Also, `c == '\n'` can never be true after `std::getline`.
- Child killed by a signal: use `WTERMSIG(result)` for the number and optionally `strsignal()` for text; decide what the `else` branch prints. Test with `sleep 100` and `kill -9` from another terminal.
- Stop on EOF (Ctrl-D): `read_command()` loops forever when `std::cin` runs out of input. `exit` already stops the shell.
- Before `&&` and `|`: read the whole line first with `std::getline`, then walk over the string with an index. Peeking at `line[i + 1]` then costs nothing, so `&` and `&&` can be told apart. Open: what should the tokenizer return for `ls && echo hoi`?
- Refactor the reading code to work on a whole line (`std::string` plus index) instead of `std::cin` char by char. Run the e2e tests before and after.
- E2E tests: pytest in `tests/e2e/`, running `build/shell` with `subprocess.run`. Check exit code, stdout and stderr per input file.

## Learned so far

- `result` 32512 = `0x7f00`: on Linux the exit code sits in bits 8-15; POSIX says use the macros, not bit shifts.
- With `options = 0` only exited or signaled is possible; `WIFSTOPPED`/`WIFCONTINUED` need `WUNTRACED`/`WCONTINUED` (job control, not in this plan).
