[CmdletBinding()]
param(
    [string]$DataRoot = ''
)

$ErrorActionPreference = 'Stop'
if ([string]::IsNullOrWhiteSpace($DataRoot)) {
    $DataRoot = Join-Path $PSScriptRoot '..\docs\data'
}
$script:Failures = [System.Collections.Generic.List[string]]::new()

function Add-Failure([string]$Message) {
    $script:Failures.Add($Message)
}

function Test-Table {
    param(
        [string]$FileName,
        [string[]]$ExpectedHeaders,
        [int]$ExpectedRows
    )

    $path = Join-Path $DataRoot $FileName
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
        Add-Failure "${FileName}: file missing"
        return @()
    }

    $header = (Get-Content -LiteralPath $path -TotalCount 1).Split(',')
    if (($header -join ',') -ne ($ExpectedHeaders -join ',')) {
        Add-Failure "${FileName}: header mismatch. expected=[$($ExpectedHeaders -join ',')] actual=[$($header -join ',')]"
    }

    $rows = @(Import-Csv -LiteralPath $path)
    if ($rows.Count -ne $ExpectedRows) {
        Add-Failure "${FileName}: expected $ExpectedRows rows, found $($rows.Count)"
    }

    $blankNames = @($rows | Where-Object { [string]::IsNullOrWhiteSpace($_.Name) })
    if ($blankNames.Count -gt 0) {
        Add-Failure "${FileName}: $($blankNames.Count) blank row keys"
    }

    $duplicates = @($rows | Group-Object Name | Where-Object Count -gt 1)
    foreach ($duplicate in $duplicates) {
        Add-Failure "${FileName}: duplicate row key '$($duplicate.Name)'"
    }

    return $rows
}

function Test-EnumColumn {
    param(
        [string]$FileName,
        [object[]]$Rows,
        [string]$Column,
        [string[]]$Allowed
    )

    foreach ($row in $Rows) {
        $value = [string]$row.$Column
        if ($value -notin $Allowed) {
            Add-Failure "$FileName/$($row.Name): invalid $Column '$value'"
        }
    }
}

function Test-BoolColumn {
    param([string]$FileName, [object[]]$Rows, [string]$Column)
    foreach ($row in $Rows) {
        if ([string]$row.$Column -notin @('TRUE','FALSE')) {
            Add-Failure "$FileName/$($row.Name): $Column must be TRUE or FALSE"
        }
    }
}

function Test-NonNegativeNumberColumn {
    param([string]$FileName, [object[]]$Rows, [string]$Column)
    foreach ($row in $Rows) {
        $parsed = 0.0
        if (-not [double]::TryParse(
            [string]$row.$Column,
            [System.Globalization.NumberStyles]::Float,
            [System.Globalization.CultureInfo]::InvariantCulture,
            [ref]$parsed
        ) -or $parsed -lt 0) {
            Add-Failure "$FileName/$($row.Name): $Column must be a non-negative number"
        }
    }
}

$monster = Test-Table 'DT_Monster.csv' @(
    'Name','DisplayName','Element','Origin','Function','Tier','Cost','Hidden',
    'BaseHP','BaseAttack','AttackRange','MoveSpeed','EvoType','Skill1','Skill2'
) 30
$synergy = Test-Table 'DT_Synergy.csv' @(
    'Name','DisplayName','Type','Tier1Count','Tier1Effect','Tier2Count',
    'Tier2Effect','DemoIncluded'
) 14
$evolution = Test-Table 'DT_Evolution.csv' @(
    'Name','BaseMonster','EvoType','XP','FormA','FormB','Note'
) 20
$relic = Test-Table 'DT_Relic.csv' @(
    'Name','DisplayName','Rarity','Category','Effect','Value','DemoIncluded'
) 19
$weapon = Test-Table 'DT_Weapon.csv' @(
    'Name','DisplayName','Role','Element','Effect','UnlockCost','DemoIncluded'
) 5
$augment = Test-Table 'DT_Augment.csv' @(
    'Name','DisplayName','Desire','Effect','Value','DemoIncluded'
) 15
$skill = Test-Table 'DT_Skill.csv' @(
    'Name','DisplayName','Type','TelegraphSec','Range','DamageMult','Cooldown',
    'StatusEffect','Note'
) 12
$zone = Test-Table 'DT_Zone.csv' @(
    'Name','DisplayName','Element','Depth','NodeType','MonsterSet','BossRow'
) 5
$typeChart = Test-Table 'DT_TypeChart.csv' @(
    'Name','Attacker','Defender','Multiplier'
) 6
$upgrade = Test-Table 'DT_TrainerUpgrade.csv' @(
    'Name','DisplayName','Category','Cost','Effect','Value'
) 11

