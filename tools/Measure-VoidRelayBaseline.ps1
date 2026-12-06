[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [ValidateRange(1, 2147483647)]
    [int] $ProcessId,

    [Parameter(Mandatory)]
    [string] $OutputPath,

    [ValidateRange(1, 300)]
    [int] $Seconds = 60,

    [ValidateRange(0, 60)]
    [int] $DelaySeconds = 10
)

$ErrorActionPreference = 'Stop'
if (Test-Path -LiteralPath $OutputPath) {
    throw 'The output file already exists. Choose a new path.'
}

$process = Get-Process -Id $ProcessId
$startTime = $process.StartTime
$logicalProcessors = [Environment]::ProcessorCount
if ($DelaySeconds -gt 0) {
    Start-Sleep -Seconds $DelaySeconds
}

$previous = Get-Process -Id $ProcessId
if ($previous.StartTime -ne $startTime) {
    throw 'The selected process changed before sampling.'
}
$previousCpu = $previous.TotalProcessorTime.TotalSeconds
$clock = [Diagnostics.Stopwatch]::StartNew()
$previousSeconds = 0.0

$samples = for ($sample = 1; $sample -le $Seconds; $sample++) {
    Start-Sleep -Seconds 1
    $current = Get-Process -Id $ProcessId
    if ($current.StartTime -ne $startTime) {
        throw 'The selected process changed during sampling.'
    }
    $elapsed = $clock.Elapsed.TotalSeconds
    $cpu = $current.TotalProcessorTime.TotalSeconds
    [pscustomobject]@{
        utc = [DateTime]::UtcNow.ToString('o')
        elapsed_seconds = [Math]::Round($elapsed, 3)
        process_cpu_percent_total = [Math]::Round(
            100 * ($cpu - $previousCpu) / ($elapsed - $previousSeconds) / $logicalProcessors, 2)
        working_set_mib = [Math]::Round($current.WorkingSet64 / 1MB, 2)
    }
    $previousCpu = $cpu
    $previousSeconds = $elapsed
}

$samples | Export-Csv -LiteralPath $OutputPath -NoTypeInformation -NoClobber
Write-Output "Recorded $($samples.Count) samples for process $ProcessId."
