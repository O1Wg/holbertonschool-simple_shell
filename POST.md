# Who Expands the `*`? Not `ls`

*By Ahmed Alharbi.*

*I ran `ls -l *.c` in bash and in our own shell. Bash gave `ls` two file names. Our shell gave it a star.*

![Cover](images/cover.png)
*The full trip of `ls -l *.c`*

## Introduction

This is an experiment. My teammate and I are building a shell from scratch, so I wanted to know how a shell really works.

You give it a command and everything looks perfect. But you can’t really understand something while it looks perfect. You have to look under the hood and see its flaws.

So I took one command, `ls -l *.c`, and asked: how does `ls` actually see my files, and how do they get listed? This post is part of the experiment. I wrote it to feed my curiosity, to learn, and to share what I found.

## The Test

I made a folder with two empty files, `main.c` and `utils.c`. Then I ran the command under `strace`, which shows the calls a program makes to the kernel:

```bash
strace -f -e trace=%process,statx bash -c 'ls -l *.c; true'
```

The `; true` is there on purpose. With only one command, `bash -c` skips the fork. In the screenshot, `...` marks lines I cut.

![What bash really hands to ls](images/bash-trace.png)
*What `bash` really hands to `ls`*

## Step by Step

1. The shell reads the line and splits it into words: `ls`, `-l`, `*.c`.
2. It checks aliases. On my system `ls` means `ls --color=auto`. The trace uses `bash -c`, where aliases are off, so you will not see it there.
3. It expands `*.c` to `main.c utils.c`. Names that start with a dot are skipped.
4. `ls` is not built into bash, so the shell searches the folders in `PATH` and finds `/usr/bin/ls`.
5. It forks. The trace shows `clone`, which is what `fork()` uses on Linux.
6. The child calls `execve` and becomes `ls`. The shell waits with `wait4`.
7. `ls` asks the kernel about each file with `statx`, looks up the owner and group names, prints, and exits.
8. The shell shows the prompt again.

## The Line That Stood Out

```text
execve("/usr/bin/ls", ["ls", "-l", "main.c", "utils.c"], ...)
```

There is no `*` in it. `ls` never saw my pattern, because the shell replaced it first. If no file matches, bash passes `*.c` as it is, and `ls` says it cannot access it.

## The Core of My Shell

`hsh` finds the program, then runs it with `fork`, `execve` and `waitpid`. This is that part of `shell.c`, and `...` marks lines I cut.

![The part of hsh that runs a command](images/shell-code.png)
*The part of `hsh` that runs a command*

## The Same Command in My Shell

Then I gave the same line to `hsh`, the shell we are building at Holberton.

![The star that hsh did not expand](images/my-shell.png)
*The `*` that `hsh` didn’t expand*

```text
execve("/usr/bin/ls", ["ls", "-l", "*.c"], ...)
```

This time the `*` is still there. `hsh` only splits the line on spaces and tabs. It never expands `*`, so `ls` looked for a file named `*.c`, and there is none.

I would not call it a real shell yet. But this flaw showed me the work `bash` does before `ls` even starts.

## Conclusion

At first it was confusing. After a couple of minutes of reading what was inside, I saw it is not magic, and not perfect either. I am used to seeing perfect code. When you go deeper, you see weird stuff, things that are close to theory.

I wanted to see what “shell” really means. `ls` only lists. The shell reads the line, expands `*`, finds the program and starts it.