$elements = @('Grass','Water','Fire','Neutral')
$origins = @('Critter','Beast','Avian','Aqua','Slime','Iron','Spirit','Boss')
$functions = @('Striker','Ranger','Debuffer','Mender','Vanguard')
$tiers = @('C','B','A','S','SS')
$evoTypes = @('Terminal','Linear','Branch')
$desires = @('Wrath','Gluttony','Fear','Pride','Greed')
$skillTypes = @('Melee','MeleeAOE','Ranged','AOE','Charge','Channel','Buff','Debuff','DoT','CC')
$nodeTypes = @('Start','Battle','Elite','Event','Rest','Augment','Boss')

Test-EnumColumn 'DT_Monster.csv' $monster Element $elements
Test-EnumColumn 'DT_Monster.csv' $monster Origin $origins
Test-EnumColumn 'DT_Monster.csv' $monster Function $functions
Test-EnumColumn 'DT_Monster.csv' $monster Tier $tiers
Test-EnumColumn 'DT_Monster.csv' $monster EvoType $evoTypes
Test-EnumColumn 'DT_Weapon.csv' $weapon Role $functions
Test-EnumColumn 'DT_Weapon.csv' $weapon Element $elements
Test-EnumColumn 'DT_Augment.csv' $augment Desire $desires
Test-EnumColumn 'DT_Skill.csv' $skill Type $skillTypes
Test-EnumColumn 'DT_Zone.csv' $zone Element $elements
Test-EnumColumn 'DT_Zone.csv' $zone NodeType $nodeTypes
Test-EnumColumn 'DT_TypeChart.csv' $typeChart Attacker $elements
Test-EnumColumn 'DT_TypeChart.csv' $typeChart Defender $elements
Test-EnumColumn 'DT_Evolution.csv' $evolution EvoType $evoTypes
Test-BoolColumn 'DT_Monster.csv' $monster Hidden
Test-BoolColumn 'DT_Synergy.csv' $synergy DemoIncluded
Test-BoolColumn 'DT_Relic.csv' $relic DemoIncluded
Test-BoolColumn 'DT_Weapon.csv' $weapon DemoIncluded
Test-BoolColumn 'DT_Augment.csv' $augment DemoIncluded
foreach ($column in @('Cost','BaseHP','BaseAttack','AttackRange','MoveSpeed')) {
    Test-NonNegativeNumberColumn 'DT_Monster.csv' $monster $column
}
Test-NonNegativeNumberColumn 'DT_Weapon.csv' $weapon UnlockCost
Test-NonNegativeNumberColumn 'DT_TrainerUpgrade.csv' $upgrade Cost

foreach ($row in $relic) {
    $parsedValue = 0.0
    if (-not [double]::TryParse(
        [string]$row.Value,
        [System.Globalization.NumberStyles]::Float,
        [System.Globalization.CultureInfo]::InvariantCulture,
        [ref]$parsedValue
    ) -or $parsedValue -le 0) {
        Add-Failure "DT_Relic.csv/$($row.Name): Value must be a positive number, found '$($row.Value)'"
    }
}

$startingWeapons = @($weapon | Where-Object { [int]$_.UnlockCost -eq 0 })
if ($startingWeapons.Count -ne 1 -or $startingWeapons[0].Name -ne 'WPN_Dagger') {
    Add-Failure "DT_Weapon.csv: exactly WPN_Dagger must be the sole UnlockCost=0 starting weapon"
}

