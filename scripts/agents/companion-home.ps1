# companion-home.ps1 — set up / refresh the ISOLATED Codex companion CODEX_HOME
# for the project_Tamer workspace.
#
# Why: the openai-codex plugin writes every "Codex Companion Task" thread into the
# CODEX_HOME state DB (state_5.sqlite). By default that is the user's real ~/.codex,
# so harness dispatches flood the Codex Desktop history feed (upstream
# openai/codex-plugin-cc #282) and race on shared state across concurrent sessions
# and projects (#382). A private per-PROJECT CODEX_HOME fixes both. The isolated
# home is per-project — NEVER reuse another project's.
#
# Design (Windows, no admin): auth.json + config.toml are HARDLINKS to the real
# ~/.codex (shared login/models, same C: volume); bin/.sandbox/.sandbox-bin are
# JUNCTIONS (reused binaries/helpers); state_5.sqlite*, .codex-global-state.json,
# app-server-daemon/ stay LOCAL to the isolated home -> threads isolate.
#
# File symlinks need admin/Developer Mode (unavailable) -> hardlinks instead.
# Re-running RELINKS auth.json/config.toml to the CURRENT inode, healing any desync
# after a codex token refresh. Local state is never touched.
#
# Wiring: .claude/settings.json sets env.CODEX_HOME to this home, so every future
# harness session's companion broker inherits it automatically. Run once per
# machine (and after a codex auth refresh if dispatches start failing auth).

$ErrorActionPreference = 'Stop'
$ch  = Join-Path $env:USERPROFILE '.codex'
$iso = Join-Path $env:USERPROFILE '.codex-companions\project_Tamer'

if (-not (Test-Path (Join-Path $ch 'auth.json'))) { throw "real ~/.codex/auth.json not found at $ch — log in to Codex first." }
New-Item -ItemType Directory -Path $iso -Force | Out-Null

# dir junctions (reuse real binaries/sandbox) — no admin needed
foreach ($d in 'bin', '.sandbox', '.sandbox-bin') {
  $link = Join-Path $iso $d; $tgt = Join-Path $ch $d
  if (-not (Test-Path $tgt)) { continue }
  if (Test-Path $link) { [System.IO.Directory]::Delete($link, $false) }   # remove only the junction link
  New-Item -ItemType Junction -Path $link -Target $tgt | Out-Null
  Write-Output "junction  $d"
}

# file hardlinks (shared auth/config; same volume) — relink to refresh to current inode
foreach ($f in 'auth.json', 'config.toml') {
  $link = Join-Path $iso $f; $tgt = Join-Path $ch $f
  if (-not (Test-Path $tgt)) { continue }
  if (Test-Path $link) { [System.IO.File]::Delete($link) }
  New-Item -ItemType HardLink -Path $link -Target $tgt | Out-Null
  Write-Output "hardlink  $f"
}

$authOk = [bool](Get-Content (Join-Path $iso 'auth.json') -TotalCount 1 -ErrorAction SilentlyContinue)
Write-Output ""
Write-Output "isolated CODEX_HOME ready: $iso"
Write-Output "auth readable: $authOk ; local state preserved (state_5.sqlite* untouched)"
