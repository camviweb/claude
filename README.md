# minishell 🐚
![validation](./minishell.png)

## Description
Implement a simple shell in C

## Usage
### Compilation
```bash
make
```

### Execution
```bash
./minishell
```

## Manual tests
```
valgrind --leak-check=full --show-leak-kinds=all --suppressions=readline.supp ./minishell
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
|$ echo my terminal is [$TERM]|my terminal is [xterm-256color]<br>$ |✅|0|
|$ echo hola > bonjour<br>$ echo que tal >> bonjour<br>$ cat bonjour|hola<br>que tal<br>$ |✅|0<br>0<br>0|
|$ cat << hola|> $HOME<br>> hola<br>/home/camvi<br>$ |✅|0|
|$ cat << 'hola'|> $HOME<br>> hola<br>$HOME<br>$ |✅|0|
|$ cat << "hola"|> $HOME<br>> hola<br>/home/camvi<br>$ |✅|0|
|$ cat << $HOME|> hello<br>> /home/camvi<br>> $HOME<br>hello<br>/home/camvi<br>$ |✅|0|
|$ cat\|ls|Makefile  src [...]<br><br>$ |✅|0|
|$ export|export PWD="..."<br>export ...="..."<br>$ |✅|0|

### Automated tests & CI

- Put your commands in `tests/commands.txt` (one per line). Lines starting with `#` or blank lines are ignored.
- Run locally:

```
make
make test
```