$partyCostUpgrades = @($upgrade | Where-Object {
    $_.Category -eq 'PartyCost' -and $_.Effect -eq 'MaxCostBudget'
})
$partyCostGain = ($partyCostUpgrades | Measure-Object -Property Value -Sum).Sum
if ($partyCostUpgrades.Count -ne 6 -or (3 + [double]$partyCostGain) -ne 9) {
    Add-Failure "DT_TrainerUpgrade.csv: default 3 plus six PartyCost upgrades must reach hard cap 9"
}

$monsterIds = @{} 
foreach ($row in $monster) { $monsterIds[$row.Name] = $true }
foreach ($row in $evolution) {
    if (-not $monsterIds.ContainsKey($row.BaseMonster)) {
        Add-Failure "DT_Evolution.csv/$($row.Name): BaseMonster '$($row.BaseMonster)' not found in DT_Monster.csv"
    }
}
foreach ($row in $zone) {
    if (-not [string]::IsNullOrWhiteSpace($row.BossRow) -and -not $monsterIds.ContainsKey($row.BossRow)) {
        Add-Failure "DT_Zone.csv/$($row.Name): BossRow '$($row.BossRow)' not found in DT_Monster.csv"
    }
    foreach ($monsterId in @(([string]$row.MonsterSet).Split(',') | ForEach-Object { $_.Trim() } | Where-Object { $_ })) {
        if (-not $monsterIds.ContainsKey($monsterId)) {
            Add-Failure "DT_Zone.csv/$($row.Name): MonsterSet row '$monsterId' not found in DT_Monster.csv"
        }
    }
}

$startZones = @($zone | Where-Object NodeType -eq 'Start')
$bossZones = @($zone | Where-Object NodeType -eq 'Boss')
if ($startZones.Count -ne 1 -or $startZones[0].Name -ne 'ZONE_01' -or [string]::IsNullOrWhiteSpace($startZones[0].MonsterSet)) {
    Add-Failure 'DT_Zone.csv: exactly ZONE_01 must be the Start node and have a MonsterSet'
}
if ($bossZones.Count -ne 1 -or [string]::IsNullOrWhiteSpace($bossZones[0].BossRow)) {
    Add-Failure 'DT_Zone.csv: exactly one Boss node with BossRow is required'
}

$triangle = @('Grass','Water','Fire')
$expectedPairs = foreach ($attacker in $triangle) {
    foreach ($defender in $triangle) {
        if ($attacker -ne $defender) { "$attacker>$defender" }
    }
}
$actualPairs = @($typeChart | ForEach-Object { "$($_.Attacker)>$($_.Defender)" })
foreach ($pair in $expectedPairs) {
    if ($pair -notin $actualPairs) {
        Add-Failure "DT_TypeChart.csv: missing elemental pair '$pair'"
    }
}
if (@($typeChart | Where-Object { $_.Attacker -eq 'Neutral' -or $_.Defender -eq 'Neutral' }).Count -gt 0) {
    Add-Failure 'DT_TypeChart.csv: Neutral must use implicit x1.0 and have no explicit rows'
}

$requiredDemoMonsters = @('MON_01','MON_04','MON_05','MON_07','MON_TOTO')
foreach ($id in $requiredDemoMonsters) {
    if (-not $monsterIds.ContainsKey($id)) {
        Add-Failure "DT_Monster.csv: required demo row '$id' missing"
    }
}

if ($script:Failures.Count -gt 0) {
    Write-Host "DATA_LAYER_INVALID ($($script:Failures.Count) issue(s))"
    $script:Failures | ForEach-Object { Write-Host "- $_" }
    exit 1
}

Write-Host 'DATA_LAYER_OK'
Write-Host "Monster=$($monster.Count) Synergy=$($synergy.Count) Evolution=$($evolution.Count) Relic=$($relic.Count) Weapon=$($weapon.Count)"
Write-Host "Augment=$($augment.Count) Skill=$($skill.Count) Zone=$($zone.Count) TypeChart=$($typeChart.Count) TrainerUpgrade=$($upgrade.Count)"
exit 0
