$ErrorActionPreference = "Stop"

Write-Host "=== Building scheduler.exe ===" -ForegroundColor Cyan
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/algorithms.cpp src/generator.cpp src/main.cpp -o build/scheduler.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "`n=== Running Brute-Force Verification (1500 Weighted + 500 Unweighted) ===" -ForegroundColor Cyan
.\build\scheduler.exe --verify 1500 20261211
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "`n=== Running 3 Counterexamples ===" -ForegroundColor Cyan
.\build\scheduler.exe --counterexamples
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "`n=== Running Minimum Test Cases & Large-Scale Benchmark ===" -ForegroundColor Cyan
.\build\scheduler.exe --min-tests
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "`n=== Generating Week 1 Sample Gap CSV ===" -ForegroundColor Cyan
New-Item -ItemType Directory -Force data | Out-Null
.\build\scheduler.exe --generate-sample-csv data/week1_gap_prototype.csv 42
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "`nALL WEEK 1 CHECKS PASSED!" -ForegroundColor Green
