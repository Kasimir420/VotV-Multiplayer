param([string] $NativeDll)

$ErrorActionPreference = 'Stop'
Add-Type -Path (Join-Path $PSScriptRoot 'authenticated_loopback.cs'),
    (Join-Path $PSScriptRoot 'native_adapter_loopback.cs'),
    (Join-Path $PSScriptRoot '../tools/VoidRelayLobbyDirectory.cs')
[AuthenticatedLoopback]::Run()
if ($NativeDll) {
    [AuthenticatedLoopback]::RunNative((Resolve-Path -LiteralPath $NativeDll).Path)
}
