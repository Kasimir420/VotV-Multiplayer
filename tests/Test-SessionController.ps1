param([Parameter(Mandatory)][string] $NativeDll)
$ErrorActionPreference = 'Stop'
Add-Type -Path (Join-Path $PSScriptRoot '../tools/VoidRelaySessionController.cs'),
    (Join-Path $PSScriptRoot '../tools/VoidRelayPairing.cs'),
    (Join-Path $PSScriptRoot 'session_controller_loopback.cs')
[SessionControllerLoopback]::Run((Resolve-Path -LiteralPath $NativeDll).Path)
