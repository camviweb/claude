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
- [ ] change tests for checking exit status with $?
- [ ] fix signals when copy pasting

## Questions 
- [ ] https://discord.com/channels/774300457157918772/785407549725736971/1400427714791473295 
- [ ] testing without PATH variable ? with malloc failure ?
- [ ] files deleted after tests

## Manual tests
```
valgrind --leak-check=full --show-leak-kinds=all ./minishell
```
| Command | Ouput | No leaks | Exit status | 
|---------|-------|----------|-------------|
|$ [multiple spaces]|$ |✅|[last command exit code]|
|$ [enter]|$ |✅|[last command exit code]|
|$ :|$ |✅|[last command exit code]|
|$ #|$ |✅|[last command exit code]|
|$ [up arrow]|$ [last non empty command]|✅||
|$ -|claude: -: command not found<br>$ |✅|127|
|$ +|claude: +: command not found<br>$ |✅|127|
|$ env|PATH=...<br>[other variables]<br>$ |✅|0|
|$ /bin/env|PATH=...<br>[other variables]<br>$ |✅|0|
|$ echo 'hello|claude: syntax error: unclosed quotes<br>$ |✅|2|
|$ cat \| cat \| cat \| ls |[ls result]<br><br><br><br>$|✅|0|
|$ echo my shit terminal is [$TERM]|my shit terminal is [xterm-256color]<br>$ |✅|0|
|$ echo hola > bonjour<br>$ echo que tal >> bonjour<br>$ cat bonjour|hola<br>que tal<br>$ |✅|0<br>0<br>0|
|$ cat << hola|> $HOME<br>> hola<br>/home/camvi<br>$ |✅|0|
|$ cat << 'hola'|> $HOME<br>> hola<br>$HOME<br>$ |✅|0|
|$ cat << "hola"|> $HOME<br>> hola<br>/home/camvi<br>$ |✅|0|
|$ cat << $HOME|> prout<br>/home/camvi<br>> $HOME<br>prout<br>/home/camvi<br>$ |✅|0|
|$ cat\|ls|Makefile  src [...]<br><br>$ |✅|0|
|$ export|export PWD="..."<br>export ...="..."<br>$ |✅|0|

## Last checks
- [ ] git push to real repo and double check
- [ ] norminette
- [ ] valgrind

## Functions
microshell: kill
rl_clear_history
read
wait wait3 wait4
sigaction sigemptyset sigaddset
stat lstat fstat unlink
opendir readdir closedir
strerror ttyname ttyslot ioctl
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