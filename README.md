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
- [x] Initialise a private git repo with a readme
- [x] Create a makefile with the required rules
- [ ] Create a list of tokens and identify the type of each
- [ ] Read all the subject
- [ ] (bonus)

## Questions 
- [ ] Use a libft ? I think no for easier review
- [ ] https://discord.com/channels/774300457157918772/785407549725736971/1400427714791473295 
- [ ] "\n" dans bash

## Last checks
- [ ] git push to real repo and double check
- [ ] norminette
- [ ] valgrind

## Functions
close fork waitpid kill exit chdir execve dup dup2 pipe
microshell: strcmp, strncmp
-- 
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

## Tests
| Command | Ouput | No leaks | Status | 
|---------|-------|----------|--------|
|$ [Enter]|$<br>$ |✅|✅|
|$ [Ctrl+C]|$ ^C<br>$ |✅|✅|
|$ [Ctrl+D]|$<br>exit<br>[parent shell]% |✅|✅|

### Automated tests & CI

- Put your commands in `tests/commands.txt` (one per line). Lines starting with `#` or blank lines are ignored.
- Run locally:

```
make
make test
```