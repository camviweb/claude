#!/usr/bin/env bash
# Generate HTML report from JSON test results

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$(cd "$script_dir/.." && pwd)"

REPORT_DIR="$repo_root/test_results"
JSON_REPORT="$REPORT_DIR/functional_report.json"
HTML_REPORT="$REPORT_DIR/test_report.html"

if [ ! -f "$JSON_REPORT" ]; then
  echo "[ERROR] JSON report not found at $JSON_REPORT"
  exit 1
fi

cat > "$HTML_REPORT" << 'EOF'
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Minishell Test Report</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: 'Courier New', monospace;
            background: #f5f5f5;
            color: #000;
            line-height: 1.6;
            padding: 20px;
        }
        
        .container {
            max-width: 1400px;
            margin: 0 auto;
            background: #fff;
            border: 2px solid #000;
        }
        
        .header {
            background: #000;
            color: #fff;
            padding: 20px;
            border-bottom: 2px solid #000;
        }
        
        .header h1 {
            font-size: 1.5em;
            font-weight: bold;
            margin-bottom: 8px;
        }
        
        .header .date {
            font-size: 0.85em;
            opacity: 0.8;
        }
        
        .summary {
            display: grid;
            grid-template-columns: repeat(4, 1fr);
            border-bottom: 2px solid #000;
        }
        
        .stat {
            padding: 20px;
            border-right: 1px solid #000;
            text-align: center;
        }
        
        .stat:last-child {
            border-right: none;
        }
        
        .stat .label {
            font-size: 0.8em;
            text-transform: uppercase;
            margin-bottom: 8px;
            letter-spacing: 1px;
        }
        
        .stat .value {
            font-size: 2em;
            font-weight: bold;
        }
        
        .controls {
            padding: 15px 20px;
            background: #f9f9f9;
            border-bottom: 1px solid #000;
            display: flex;
            gap: 10px;
            flex-wrap: wrap;
        }
        
        .btn {
            padding: 8px 16px;
            border: 1px solid #000;
            background: #fff;
            cursor: pointer;
            font-family: 'Courier New', monospace;
            font-size: 0.9em;
            transition: all 0.1s;
        }
        
        .btn:hover {
            background: #000;
            color: #fff;
        }
        
        .btn.active {
            background: #000;
            color: #fff;
        }
        
        .tests {
            padding: 20px;
        }
        
        .test {
            border: 1px solid #000;
            margin-bottom: 15px;
        }
        
        .test.passed {
            border-left: 4px solid #000;
        }
        
        .test.failed {
            border-left: 4px solid #666;
            background: #f9f9f9;
        }
        
        .test-header {
            padding: 15px;
            cursor: pointer;
            display: flex;
            justify-content: space-between;
            align-items: center;
            user-select: none;
        }
        
        .test-header:hover {
            background: #f5f5f5;
        }
        
        .test-info {
            flex: 1;
        }
        
        .test-num {
            font-size: 0.75em;
            margin-bottom: 4px;
            opacity: 0.7;
        }
        
        .test-cmd {
            font-weight: bold;
            word-break: break-all;
        }
        
        .test-status {
            font-weight: bold;
            padding: 6px 12px;
            border: 1px solid #000;
        }
        
        .test-status.pass {
            background: #fff;
        }
        
        .test-status.fail {
            background: #000;
            color: #fff;
        }
        
        .test-details {
            display: none;
            padding: 20px;
            border-top: 1px solid #000;
            background: #fafafa;
        }
        
        .test-details.show {
            display: block;
        }
        
        .comparison {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 20px;
            margin-bottom: 15px;
        }
        
        .output-block {
            border: 1px solid #000;
            background: #fff;
        }
        
        .output-block h3 {
            padding: 10px;
            background: #000;
            color: #fff;
            font-size: 0.9em;
            font-weight: bold;
        }
        
        .output-content {
            padding: 15px;
            font-size: 0.85em;
            white-space: pre-wrap;
            word-break: break-all;
            min-height: 60px;
        }
        
        .exit-code {
            padding: 10px;
            border-top: 1px solid #000;
            font-size: 0.85em;
            background: #f9f9f9;
        }
        
        .stderr {
            padding: 10px;
            border-top: 1px solid #000;
            font-size: 0.85em;
            background: #f5f5f5;
        }
        
        .differences {
            border: 1px solid #000;
            background: #fff;
            padding: 15px;
        }
        
        .differences h3 {
            font-size: 0.9em;
            margin-bottom: 10px;
            font-weight: bold;
        }
        
        .diff-item {
            font-size: 0.85em;
            margin-bottom: 5px;
            padding-left: 15px;
        }
        
        .expand-indicator {
            font-size: 0.8em;
            transition: transform 0.2s;
            display: inline-block;
            margin-right: 10px;
        }
        
        .expand-indicator.rotated {
            transform: rotate(90deg);
        }
        
        @media (max-width: 768px) {
            .summary {
                grid-template-columns: repeat(2, 1fr);
            }
            
            .comparison {
                grid-template-columns: 1fr;
            }
            
            .stat {
                border-right: none;
                border-bottom: 1px solid #000;
            }
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>MINISHELL TEST REPORT</h1>
            <div class="date" id="test-date"></div>
        </div>
        
        <div class="summary">
            <div class="stat">
                <div class="label">Total</div>
                <div class="value" id="total-tests">0</div>
            </div>
            <div class="stat">
                <div class="label">Passed</div>
                <div class="value" id="passed-tests">0</div>
            </div>
            <div class="stat">
                <div class="label">Failed</div>
                <div class="value" id="failed-tests">0</div>
            </div>
            <div class="stat">
                <div class="label">Pass Rate</div>
                <div class="value" id="pass-rate">0%</div>
            </div>
        </div>
        
        <div class="controls">
            <button class="btn active" data-filter="all">ALL</button>
            <button class="btn" data-filter="passed">PASSED</button>
            <button class="btn" data-filter="failed">FAILED</button>
        </div>
        
        <div class="tests" id="tests-list"></div>
    </div>
    
    <script id="test-data" type="application/json">
    TEST_DATA_PLACEHOLDER
    </script>
    
    <script>
        const testData = JSON.parse(document.getElementById('test-data').textContent);
        
        // Populate summary
        document.getElementById('test-date').textContent = new Date(testData.date).toLocaleString();
        document.getElementById('total-tests').textContent = testData.summary.total;
        document.getElementById('passed-tests').textContent = testData.summary.passed;
        document.getElementById('failed-tests').textContent = testData.summary.failed;
        document.getElementById('pass-rate').textContent = testData.summary.pass_rate;
        
        const testsList = document.getElementById('tests-list');
        
        function renderTests(filter = 'all') {
            testsList.innerHTML = '';
            
            testData.tests.forEach(test => {
                if (filter === 'passed' && !test.passed) return;
                if (filter === 'failed' && test.passed) return;
                
                const testDiv = document.createElement('div');
                testDiv.className = `test ${test.passed ? 'passed' : 'failed'}`;
                
                const hasDiff = !test.differences.stdout_match || !test.differences.exit_code_match;
                const diffs = [];
                if (!test.differences.stdout_match) diffs.push('Output differs');
                if (!test.differences.exit_code_match) diffs.push('Exit code differs');
                
                testDiv.innerHTML = `
                    <div class="test-header" onclick="toggleDetails(this)">
                        <div class="test-info">
                            <div class="test-num">TEST #${test.test_number}</div>
                            <div class="test-cmd">${escapeHtml(test.command)}</div>
                        </div>
                        <div style="display: flex; align-items: center;">
                            <span class="expand-indicator">▶</span>
                            <span class="test-status ${test.passed ? 'pass' : 'fail'}">
                                ${test.passed ? 'PASS' : 'FAIL'}
                            </span>
                        </div>
                    </div>
                    <div class="test-details">
                        <div class="comparison">
                            <div class="output-block">
                                <h3>BASH</h3>
                                <div class="output-content">${escapeHtml(test.bash.stdout) || '(empty)'}</div>
                                <div class="exit-code">EXIT CODE: ${test.bash.exit_code}</div>
                                ${test.bash.stderr ? `<div class="stderr">STDERR: ${escapeHtml(test.bash.stderr)}</div>` : ''}
                            </div>
                            <div class="output-block">
                                <h3>MINISHELL</h3>
                                <div class="output-content">${escapeHtml(test.minishell.stdout) || '(empty)'}</div>
                                <div class="exit-code">EXIT CODE: ${test.minishell.exit_code}</div>
                                ${test.minishell.stderr ? `<div class="stderr">STDERR: ${escapeHtml(test.minishell.stderr)}</div>` : ''}
                            </div>
                        </div>
                        ${hasDiff ? `
                            <div class="differences">
                                <h3>DIFFERENCES</h3>
                                ${diffs.map(d => `<div class="diff-item">- ${d}</div>`).join('')}
                            </div>
                        ` : ''}
                    </div>
                `;
                
                testsList.appendChild(testDiv);
            });
        }
        
        function toggleDetails(header) {
            const details = header.nextElementSibling;
            const indicator = header.querySelector('.expand-indicator');
            details.classList.toggle('show');
            indicator.classList.toggle('rotated');
        }
        
        function escapeHtml(text) {
            const div = document.createElement('div');
            div.textContent = text;
            return div.innerHTML;
        }
        
        // Filter buttons
        document.querySelectorAll('.btn').forEach(btn => {
            btn.addEventListener('click', function() {
                document.querySelectorAll('.btn').forEach(b => b.classList.remove('active'));
                this.classList.add('active');
                renderTests(this.dataset.filter);
            });
        });
        
        renderTests();
    </script>
</body>
</html>
EOF

# Inject test data using Python
python3 <<PYTHON_SCRIPT
import json

with open("$JSON_REPORT", 'r') as f:
    json_data = json.load(f)

with open("$HTML_REPORT", 'r') as f:
    html_content = f.read()

json_str = json.dumps(json_data)
html_content = html_content.replace('TEST_DATA_PLACEHOLDER', json_str)

with open("$HTML_REPORT", 'w') as f:
    f.write(html_content)
PYTHON_SCRIPT

echo "[INFO] HTML report generated at $HTML_REPORT"
