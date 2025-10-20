#!/usr/bin/env bash
# Functional tests: Compare minishell output vs bash output
set -uo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$(cd "$script_dir/.." && pwd)"
cd "$repo_root"

# Colors for terminal output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Configuration
MINISHELL="./minishell"
COMMANDS_FILE="tests/commands.txt"
REPORT_DIR="test_results"
REPORT_FILE="$REPORT_DIR/functional_report.txt"
JSON_REPORT="$REPORT_DIR/functional_report.json"
TIMEOUT_SEC=5

# Statistics
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0

# Create report directory
mkdir -p "$REPORT_DIR"

# Initialize reports
echo "=== Minishell Functional Test Report ===" > "$REPORT_FILE"
echo "Date: $(date)" >> "$REPORT_FILE"
echo "=======================================" >> "$REPORT_FILE"
echo "" >> "$REPORT_FILE"

# JSON report initialization
echo "{" > "$JSON_REPORT"
echo "  \"date\": \"$(date -Iseconds)\"," >> "$JSON_REPORT"
echo "  \"tests\": [" >> "$JSON_REPORT"

# Check if minishell exists
if [ ! -x "$MINISHELL" ]; then
  echo -e "${RED}[ERROR]${NC} minishell binary not found at $MINISHELL"
  exit 1
fi

# Check if commands file exists
if [ ! -f "$COMMANDS_FILE" ]; then
  echo -e "${RED}[ERROR]${NC} commands file not found at $COMMANDS_FILE"
  exit 1
fi

echo -e "${BLUE}[INFO]${NC} Running functional tests..."
echo -e "${BLUE}[INFO]${NC} Comparing minishell vs bash output"
echo ""

# Function to escape JSON strings
escape_json() {
  local s="$1"
  s="${s//\\/\\\\}"
  s="${s//\"/\\\"}"
  s="${s//$'\n'/\\n}"
  s="${s//$'\r'/\\r}"
  s="${s//$'\t'/\\t}"
  echo "$s"
}

# Function to run a single test
run_test() {
  local cmd="$1"
  local test_num="$2"
  
  TOTAL_TESTS=$((TOTAL_TESTS + 1))
  
  # Create temporary files
  local bash_stdout=$(mktemp)
  local bash_stderr=$(mktemp)
  local mini_stdout=$(mktemp)
  local mini_stderr=$(mktemp)
  
  # Cleanup function
  cleanup_temps() {
    rm -f "$bash_stdout" "$bash_stderr" "$mini_stdout" "$mini_stderr"
  }
  trap cleanup_temps RETURN
  
  # Run in bash
  local bash_exit=0
  timeout "$TIMEOUT_SEC" bash -c "$cmd" > "$bash_stdout" 2> "$bash_stderr" || bash_exit=$?
  if [ $bash_exit -eq 124 ]; then
    bash_exit=1  # timeout
  fi
  
  # Run in minishell (non-interactive mode)
  local mini_exit=0
  echo "$cmd" | timeout "$TIMEOUT_SEC" "$MINISHELL" > "$mini_stdout" 2> "$mini_stderr" || mini_exit=$?
  if [ $mini_exit -eq 124 ]; then
    mini_exit=1  # timeout
  fi
  
  # Get outputs
  local bash_out=$(cat "$bash_stdout")
  local bash_err=$(cat "$bash_stderr")
  local mini_out=$(cat "$mini_stdout")
  local mini_err=$(cat "$mini_stderr")
  
  # Clean minishell output
  # Remove lines containing "claude$ " (prompt with command)
  # Remove standalone "exit" line at the end
  # Remove prompt+exit that appears on same line (when echo -n doesn't add newline)
  mini_out=$(echo "$mini_out" | grep -v "^claude\$ " | grep -v "^exit$" | \
             grep -v "^type = " | grep -v "^command [0-9]" | grep -v "^--$" | \
             sed 's/claude\$ exit$//')
  
  # Compare results
  local stdout_match=true
  local stderr_match=true
  local exit_match=true
  
  if [ "$bash_out" != "$mini_out" ]; then
    stdout_match=false
  fi
  
  # (bash might have different error messages)
  # We just check if both had errors or both succeeded
  if [ -n "$bash_err" ] && [ -z "$mini_err" ]; then
    stderr_match=false
  elif [ -z "$bash_err" ] && [ -n "$mini_err" ]; then
    stderr_match=false
  fi
  
  if [ $bash_exit -ne $mini_exit ]; then
    exit_match=false
  fi
  
  # Determine if test passed
  local test_passed=false
  if [ "$stdout_match" = true ] && [ "$exit_match" = true ]; then
    test_passed=true
    PASSED_TESTS=$((PASSED_TESTS + 1))
  else
    FAILED_TESTS=$((FAILED_TESTS + 1))
  fi
  
  # Print result to terminal
  if [ "$test_passed" = true ]; then
    echo -e "${GREEN}[PASS]${NC} Test #$test_num: $cmd"
  else
    echo -e "${RED}[FAIL]${NC} Test #$test_num: $cmd"
    if [ "$stdout_match" = false ]; then
      echo -e "  ${YELLOW}→ stdout mismatch${NC}"
    fi
    if [ "$exit_match" = false ]; then
      echo -e "  ${YELLOW}→ exit code mismatch (bash: $bash_exit, mini: $mini_exit)${NC}"
    fi
  fi
  
  # Write to text report
  {
    echo "----------------------------------------"
    echo "Test #$test_num: $(if [ "$test_passed" = true ]; then echo "PASS"; else echo "FAIL"; fi)"
    echo "Command: $cmd"
    echo ""
    echo "BASH:"
    echo "  Exit Code: $bash_exit"
    echo "  Stdout: $bash_out"
    if [ -n "$bash_err" ]; then
      echo "  Stderr: $bash_err"
    fi
    echo ""
    echo "MINISHELL:"
    echo "  Exit Code: $mini_exit"
    echo "  Stdout: $mini_out"
    if [ -n "$mini_err" ]; then
      echo "  Stderr: $mini_err"
    fi
    echo ""
    if [ "$test_passed" = false ]; then
      echo "DIFFERENCES:"
      if [ "$stdout_match" = false ]; then
        echo "  - Stdout differs"
      fi
      if [ "$exit_match" = false ]; then
        echo "  - Exit code differs"
      fi
      echo ""
    fi
  } >> "$REPORT_FILE"
  
  # Write to JSON report
  if [ $test_num -gt 1 ]; then
    echo "    ," >> "$JSON_REPORT"
  fi
  {
    echo "    {"
    echo "      \"test_number\": $test_num,"
    echo "      \"command\": \"$(escape_json "$cmd")\","
    echo "      \"passed\": $test_passed,"
    echo "      \"bash\": {"
    echo "        \"exit_code\": $bash_exit,"
    echo "        \"stdout\": \"$(escape_json "$bash_out")\","
    echo "        \"stderr\": \"$(escape_json "$bash_err")\""
    echo "      },"
    echo "      \"minishell\": {"
    echo "        \"exit_code\": $mini_exit,"
    echo "        \"stdout\": \"$(escape_json "$mini_out")\","
    echo "        \"stderr\": \"$(escape_json "$mini_err")\""
    echo "      },"
    echo "      \"differences\": {"
    echo "        \"stdout_match\": $stdout_match,"
    echo "        \"exit_code_match\": $exit_match"
    echo "      }"
    echo -n "    }"
  } >> "$JSON_REPORT"
}

