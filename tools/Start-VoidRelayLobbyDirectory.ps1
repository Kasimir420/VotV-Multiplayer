[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [ValidateSet('Serve', 'Publish', 'Resolve', 'Remove')]
    [string] $Operation,
    [string] $Instance = 'local',
    [string] $Lobby,
    [string] $Session,
    [ipaddress] $Address = '127.0.0.1',
    [uint16] $Port
)

$ErrorActionPreference = 'Stop'
if (-not ('VoidRelayLobbyDirectory' -as [type])) {
    Add-Type -Path (Join-Path $PSScriptRoot 'VoidRelayLobbyDirectory.cs')
}
switch ($Operation) {
    'Serve' {
        Write-Output "VoidRelay directory '$Instance' is listening on a current-user local named pipe."
        $stop = [System.Threading.CancellationTokenSource]::new()
        $server = [VoidRelayLobbyDirectory]::Serve($Instance, [TimeSpan]::FromSeconds(30), $stop.Token)
        try {
            while (-not $server.IsCompleted) {
                Start-Sleep -Milliseconds 100
            }
            $server.GetAwaiter().GetResult()
        } finally {
            $stop.Cancel()
            $stop.Dispose()
        }
    }
    'Publish' {
        $entry = [VoidRelayLobbyDirectory]::Entry($Lobby, $Session, $Address.GetAddressBytes(), $Port)
        if (-not [VoidRelayLobbyDirectory]::Register($Instance, $entry).GetAwaiter().GetResult()) { exit 1 }
    }
    'Resolve' {
        $entry = [VoidRelayLobbyDirectory]::Lookup($Instance, $Lobby).GetAwaiter().GetResult()
        if ($null -eq $entry) { exit 1 }
        [pscustomobject]@{
            Lobby = [Convert]::ToHexString([byte[]]$entry[0..31])
            Session = [Convert]::ToHexString([byte[]]$entry[32..63])
            Address = ([ipaddress]::new([byte[]]$entry[64..67])).ToString()
            Port = ([int]$entry[68] * 256) + $entry[69]
        }
    }
    'Remove' {
        if (-not [VoidRelayLobbyDirectory]::Unregister($Instance, $Lobby).GetAwaiter().GetResult()) { exit 1 }
    }
}
