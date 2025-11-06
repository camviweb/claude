#!/usr/bin/env bash
set -euo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$(cd "$script_dir/.." && pwd)"
cd "$repo_root"

# Check if expect is installed
if ! command -v expect >/dev/null 2>&1; then
  echo "[ERROR] expect is not installed" >&2
  exit 1
fi

echo "[INFO] $(expect -v | head -n1)"

# Check if minishell binary exists
if [ ! -x "./minishell" ]; then
  echo "[INFO] building project"
  make -j >/dev/null
fi

# Run Ctrl-C test
echo "[RUN] Ctrl-C interactive test (exit code 130)"
chmod +x tests/ctrl_c.exp
if ! tests/ctrl_c.exp; then
  echo "[ERROR] Ctrl-C interactive test failed" >&2
  exit 1
fi
echo "[OK] Ctrl-C test passed"

# Run Ctrl-D test
echo "[RUN] Ctrl-D interactive test (clean exit)"
chmod +x tests/ctrl_d.exp
if ! tests/ctrl_d.exp; then
  echo "[ERROR] Ctrl-D interactive test failed" >&2
  exit 1
fi
echo "[OK] Ctrl-D test passed"

echo "[OK] all signal tests passed"
