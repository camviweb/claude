# minishell 🐚
![validation](./minishell.png)

## Description
Recode bash

## Usage
### Compilation
```bash
make
```

### Execution
```bash
./minishell
```

## Tasks
- [ ] Read all the subject
- [ ] (Exit message: ft_putendl_fd("minishell: syntax error: unclosed quotes", 2);)
- [ ] gestion de |||

## Questions 
- [ ] https://discord.com/channels/774300457157918772/785407549725736971/1400427714791473295 
- [ ] `cat|ls`
- [ ] how exit work ?

## Last checks
- [ ] git push to real repo and double check
- [ ] norminette
- [ ] valgrind

## Functions
microshell: close fork waitpid kill chdir execve dup dup2 pipe + strcmp + strncmp
rl_clear_history
access open read
wait wait3 wait4
sigaction sigemptyset sigaddset
getcwd stat lstat fstat unlink
opendir readdir closedir
strerror perror isatty ttyname ttyslot ioctl
getenv tcsetattr tcgetattr tgetent tgetflag
tgetnum tgetstr tgoto tputs

Last session: page 5/10 done

### Automated tests & CI

- Put your commands in `tests/commands.txt` (one per line). Lines starting with `#` or blank lines are ignored.
- Run locally:

```
make
make test
```