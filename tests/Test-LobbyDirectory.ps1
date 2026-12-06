$ErrorActionPreference = 'Stop'
Add-Type -Path (Join-Path $PSScriptRoot '../tools/VoidRelayLobbyDirectory.cs'), (Join-Path $PSScriptRoot 'lobby_directory_loopback.cs')
[LobbyDirectoryLoopback]::Run()
