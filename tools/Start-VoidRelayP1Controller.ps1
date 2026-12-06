[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [ValidateSet('Pair', 'Run')]
    [string] $Operation,
    [Parameter(Mandatory)]
    [string] $Profile,
    [string] $GameRoot,
    [string] $PrivateHostAddress,
    [string] $PublicHostAddress,
    [string] $GuestPublicAddress,
    [ValidateRange(1,65535)]
    [int] $Port = 32260
)

$ErrorActionPreference = 'Stop'
Add-Type -Path (Join-Path $PSScriptRoot 'VoidRelaySessionController.cs'),
    (Join-Path $PSScriptRoot 'VoidRelayPairing.cs')
if ($Operation -eq 'Pair') {
    [VoidRelayPairing]::Generate(
        $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Profile),
        $PrivateHostAddress,
        $Port,
        $PublicHostAddress,
        $GuestPublicAddress
    )
    Write-Output 'Created independent host and guest pairing profiles. Share only the guest folder privately.'
    return
}

$target = (Resolve-Path -LiteralPath $GameRoot).Path
$mods = Join-Path $target 'VotV/Binaries/Win64/ue4ss/Mods'
if (-not (Test-Path -LiteralPath "$mods/VoidRelaySession/enabled.txt" -PathType Leaf)) {
    throw 'Install the VoidRelaySession component in the separate test copy first.'
}
$controller = [VoidRelaySessionController]::new(
    "$mods/VoidRelay/dlls/main.dll",
    (Resolve-Path -LiteralPath $Profile).Path
)
$stop = [System.Threading.CancellationTokenSource]::new()
try {
    $worker = $controller.Watch("$mods/VoidRelaySession/runtime", $stop.Token)
    while (-not $worker.IsCompleted) { Start-Sleep -Milliseconds 100 }
    $worker.GetAwaiter().GetResult()
} finally {
    $stop.Cancel()
    try { if ($worker) { $worker.GetAwaiter().GetResult() } }
    finally {
        $stop.Dispose()
        $controller.Dispose()
    }
}
