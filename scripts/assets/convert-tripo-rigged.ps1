[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)]
    [string]$InputPath,

    [Parameter(Mandatory = $true)]
    [ValidatePattern('^[A-Za-z][A-Za-z0-9_]*$')]
    [string]$AssetName,

    [ValidateRange(0.01, 1000.0)]
    [double]$TargetHeight = 1.6,

    [switch]$Force
)

$ErrorActionPreference = 'Stop'
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\\..')).Path
$resolvedInput = (Resolve-Path -LiteralPath $InputPath).Path
$assetRoot = 'C:\\develop\\project_tamer_assets'
$blendOut = Join-Path $assetRoot "Blender\\${AssetName}_source.blend"
$fbxOut = Join-Path $assetRoot "Exports\\FBX\\${AssetName}.fbx"
$reportOut = Join-Path $assetRoot "Reports\\${AssetName}.json"
$script = Join-Path $repoRoot 'scripts\\assets\\tripo_rigged_to_unreal.py'
$blender = 'C:\\Program Files\\Blender Foundation\\Blender 4.5\\blender.exe'

foreach ($required in @($script, $blender)) {
    if (-not (Test-Path -LiteralPath $required -PathType Leaf)) {
        throw "Required file was not found: $required"
    }
}

$outputs = @(
    $blendOut, $fbxOut, $reportOut,
    (Join-Path $assetRoot "Exports\\FBX\\${AssetName}_NlaTrack.fbx"),
    (Join-Path $assetRoot "Exports\\FBX\\${AssetName}_NlaTrack_001.fbx")
)
$existing = $outputs | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf }
if ($existing.Count -gt 0 -and -not $Force) {
    throw "Output already exists. Review it first or rerun with -Force: $($existing -join ', ')"
}

# Validate entirely in a same-volume staging tree.  A success report is promoted
# last, so `-Force` never leaves a new report claiming success for partial FBX.
$stageRoot = Join-Path $assetRoot (".a01-stage-" + [guid]::NewGuid().ToString('N'))
$stageBlend = Join-Path $stageRoot "Blender\\${AssetName}_source.blend"
$stageFbx = Join-Path $stageRoot "Exports\\FBX\\${AssetName}.fbx"
$stageReport = Join-Path $stageRoot "Reports\\${AssetName}.json"
New-Item -ItemType Directory -Force -Path (Split-Path $stageBlend), (Split-Path $stageFbx), (Split-Path $stageReport) | Out-Null

try {
    & $blender --background --factory-startup --python $script -- `
        --input $resolvedInput `
        --asset-name $AssetName `
        --target-height $TargetHeight.ToString([Globalization.CultureInfo]::InvariantCulture) `
        --blend-out $stageBlend `
        --fbx-out $stageFbx `
        --report-out $stageReport
    if ($LASTEXITCODE -ne 0 -or -not (Test-Path -LiteralPath $stageReport -PathType Leaf)) {
        throw "Blender rigged conversion failed with exit code $LASTEXITCODE"
    }
    $promotions = @(
        @{ Source = $stageBlend; Destination = $blendOut },
        @{ Source = $stageFbx; Destination = $fbxOut },
        @{ Source = (Join-Path $stageRoot "Exports\\FBX\\${AssetName}_NlaTrack.fbx"); Destination = (Join-Path $assetRoot "Exports\\FBX\\${AssetName}_NlaTrack.fbx") },
        @{ Source = (Join-Path $stageRoot "Exports\\FBX\\${AssetName}_NlaTrack_001.fbx"); Destination = (Join-Path $assetRoot "Exports\\FBX\\${AssetName}_NlaTrack_001.fbx") }
    )
    $stageTextures = Join-Path $stageRoot "Textures\\$AssetName"
    if (Test-Path -LiteralPath $stageTextures -PathType Container) {
        $finalTextures = Join-Path $assetRoot "Textures\\$AssetName"
        Get-ChildItem -LiteralPath $stageTextures -File | ForEach-Object {
            $promotions += @{ Source = $_.FullName; Destination = (Join-Path $finalTextures $_.Name) }
        }
    }
    $canonicalStageRoot = [IO.Path]::GetFullPath($stageRoot)
    $canonicalAssetRoot = [IO.Path]::GetFullPath($assetRoot)
    function Rebase-StagedReportPaths([object] $Value) {
        if ($Value -is [string]) {
            return $Value.Replace($stageRoot, $assetRoot).Replace($canonicalStageRoot, $canonicalAssetRoot)
        }
        if ($Value -is [System.Collections.IEnumerable] -and -not ($Value -is [pscustomobject])) {
            return @($Value | ForEach-Object { Rebase-StagedReportPaths $_ })
        }
        if ($Value -is [pscustomobject]) {
            foreach ($property in $Value.PSObject.Properties) {
                $property.Value = Rebase-StagedReportPaths $property.Value
            }
        }
        return $Value
    }
    $reportObject = Get-Content -LiteralPath $stageReport -Raw | ConvertFrom-Json
    $reportText = (Rebase-StagedReportPaths $reportObject | ConvertTo-Json -Depth 100)
    $stageFinalReport = Join-Path $stageRoot "Reports\\${AssetName}_promoted.json"
    [IO.File]::WriteAllText($stageFinalReport, $reportText, [Text.UTF8Encoding]::new($false))
    $promotions += @{ Source = $stageFinalReport; Destination = $reportOut }

    # File-level backup/restore makes a multi-file promotion all-or-rollback.
    # Every backup is on the same volume and every removal targets only a file
    # newly created by this invocation.
    $backupRoot = Join-Path $stageRoot 'promotion-backup'
    $backups = @()
    for ($index = 0; $index -lt $promotions.Count; $index++) {
        $destination = $promotions[$index].Destination
        $backup = Join-Path $backupRoot "$index.bin"
        $existed = Test-Path -LiteralPath $destination -PathType Leaf
        if ($existed) {
            [IO.Directory]::CreateDirectory((Split-Path $backup)) | Out-Null
            [IO.File]::Copy($destination, $backup, $true)
        }
        $backups += @{ Destination = $destination; Backup = $backup; Existed = $existed }
    }
    try {
        $failAfterText = [Environment]::GetEnvironmentVariable('A01_PROMOTION_FAIL_AFTER')
        $failAfter = 0
        if (-not [string]::IsNullOrWhiteSpace($failAfterText) -and -not [int]::TryParse($failAfterText, [ref]$failAfter)) {
            throw 'A01_PROMOTION_FAIL_AFTER must be an integer when explicitly set'
        }
        $promotionCount = 0
        foreach ($promotion in $promotions) {
            [IO.Directory]::CreateDirectory((Split-Path $promotion.Destination)) | Out-Null
            [IO.File]::Copy($promotion.Source, $promotion.Destination, $true)
            $promotionCount++
            if ($failAfter -gt 0 -and $promotionCount -ge $failAfter) {
                throw "Injected promotion failure after $promotionCount files (A01_PROMOTION_FAIL_AFTER)"
            }
        }
    }
    catch {
        foreach ($backup in $backups) {
            if ($backup.Existed) {
                [IO.File]::Copy($backup.Backup, $backup.Destination, $true)
            }
            elseif (Test-Path -LiteralPath $backup.Destination -PathType Leaf) {
                Remove-Item -LiteralPath $backup.Destination -Force
            }
        }
        throw
    }
}
finally {
    if (Test-Path -LiteralPath $stageRoot -PathType Container) {
        Remove-Item -LiteralPath $stageRoot -Recurse -Force
    }
}

Get-Content -LiteralPath $reportOut -Raw
