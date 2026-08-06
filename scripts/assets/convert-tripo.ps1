[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)]
    [string]$InputPath,

    [Parameter(Mandatory = $true)]
    [ValidatePattern('^[A-Za-z][A-Za-z0-9_]*$')]
    [string]$AssetName,

    [ValidateRange(0.01, 1000.0)]
    [double]$TargetHeight = 1.8,

    [switch]$Force
)

$ErrorActionPreference = 'Stop'
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$resolvedInput = (Resolve-Path -LiteralPath $InputPath).Path
$assetRoot = 'C:\develop\project_tamer_assets'
$template = Join-Path $assetRoot 'Blender\Tamer_Asset_Template.blend'
$blendOut = Join-Path $assetRoot "Blender\${AssetName}_work.blend"
$fbxOut = Join-Path $assetRoot "Exports\FBX\${AssetName}.fbx"
$reportOut = Join-Path $assetRoot "Reports\${AssetName}.json"
$script = Join-Path $repoRoot 'scripts\assets\tripo_to_unreal.py'
$blender = 'C:\Program Files\Blender Foundation\Blender 4.5\blender.exe'

foreach ($required in @($template, $script, $blender)) {
    if (-not (Test-Path -LiteralPath $required -PathType Leaf)) {
        throw "Required file was not found: $required"
    }
}

$existing = @($blendOut, $fbxOut, $reportOut) | Where-Object {
    Test-Path -LiteralPath $_ -PathType Leaf
}
if ($existing.Count -gt 0 -and -not $Force) {
    throw "Output already exists. Review it first or rerun with -Force: $($existing -join ', ')"
}

$blenderArgs = @(
    '--background', $template,
    '--python', $script,
    '--',
    '--input', $resolvedInput,
    '--asset-name', $AssetName,
    '--target-height', $TargetHeight.ToString([Globalization.CultureInfo]::InvariantCulture),
    '--blend-out', $blendOut,
    '--fbx-out', $fbxOut,
    '--report-out', $reportOut
)

& $blender @blenderArgs
if ($LASTEXITCODE -ne 0) {
    throw "Blender conversion failed with exit code $LASTEXITCODE"
}

Get-Content -LiteralPath $reportOut -Raw
