$adb = "C:\Users\yuvan\AppData\Local\Arduino15\packages\arduino\tools\adb\32.0.0\adb.exe"
Write-Host "[TUNNEL] ADB Reverse Keepalive started. Refreshing tcp:50005 every 30s..."
while ($true) {
    $out = & $adb reverse tcp:50005 tcp:50005 2>&1
    $ts  = Get-Date -Format "HH:mm:ss"
    if ($LASTEXITCODE -eq 0) {
        Write-Host "[$ts] [TUNNEL] OK — tcp:50005 active"
    } else {
        Write-Host "[$ts] [TUNNEL] WARN — $out"
    }
    Start-Sleep -Seconds 30
}
