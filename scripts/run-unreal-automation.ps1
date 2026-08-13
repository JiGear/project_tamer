[CmdletBinding()]
param(
    [ValidateSet('TransportProbe', 'Tamer')]
    [string]$Mode = 'Tamer',
    [string]$UnrealEditorCmd = 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe',
    [string]$Project = 'C:\develop\project_tamer\Unreal\Unreal.uproject',
    [string]$OutputRoot = '',
    [int]$TimeoutSeconds = 180
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

if ($PSVersionTable.PSVersion.Major -lt 7) {
    throw 'PowerShell 7 or newer is required for ProcessStartInfo.ArgumentList.'
}
if (-not (Test-Path -LiteralPath $UnrealEditorCmd -PathType Leaf)) {
    throw "UnrealEditor-Cmd.exe not found: $UnrealEditorCmd"
}
if (-not (Test-Path -LiteralPath $Project -PathType Leaf)) {
    throw "Project not found: $Project"
}
if ([string]::IsNullOrWhiteSpace($OutputRoot)) {
    $stamp = Get-Date -Format 'yyyyMMdd-HHmmss'
    $OutputRoot = Join-Path ([IO.Path]::GetTempPath()) "Tamer-Automation-$stamp"
}
$OutputRoot = [IO.Path]::GetFullPath($OutputRoot)
New-Item -ItemType Directory -Force -Path $OutputRoot | Out-Null

$logPath = Join-Path $OutputRoot "$Mode.log"
$stdoutPath = Join-Path $OutputRoot "$Mode.stdout.log"
$stderrPath = Join-Path $OutputRoot "$Mode.stderr.log"
$reportPath = Join-Path $OutputRoot "$Mode-report"
$resultPath = Join-Path $OutputRoot "$Mode-result.json"
Remove-Item -LiteralPath $logPath, $stdoutPath, $stderrPath, $resultPath -Force -ErrorAction SilentlyContinue
Remove-Item -LiteralPath $reportPath -Recurse -Force -ErrorAction SilentlyContinue

$testFilter = if ($Mode -eq 'TransportProbe') { 'Tamer.TransportProbe.NoTests' } else { 'Tamer' }
$execCmds = "Automation RunTests $testFilter;Quit"
$testExit = 'Automation Test Queue Empty'
$arguments = @(
    $Project,
    '-Unattended',
    '-NullRHI',
    '-NoSplash',
    '-NoSound',
    '-NoP4',
    '-NoAssetRegistryCache',
    '-NoShaderDDC',
    '-ddc=noshared',
    "-ExecCmds=$execCmds",
    "-TestExit=$testExit",
    "-ReportExportPath=$reportPath",
    "-AbsLog=$logPath"
)

$psi = [Diagnostics.ProcessStartInfo]::new()
$psi.FileName = $UnrealEditorCmd
$psi.WorkingDirectory = Split-Path -Parent $Project
$psi.UseShellExecute = $false
$psi.CreateNoWindow = $true
$psi.RedirectStandardOutput = $true
$psi.RedirectStandardError = $true
foreach ($argument in $arguments) {
    [void]$psi.ArgumentList.Add($argument)
}

$stopwatch = [Diagnostics.Stopwatch]::StartNew()
$process = [Diagnostics.Process]::new()
$process.StartInfo = $psi
[void]$process.Start()
$stdoutTask = $process.StandardOutput.ReadToEndAsync()
$stderrTask = $process.StandardError.ReadToEndAsync()
$timedOut = -not $process.WaitForExit($TimeoutSeconds * 1000)
if ($timedOut) {
    $process.Kill($true)
    $process.WaitForExit()
}
else {
    $process.WaitForExit()
}
$stopwatch.Stop()
[IO.File]::WriteAllText($stdoutPath, $stdoutTask.Result, [Text.UTF8Encoding]::new($false))
[IO.File]::WriteAllText($stderrPath, $stderrTask.Result, [Text.UTF8Encoding]::new($false))
$exitCode = if ($timedOut) { 124 } else { $process.ExitCode }

$logText = if (Test-Path -LiteralPath $logPath) { [IO.File]::ReadAllText($logPath) } else { '' }
$commandLine = [regex]::Match($logText, '(?m)^LogInit: Command Line:.*$').Value
$checks = [ordered]@{
    ExecCmds = $commandLine.Contains('-ExecCmds=') -and $commandLine.Contains($execCmds)
    TestExit = $commandLine.Contains('-TestExit=') -and $commandLine.Contains('Automation Test Queue Empty')
    ReportExportPath = $commandLine.Contains('-ReportExportPath=') -and $commandLine.Contains($reportPath)
    AbsLog = $commandLine.Contains('-AbsLog=') -and $commandLine.Contains($logPath)
}
$transportPassed = (-not $timedOut) -and -not ($checks.Values -contains $false)

$reportFiles = @()
if (Test-Path -LiteralPath $reportPath -PathType Container) {
    $reportFiles = @(Get-ChildItem -LiteralPath $reportPath -File -Recurse | ForEach-Object FullName)
}
$started = ([regex]::Matches($logText, '(?im)Test Started|Automation Test Started|Starting test')).Count
$passed = ([regex]::Matches($logText, '(?im)Test Completed.*Success|Automation Test Succeeded|Result=Success')).Count
$failed = ([regex]::Matches($logText, '(?im)Test Completed.*Fail|Automation Test Failed|Result=Fail')).Count
$runtimeLines = @($logText -split "`r?`n" | Where-Object {
    $_ -notmatch '^(LogCsvProfiler: Display: Metadata set : commandline=|LogInit: Command Line:)'
})
$runtimeText = $runtimeLines -join "`n"
$ready = $runtimeText.Contains('Ready to start automation')
$commandExecuted = $runtimeText.Contains("Cmd: $execCmds")
$noTestsMatched = $runtimeText.Contains("No automation tests matched '$testFilter'")
$runtimeCompleted = [regex]::IsMatch($runtimeText, '(?m)\*\*\*\* TEST COMPLETE\. EXIT CODE:')
$queueEmpty = [regex]::IsMatch($runtimeText, '(?m)^.*Automation Test Queue Empty.*$')

$reportIndexPath = Join-Path $reportPath "index.json"
$reportParseError = $null
$reportTests = @()
$reportSummary = [ordered]@{
    Exists = Test-Path -LiteralPath $reportIndexPath -PathType Leaf
    Succeeded = 0
    SucceededWithWarnings = 0
    Failed = 0
    NotRun = 0
    InProcess = 0
    TestCount = 0
    AllStatesSuccess = $false
    CountsMatchLog = $false
}
if ($reportSummary.Exists) {
    try {
        $report = Get-Content -LiteralPath $reportIndexPath -Raw | ConvertFrom-Json
        $reportTests = @($report.tests | ForEach-Object { [ordered]@{ Name = $_.fullTestPath; State = $_.state } })
        $reportSummary.Succeeded = [int]$report.succeeded
        $reportSummary.SucceededWithWarnings = [int]$report.succeededWithWarnings
        $reportSummary.Failed = [int]$report.failed
        $reportSummary.NotRun = [int]$report.notRun
        $reportSummary.InProcess = [int]$report.inProcess
        $reportSummary.TestCount = $reportTests.Count
        $reportSummary.AllStatesSuccess = $reportTests.Count -gt 0 -and @($reportTests | Where-Object State -ne "Success").Count -eq 0
        $reportSummary.CountsMatchLog = $reportSummary.TestCount -eq $started -and $reportSummary.Succeeded -eq $passed -and $reportSummary.Failed -eq $failed
    }
    catch {
        $reportParseError = $_.Exception.Message
    }
}
$reportValid = $reportSummary.Exists -and -not $reportParseError -and $reportSummary.Succeeded -gt 0 -and
    $reportSummary.SucceededWithWarnings -eq 0 -and $reportSummary.Failed -eq 0 -and
    $reportSummary.NotRun -eq 0 -and $reportSummary.InProcess -eq 0 -and
    $reportSummary.AllStatesSuccess -and $reportSummary.CountsMatchLog

if ($timedOut) {
    $classification = 'TIMEOUT'
}
elseif (-not $transportPassed) {
    $classification = 'TRANSPORT_ERROR'
}
elseif (-not ($ready -and $commandExecuted -and $runtimeCompleted)) {
    $classification = 'INCOMPLETE_RUN'
}
elseif ($Mode -eq 'TransportProbe') {
    $classification = 'TRANSPORT_OK'
}
elseif ($noTestsMatched) {
    $classification = 'NO_TESTS_DISCOVERED'
}
elseif ($failed -gt 0 -or $exitCode -ne 0) {
    $classification = 'TEST_FAILURE'
}
elseif ($reportParseError -or -not $reportSummary.Exists) {
    $classification = "REPORT_ERROR"
}
elseif (-not $reportValid) {
    $classification = "TEST_FAILURE"
}
else {
    $classification = 'PASS'
}

$result = [ordered]@{
    Mode = $Mode
    Classification = $classification
    TransportPassed = $transportPassed
    TimedOut = $timedOut
    ExitCode = $exitCode
    DurationSeconds = [math]::Round($stopwatch.Elapsed.TotalSeconds, 3)
    Checks = $checks
    UnrealCommandLine = $commandLine
    Automation = [ordered]@{
        Ready = $ready
        CommandExecuted = $commandExecuted
        RuntimeCompleted = $runtimeCompleted
        NoTestsMatched = $noTestsMatched
        QueueEmpty = $queueEmpty
        Started = $started
        Passed = $passed
        Failed = $failed
        ReportFileCount = $reportFiles.Count
    }
    ReportSummary = $reportSummary
    ReportTests = $reportTests
    ReportParseError = $reportParseError
    Paths = [ordered]@{
        OutputRoot = $OutputRoot
        Log = $logPath
        Stdout = $stdoutPath
        Stderr = $stderrPath
        Report = $reportPath
        Result = $resultPath
    }
}
$json = $result | ConvertTo-Json -Depth 6
[IO.File]::WriteAllText($resultPath, $json, [Text.UTF8Encoding]::new($false))
$json

if ($classification -ne "PASS" -and $classification -ne "TRANSPORT_OK") { exit 1 }
exit 0
