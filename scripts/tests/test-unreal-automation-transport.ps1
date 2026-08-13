[CmdletBinding()]
param(
    [string]$EvidenceRoot = (Join-Path ([IO.Path]::GetTempPath()) 'tamer-unreal-transport\green')
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$runner = Join-Path (Split-Path -Parent $PSScriptRoot) 'run-unreal-automation.ps1'
if (-not (Test-Path -LiteralPath $runner -PathType Leaf)) {
    throw "Runner missing: $runner"
}

& pwsh.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $runner `
    -Mode TransportProbe `
    -OutputRoot $EvidenceRoot `
    -TimeoutSeconds 180
$runnerExitCode = $LASTEXITCODE
$resultPath = Join-Path $EvidenceRoot 'TransportProbe-result.json'
if (-not (Test-Path -LiteralPath $resultPath -PathType Leaf)) {
    throw "Runner result missing: $resultPath"
}
$result = Get-Content -LiteralPath $resultPath -Raw | ConvertFrom-Json
$checksPassed = $result.Checks.ExecCmds -and
    $result.Checks.TestExit -and
    $result.Checks.ReportExportPath -and
    $result.Checks.AbsLog
$passed = ($runnerExitCode -eq 0) -and
    $result.TransportPassed -and
    (-not $result.TimedOut) -and
    ($result.Classification -eq 'TRANSPORT_OK') -and
    $result.Automation.Ready -and
    $result.Automation.CommandExecuted -and
    $result.Automation.RuntimeCompleted -and
    (-not $result.Automation.QueueEmpty) -and
    $checksPassed

$testsPresentRoot = $EvidenceRoot + '-tests-present'
& pwsh.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $runner `
    -Mode Tamer `
    -OutputRoot $testsPresentRoot `
    -TimeoutSeconds 180
$testsPresentExitCode = $LASTEXITCODE
$testsPresentResultPath = Join-Path $testsPresentRoot 'Tamer-result.json'
if (-not (Test-Path -LiteralPath $testsPresentResultPath -PathType Leaf)) {
    throw "Tests-present result missing: $testsPresentResultPath"
}
$testsPresentResult = Get-Content -LiteralPath $testsPresentResultPath -Raw | ConvertFrom-Json
$testsPresentChecksPassed = $testsPresentResult.Checks.ExecCmds -and
    $testsPresentResult.Checks.TestExit -and
    $testsPresentResult.Checks.ReportExportPath -and
    $testsPresentResult.Checks.AbsLog
$testsPresentPassed = ($testsPresentExitCode -eq 0) -and
    $testsPresentResult.TransportPassed -and
    (-not $testsPresentResult.TimedOut) -and
    ($testsPresentResult.Classification -eq 'PASS') -and
    $testsPresentResult.Automation.Ready -and
    $testsPresentResult.Automation.CommandExecuted -and
    $testsPresentResult.Automation.RuntimeCompleted -and
    (-not $testsPresentResult.Automation.NoTestsMatched) -and
    ($testsPresentResult.Automation.Started -gt 0) -and
    $testsPresentResult.ReportSummary.CountsMatchLog -and
    $testsPresentChecksPassed
$passed = $passed -and $testsPresentPassed

$testResult = [ordered]@{
    Passed = $passed
    RunnerExitCode = $runnerExitCode
    Classification = $result.Classification
    TimedOut = $result.TimedOut
    Checks = $result.Checks
    Automation = $result.Automation
    UnrealCommandLine = $result.UnrealCommandLine
    RunnerResultPath = $resultPath
    LogPath = $result.Paths.Log
    TestsPresentPassed = $testsPresentPassed
    TestsPresentRunnerExitCode = $testsPresentExitCode
    TestsPresentResultPath = $testsPresentResultPath
    TestsPresentAutomation = $testsPresentResult.Automation
    TestsPresentReportSummary = $testsPresentResult.ReportSummary
}
$testJson = $testResult | ConvertTo-Json -Depth 5
[IO.File]::WriteAllText(
    (Join-Path $EvidenceRoot 'transport-test-result.json'),
    $testJson,
    [Text.UTF8Encoding]::new($false)
)
$testJson

if (-not $passed) { exit 1 }
exit 0
