[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [string] $GameRoot
)

$ErrorActionPreference = 'Stop'
$targetVersion = '0.10.0_2'
$expectedFiles = [ordered]@{
    'VotV/Binaries/Win64/VotV-Win64-Shipping.exe' = '5E690D8F62FE6CE5B9D46815DD05CED45E52A4F110E91F0B6248BBACBE96F6CC'
    'VotV/Content/Paks/VotV-WindowsNoEditor.pak' = '4AB1A550DABD65BD14111AB70140B0545C2633E3C68F6BE19E6BB70CAD88E53E'
}

try {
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
exit 0