# Read and run tests
test_num=0
while IFS= read -r line; do
  # Skip empty lines and comments
  if [[ "$line" =~ ^[[:space:]]*$ ]] || [[ "$line" =~ ^[[:space:]]*# ]]; then
    continue
  fi
  
  test_num=$((test_num + 1))
  run_test "$line" "$test_num"
done < "$COMMANDS_FILE"

# Finalize JSON report
echo "" >> "$JSON_REPORT"
echo "  ]," >> "$JSON_REPORT"
echo "  \"summary\": {" >> "$JSON_REPORT"
echo "    \"total\": $TOTAL_TESTS," >> "$JSON_REPORT"
echo "    \"passed\": $PASSED_TESTS," >> "$JSON_REPORT"
echo "    \"failed\": $FAILED_TESTS," >> "$JSON_REPORT"
echo "    \"pass_rate\": \"$(awk "BEGIN {printf \"%.2f\", ($PASSED_TESTS/$TOTAL_TESTS)*100}")%\"" >> "$JSON_REPORT"
echo "  }" >> "$JSON_REPORT"
echo "}" >> "$JSON_REPORT"

# Write summary to text report
{
  echo "======================================="
  echo "SUMMARY"
  echo "======================================="
  echo "Total Tests:  $TOTAL_TESTS"
  echo "Passed:       $PASSED_TESTS"
  echo "Failed:       $FAILED_TESTS"
  echo "Pass Rate:    $(awk "BEGIN {printf \"%.2f\", ($PASSED_TESTS/$TOTAL_TESTS)*100}")%"
} >> "$REPORT_FILE"

# Print summary to terminal
echo ""
echo -e "${BLUE}=======================================${NC}"
echo -e "${BLUE}SUMMARY${NC}"
echo -e "${BLUE}=======================================${NC}"
echo -e "Total Tests:  $TOTAL_TESTS"
echo -e "Passed:       ${GREEN}$PASSED_TESTS${NC}"
echo -e "Failed:       ${RED}$FAILED_TESTS${NC}"
pass_rate=$(awk "BEGIN {printf \"%.2f\", ($PASSED_TESTS/$TOTAL_TESTS)*100}")
echo -e "Pass Rate:    $pass_rate%"
echo ""
echo -e "${BLUE}[INFO]${NC} Reports saved to:"
echo -e "  - $REPORT_FILE"
echo -e "  - $JSON_REPORT"

# Exit with failure if any tests failed
if [ $FAILED_TESTS -gt 0 ]; then
  exit 1
fi

exit 0

