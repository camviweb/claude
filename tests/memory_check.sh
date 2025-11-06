#!/usr/bin/env bash
set -euo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$(cd "$script_dir/.." && pwd)"
cd "$repo_root"

if ! command -v valgrind >/dev/null 2>&1; then
  echo "[ERROR] valgrind is not installed" >&2
  exit 1
fi
echo "[INFO] $(valgrind --version)"

timeout_cmd=""
if command -v timeout >/dev/null 2>&1; then
  timeout_cmd="timeout 300s"
fi

bin_path="./minishell"
if [ ! -x "$bin_path" ]; then
  echo "[INFO] building project"
  make -j >/dev/null
fi

supp_file="tests/valgrind-readline.supp"
if [ ! -f "$supp_file" ]; then
  echo "[ERROR] suppression file not found at $supp_file" >&2
  exit 1
fi

cmds_file="tests/commands.txt"
if [ ! -f "$cmds_file" ]; then
  echo "[ERROR] commands file not found at $cmds_file" >&2
  exit 1
fi

filtered_cmds="$(mktemp)"
trap 'rm -f "$filtered_cmds"' EXIT
# Remove blank lines and comments starting with '#'
awk 'BEGIN{printed=0} !/^[[:space:]]*(#|$)/ {print; printed=1} END{ if (printed==0) exit 0 }' "$cmds_file" > "$filtered_cmds"
if [ ! -s "$filtered_cmds" ]; then
  echo "exit" > "$filtered_cmds"
fi

echo "[RUN] valgrind memory checks (readline reachable leaks suppressed)"
set +e
$timeout_cmd valgrind \
  --leak-check=full \
  --show-leak-kinds=all \
  --errors-for-leak-kinds=definite,indirect,possible,reachable \
  --error-exitcode=42 \
  --suppressions="$supp_file" \
  --track-origins=yes \
  "$bin_path" < "$filtered_cmds" 2>valgrind.log
status=$?
set -e

if [ $status -eq 124 ] || [ $status -eq 137 ]; then
  echo "[ERROR] test timed out (process may be stuck)." >&2
  exit $status
fi

if [ $status -eq 42 ]; then
  echo "[ERROR] valgrind reported memory errors. Output:" >&2
  sed -n '1,200p' valgrind.log >&2 || true
  exit 1
fi

# Note: minishell may exit with non-zero status if the last command failed.
# This is correct bash behavior. We only care about valgrind errors (status 42)
# and timeout errors (status 124/137).
if [ $status -ne 0 ]; then
  echo "[INFO] minishell exited with status $status (last command's exit code)" >&2
fi

echo "[OK] valgrind passed (no unsuppressed leaks)"

# Run interactive signal tests if expect is available
if command -v expect >/dev/null 2>&1; then
  echo "[INFO] $(expect -v | head -n1)"
  echo "[RUN] Ctrl-C interactive test"
  chmod +x tests/ctrl_c.exp
  if ! tests/ctrl_c.exp; then
    echo "[ERROR] Ctrl-C interactive test failed" >&2
    exit 1
  fi
  echo "[RUN] Ctrl-D interactive test"
  chmod +x tests/ctrl_d.exp
  if ! tests/ctrl_d.exp; then
    echo "[ERROR] Ctrl-D interactive test failed" >&2
    exit 1
  fi
  echo "[OK] interactive signal tests passed"
else
  echo "[INFO] 'expect' not found; skipping interactive Ctrl-C/Ctrl-D tests"
fi

