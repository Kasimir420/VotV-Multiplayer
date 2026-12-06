$ErrorActionPreference = 'Stop'
Add-Type -Path (Join-Path $PSScriptRoot 'authenticated_loopback.cs')
[AuthenticatedLoopback]::Run()
