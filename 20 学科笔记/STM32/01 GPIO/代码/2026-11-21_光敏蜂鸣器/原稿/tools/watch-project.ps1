$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$hash = [Security.Cryptography.SHA256]::Create()
$key = [BitConverter]::ToString($hash.ComputeHash([Text.Encoding]::UTF8.GetBytes($projectRoot.ToLowerInvariant()))).Replace('-', '')
$hash.Dispose()
$watchMutex = New-Object Threading.Mutex($false, ('Local\STM32Watch_' + $key))
$owned = $false
try {
    try { $owned = $watchMutex.WaitOne(0) } catch [Threading.AbandonedMutexException] { $owned = $true }
    if (!$owned) { Write-Host '[STM32 sync] already running'; exit 0 }
    $previous = $null
    while ($true) {
        # Only file membership matters. Editing file contents does not rewrite the project.
        $files = @(foreach ($dir in @('user', 'my_lib', 'Hardware', 'std_periph_driver')) {
            Get-ChildItem -LiteralPath (Join-Path $projectRoot $dir) -File -Recurse |
                Where-Object { $_.Extension -in '.c', '.h' } |
                Select-Object -ExpandProperty FullName
        })
        $signature = ($files | Sort-Object) -join "`n"
        if ($signature -cne $previous) {
            Write-Host '[STM32 sync] syncing'
            & powershell.exe -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'project.ps1') -Action Configure
            if ($LASTEXITCODE -eq 0) {
                $previous = $signature
                Write-Host '[STM32 sync] ready'
            } else {
                Write-Host '[STM32 sync] failed; retrying after file changes settle'
            }
        }
        Start-Sleep -Seconds 2
    }
} catch {
    Write-Host ('[STM32 sync] error: ' + $_.Exception.Message)
    exit 1
} finally {
    if ($owned) { $watchMutex.ReleaseMutex() }
    $watchMutex.Dispose()
}
