$ErrorActionPreference = 'Stop'
Add-Type -Path (Join-Path $PSScriptRoot '../tools/VoidRelayLobbyDirectory.cs'), (Join-Path $PSScriptRoot 'lobby_directory_loopback.cs')
[LobbyDirectoryLoopback]::Run()

$tool = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../tools/Start-VoidRelayLobbyDirectory.ps1')).Path
$instance = [guid]::NewGuid().ToString('N')
$lobby = 'ab' * 32
$session = 'cd' * 32
$job = Start-Job -ScriptBlock {
    param($tool, $instance)
    & $tool -Operation Serve -Instance $instance
} -ArgumentList $tool, $instance
try {
    pwsh -NoLogo -NoProfile -File $tool -Operation Publish -Instance $instance -Lobby $lobby -Session $session -Port 32123
    if ($LASTEXITCODE -ne 0) { throw 'Directory CLI publication failed.' }
    $entry = & $tool -Operation Resolve -Instance $instance -Lobby $lobby
    if ($entry.Port -ne 32123 -or $entry.Address -ne '127.0.0.1' -or $entry.Session -ne $session) {
        throw 'Directory CLI returned a different listing.'
    }
    pwsh -NoLogo -NoProfile -File $tool -Operation Remove -Instance $instance -Lobby $lobby
    if ($LASTEXITCODE -ne 0) { throw 'Directory CLI withdrawal failed.' }
    pwsh -NoLogo -NoProfile -File $tool -Operation Resolve -Instance $instance -Lobby $lobby
    if ($LASTEXITCODE -ne 1) { throw 'Withdrawn directory CLI entry remained visible.' }
} finally {
    Stop-Job -Job $job
    Remove-Job -Job $job
}
$probe = [System.IO.Pipes.NamedPipeClientStream]::new('.', "VoidRelay-Lobbies-$instance")
try {
    $probe.Connect(400)
    throw 'Directory listener remained reachable after job cancellation.'
} catch [System.TimeoutException] {
    Write-Output 'Directory CLI cross-process and listener shutdown passed.'
} finally {
    $probe.Dispose()
}
exit 0
