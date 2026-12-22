# Collects the log lines that matter for MiningOresMod into one text file.
# Run it through 2-COLLECT-LOGS.bat. Only reads the server's logs.
param([string]$ServerDir = "", [switch]$NoOpen)
$ErrorActionPreference = "Stop"
try {
    $saved = Join-Path $PSScriptRoot "server-path.local.cfg"
    if (-not $ServerDir -and (Test-Path -LiteralPath $saved)) { $ServerDir = [IO.File]::ReadAllText($saved).Trim() }
    if (-not $ServerDir) { $ServerDir = (Read-Host "Paste the full path of your DayZ server folder").Trim('"', ' ') }
    $profiles = Join-Path $ServerDir "profiles"
    if (-not (Test-Path -LiteralPath $profiles)) { throw "No profiles folder in '$ServerDir'" }

    $report = New-Object Collections.Generic.List[string]
    $all = ""
    foreach ($pattern in "*.RPT", "script*.log", "crash*.log") {
        $file = Get-ChildItem -LiteralPath $profiles -File | Where-Object { $_.Name -like $pattern } | Sort-Object LastWriteTime | Select-Object -Last 1
        if (-not $file) { continue }
        # The server may still have the file open
        $fs = New-Object IO.FileStream($file.FullName, [IO.FileMode]::Open, [IO.FileAccess]::Read, [IO.FileShare]::ReadWrite)
        $reader = New-Object IO.StreamReader($fs)
        $text = $reader.ReadToEnd()
        $reader.Close()
        $all += $text + "`n"
        $lines = $text -split "\r?\n"
        $report.Add("")
        $report.Add("===== $($file.Name)  ($($file.LastWriteTime))")
        $keepUntil = -1
        $kept = 0
        for ($i = 0; $i -lt $lines.Count -and $kept -lt 400; $i++) {
            if ($lines[$i] -match "Can't compile|SCRIPT\s+\(E\)|NULL pointer|Reason:|Virtual Machine Exception|Undefined|Can't find|requires addon|Signature|Cannot (open|load|create)") { $keepUntil = [Math]::Max($keepUntil, $i + 8) }
            elseif ($lines[$i] -match "MiningOres|ZenSkills") { $keepUntil = [Math]::Max($keepUntil, $i) }
            if ($i -le $keepUntil) { $report.Add($lines[$i]); $kept++ }
        }
        if ($kept -ge 400) { $report.Add("... cut off at 400 lines") }
    }
    if (-not $all) { throw "No logs found in $profiles. Start the server first." }

    $summary = "No rock spawn line yet. Rocks appear about 2 minutes after the server starts."
    $spawn = [regex]::Matches($all, "Spawned \d+/\d+ mining rocks at \d+ sites")
    if ($all -match "Can't compile") { $summary = "COMPILE ERROR: send this file to Claude." }
    elseif ($spawn.Count -gt 0) { $summary = "The mod loaded. " + $spawn[$spawn.Count - 1].Value + "." }
    $report.Insert(0, "RESULT: $summary")

    # Hide Steam IDs and IP addresses so the file is safe to share
    $output = ($report -join "`r`n")
    $output = [regex]::Replace($output, '\b7656\d{13}\b', '<steamid>')
    $output = [regex]::Replace($output, '\b\d{1,3}(\.\d{1,3}){3}\b', '<ip>')
    $outFile = Join-Path $ServerDir "mining-report.txt"
    [IO.File]::WriteAllText($outFile, $output, (New-Object System.Text.UTF8Encoding($false)))
    Write-Host "RESULT: $summary"
    Write-Host "Saved: $outFile"
    if (-not $NoOpen) { Start-Process notepad.exe -ArgumentList "`"$outFile`"" }
    exit 0
} catch {
    Write-Host "STOPPED: $($_.Exception.Message)" -ForegroundColor Red
    exit 1
}
