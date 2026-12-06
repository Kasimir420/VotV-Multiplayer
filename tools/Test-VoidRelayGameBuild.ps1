[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [string] $GameRoot,

    [switch] $VerifyTitleInstall
)

$ErrorActionPreference = 'Stop'
$targetVersion = '0.10.0_2'
$expectedFiles = [ordered]@{
    'VotV/Binaries/Win64/VotV-Win64-Shipping.exe' = '5E690D8F62FE6CE5B9D46815DD05CED45E52A4F110E91F0B6248BBACBE96F6CC'
    'VotV/Content/Paks/VotV-WindowsNoEditor.pak' = '4AB1A550DABD65BD14111AB70140B0545C2633E3C68F6BE19E6BB70CAD88E53E'
}

try {
    if ($VerifyTitleInstall) {
        $modFiles = @(
            'VoidRelay/enabled.txt'
            'VoidRelay/dlls/main.dll'
            'VoidRelayMenu/enabled.txt'
            'VoidRelayMenu/scripts/main.lua'
        )
        $packageMods = Join-Path $PSScriptRoot 'ue4ss/Mods'
        $installedMods = Join-Path $GameRoot 'VotV/Binaries/Win64/ue4ss/Mods'
        foreach ($relativePath in $modFiles) {
            $expected = Join-Path $packageMods $relativePath
            $installed = Join-Path $installedMods $relativePath
            if (-not (Test-Path -LiteralPath $expected -PathType Leaf)) {
                [Console]::Error.WriteLine("Incomplete artifact: missing ue4ss/Mods/$relativePath. Run this check from the extracted full artifact.")
                exit 2
            }
            if (-not (Test-Path -LiteralPath $installed -PathType Leaf)) {
                [Console]::Error.WriteLine("Incomplete installation: missing ue4ss/Mods/$relativePath. Copy both mod folders from this artifact.")
                exit 1
            }
            if ((Get-FileHash -LiteralPath $expected).Hash -ne (Get-FileHash -LiteralPath $installed).Hash) {
                [Console]::Error.WriteLine("Outdated or mismatched installation: ue4ss/Mods/$relativePath differs from this artifact.")
                exit 1
            }
        }
    }

    foreach ($relativePath in $expectedFiles.Keys) {
        $path = Join-Path -Path $GameRoot -ChildPath $relativePath
        if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
            [Console]::Error.WriteLine("Game build could not be verified. Missing file: $relativePath")
            exit 2
        }

        $observedHash = (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash
        if ($observedHash -ne $expectedFiles[$relativePath]) {
            [Console]::Error.WriteLine("Unsupported Voices of the Void build. Expected official $targetVersion bytes for $relativePath.")
            exit 1
        }
    }
} catch {
    [Console]::Error.WriteLine("Game build could not be verified. $($_.Exception.Message)")
    exit 2
}

Write-Output "Verified Voices of the Void $targetVersion base files."
if ($VerifyTitleInstall) {
    Write-Output 'Verified that both installed VoidRelay components match this artifact.'
}
exit 0
