# Packs, signs and installs MiningOresMod on a local DayZ server for testing.
# Run it through 1-INSTALL-TEST.bat. Safe to run again after every code change.
#
# It never edits start.bat or serverDZ.cfg. It creates start_mining_test.bat next to them.
param(
    [string]$ServerDir = "",
    [string]$ToolsDir = "",
    [string]$KeyDir = ""
)
$ErrorActionPreference = "Stop"
$ModName = "MiningOresMod"
$KeyName = "DayZStatic"
$Utf8 = New-Object System.Text.UTF8Encoding($false)
$Repo = Split-Path -Parent $PSScriptRoot
$Source = Join-Path $Repo "mods/$ModName"

function Step($text) { Write-Host ""; Write-Host "== $text" -ForegroundColor Cyan }
function Ok($text)   { Write-Host "   OK  $text" -ForegroundColor Green }
function Warn($text) { Write-Host "   !!  $text" -ForegroundColor Yellow }

function Get-SteamLibraries {
    $steam = $null
    try { $steam = (Get-ItemProperty "HKCU:\Software\Valve\Steam").SteamPath } catch { }
    if (-not $steam) { return @() }
    $libs = @($steam)
    $vdf = Join-Path $steam "steamapps/libraryfolders.vdf"
    if (Test-Path -LiteralPath $vdf) {
        foreach ($m in [regex]::Matches([IO.File]::ReadAllText($vdf), '"path"\s+"([^"]+)"')) {
            $libs += $m.Groups[1].Value.Replace("\\", "\")
        }
    }
    return $libs
}

function Find-Folder($given, $steamName, $mustContain, $question) {
    $candidates = @()
    if ($given) { $candidates += $given }
    else { foreach ($lib in Get-SteamLibraries) { $candidates += (Join-Path $lib "steamapps/common/$steamName") } }
    foreach ($c in $candidates) {
        if (Test-Path -LiteralPath (Join-Path $c $mustContain)) { return (Resolve-Path -LiteralPath $c).Path }
    }
    if ($given) { throw "'$given' does not contain $mustContain" }
    $answer = (Read-Host $question).Trim('"', ' ')
    if (-not $answer -or -not (Test-Path -LiteralPath (Join-Path $answer $mustContain))) {
        throw "'$answer' does not contain $mustContain"
    }
    return (Resolve-Path -LiteralPath $answer).Path
}

# Writes an uncompressed PBO (what Addon Builder makes with "pack only")
function Write-Pbo($folder, $prefix, $outFile) {
    $root = (Resolve-Path -LiteralPath $folder).Path.TrimEnd('\', '/')
    $files = @()
    foreach ($f in Get-ChildItem -LiteralPath $root -Recurse -File) {
        $rel = $f.FullName.Substring($root.Length + 1).Replace("/", "\")
        if ($rel -like "docs\*" -or $rel -like "*.md") { continue }
        $files += [pscustomobject]@{ Name = $rel; Bytes = [IO.File]::ReadAllBytes($f.FullName) }
    }
    $files = @($files | Sort-Object { $_.Name.ToLowerInvariant() })

    $ms = New-Object IO.MemoryStream
    $w = New-Object IO.BinaryWriter($ms)
    $ascii = [Text.Encoding]::ASCII
    $w.Write([byte]0)
    $w.Write($ascii.GetBytes("sreV"))
    $w.Write((New-Object byte[] 16))
    $w.Write($ascii.GetBytes("prefix")); $w.Write([byte]0)
    $w.Write($ascii.GetBytes($prefix));  $w.Write([byte]0)
    $w.Write([byte]0)
    foreach ($f in $files) {
        $w.Write($ascii.GetBytes($f.Name)); $w.Write([byte]0)
        $w.Write((New-Object byte[] 16))          # method, original size, reserved, time
        $w.Write([int]$f.Bytes.Length)
    }
    $w.Write((New-Object byte[] 21))              # end of header
    foreach ($f in $files) { if ($f.Bytes.Length -gt 0) { $w.Write([byte[]]$f.Bytes) } }
    $w.Flush()
    $body = $ms.ToArray()
    $sha = [Security.Cryptography.SHA1]::Create()
    $hash = $sha.ComputeHash($body)
    $out = [IO.File]::Create($outFile)
    try {
        $out.Write($body, 0, $body.Length)
        $out.WriteByte(0)
        $out.Write($hash, 0, $hash.Length)
    } finally { $out.Close() }
    return $files.Count
}

try {
    Step "Finding the server and DayZ Tools"
    $ServerDir = Find-Folder $ServerDir "DayZServer" "DayZServer_x64.exe" "Paste the full path of your DayZ server folder"
    Ok "Server: $ServerDir"
    $ToolsDir = Find-Folder $ToolsDir "DayZ Tools" "Bin/DsUtils/DSSignFile.exe" "Paste the full path of the DayZ Tools folder (free in Steam under Library > Tools)"
    Ok "Tools:  $ToolsDir"
    if (Get-Process -Name "DayZServer_x64" -ErrorAction SilentlyContinue) {
        throw "The DayZ server is running. Close it, then run this again."
    }

    $startBat = Join-Path $ServerDir "start.bat"
    if (-not (Test-Path -LiteralPath $startBat)) { throw "No start.bat in $ServerDir. Copy the one from this repo there first." }
    $lines = [Collections.Generic.List[string]]([IO.File]::ReadAllLines($startBat))
    $modLine = -1
    for ($i = 0; $i -lt $lines.Count; $i++) { if ($lines[$i] -match '^\s*set\s+"?MODS=@') { $modLine = $i } }
    if ($modLine -lt 0) { throw "Could not find the 'set MODS=@...' line in start.bat" }
    if ($lines[$modLine] -notmatch 'ZensSkillPerkTree') { throw "start.bat does not load @ZensSkillPerkTree, which this mod needs" }
    $modList = ($lines[$modLine] -replace '^\s*set\s+"?MODS=', '').Trim('"', ' ')
    foreach ($mod in $modList.Split(";")) {
        if ($mod -and $mod -ne "@$ModName" -and -not (Test-Path -LiteralPath (Join-Path $ServerDir $mod))) { Warn "Missing mod folder: $mod (the server will not start without it)" }
    }

    $cfgPath = Join-Path $ServerDir "serverDZ.cfg"
    if (-not (Test-Path -LiteralPath $cfgPath)) { throw "No serverDZ.cfg in $ServerDir" }
    $template = [regex]::Match([IO.File]::ReadAllText($cfgPath), '(?m)^\s*template\s*=\s*"([^"]+)"').Groups[1].Value
    $mission = Join-Path $ServerDir "mpmissions/$template"
    $ecoPath = Join-Path $mission "cfgeconomycore.xml"
    if (-not $template -or -not (Test-Path -LiteralPath $ecoPath)) { throw "Could not find the mission's cfgeconomycore.xml ($ecoPath)" }
    $eco = [IO.File]::ReadAllText($ecoPath)
    if ($eco -notmatch '<ce\s+folder="custom"\s*>') { throw "cfgeconomycore.xml has no <ce folder=""custom""> block. Copy the version from this repo first." }

    Step "Backing up"
    $backup = Join-Path $ServerDir "backup_before_mining"
    $zenPath = Join-Path $ServerDir "profiles/Zenarchist/Skills/ZenSkillsConfig.json"
    if (Test-Path -LiteralPath (Join-Path $backup "done.txt")) {
        Ok "Already backed up in $backup"
    } else {
        New-Item -ItemType Directory -Force -Path $backup | Out-Null
        Copy-Item -LiteralPath $ecoPath -Destination $backup -Force
        if (Test-Path -LiteralPath $zenPath) { Copy-Item -LiteralPath $zenPath -Destination $backup -Force }
        foreach ($s in Get-ChildItem -LiteralPath $mission -Directory -Filter "storage_*") {
            Copy-Item -LiteralPath $s.FullName -Destination $backup -Recurse -Force
        }
        [IO.File]::WriteAllText((Join-Path $backup "done.txt"), "Made " + (Get-Date), $Utf8)
        Ok "World save and changed files copied to $backup"
    }

    Step "Packing and signing the mod"
    $modDir = Join-Path $ServerDir "@$ModName"
    $addons = Join-Path $modDir "addons"
    $modKeys = Join-Path $modDir "keys"
    New-Item -ItemType Directory -Force -Path $addons, $modKeys | Out-Null
    $pbo = Join-Path $addons "$ModName.pbo"
    Get-ChildItem -LiteralPath $addons -Filter "$ModName.pbo*" | Remove-Item -Force
    $count = Write-Pbo $Source $ModName $pbo
    Ok "Packed $count files"
    [IO.File]::WriteAllText((Join-Path $modDir "mod.cpp"), "name = ""Mining Ores Mod"";`r`n", $Utf8)

    # The private key stays outside the repo: anyone who has it can sign mods as you
    if (-not $KeyDir) { $KeyDir = Join-Path $env:LOCALAPPDATA "MiningOresMod-keys" }
    New-Item -ItemType Directory -Force -Path $KeyDir | Out-Null
    $private = Join-Path $KeyDir "$KeyName.biprivatekey"
    $public = Join-Path $KeyDir "$KeyName.bikey"
    $ds = Join-Path $ToolsDir "Bin/DsUtils"
    if (-not ((Test-Path -LiteralPath $private) -and (Test-Path -LiteralPath $public))) {
        Push-Location -LiteralPath $KeyDir
        try { & (Join-Path $ds "DSCreateKey.exe") $KeyName | Out-Null } finally { Pop-Location }
        if (-not (Test-Path -LiteralPath $private)) { throw "DSCreateKey did not create a key in $KeyDir" }
        Ok "Created signing key in $KeyDir"
    }
    & (Join-Path $ds "DSSignFile.exe") $private $pbo | Out-Null
    if (-not (Get-ChildItem -LiteralPath $addons -Filter "*.bisign")) { throw "DSSignFile did not create a signature" }
    $serverKeys = Join-Path $ServerDir "keys"
    New-Item -ItemType Directory -Force -Path $serverKeys | Out-Null
    Copy-Item -LiteralPath $public -Destination $modKeys -Force
    Copy-Item -LiteralPath $public -Destination $serverKeys -Force
    Ok "Signed, public key installed"

    Step "Setting up the server"
    $custom = Join-Path $mission "custom"
    New-Item -ItemType Directory -Force -Path $custom | Out-Null
    Copy-Item -LiteralPath (Join-Path $Repo "mpmissions/dayzOffline.chernarusplus/custom/types_miningoresmod.xml") -Destination $custom -Force
    $entry = '<file name="types_miningoresmod.xml" type="types" />'
    $active = [regex]::Replace($eco, '(?s)<!--.*?-->', '')
    if ($active -match 'types_miningoresmod\.xml') {
        Ok "Item list already enabled"
    } else {
        $commented = '<!--\s*<file name="types_miningoresmod\.xml" type="types"\s*/>\s*-->'
        if ($eco -match $commented) { $eco = [regex]::Replace($eco, $commented, $entry) }
        else { $eco = [regex]::Replace($eco, '(<ce\s+folder="custom"\s*>)', "`$1`r`n`t`t$entry") }
        [xml]$eco | Out-Null
        [IO.File]::WriteAllText($ecoPath, $eco, $Utf8)
        Ok "Item list enabled in cfgeconomycore.xml"
    }

    if (Test-Path -LiteralPath $zenPath) {
        $zen = [IO.File]::ReadAllText($zenPath)
        $zenNew = [regex]::Replace($zen, '("PercentOfExpLostOnDeath"\s*:\s*)[0-9.eE+-]+', '${1}0.0')
        if ($zenNew -ne $zen) { [IO.File]::WriteAllText($zenPath, $zenNew, $Utf8) }
        Ok "Zen XP loss on death set to 0"
    } else {
        Warn "No ZenSkillsConfig.json yet. Run this again after the server has started once."
    }

    if ($modList -notmatch "@$ModName(;|$)") { $lines.Insert($modLine + 1, "set MODS=%MODS%;@$ModName") }
    [IO.File]::WriteAllText((Join-Path $ServerDir "start_mining_test.bat"), (($lines -join "`r`n") + "`r`n"), $Utf8)
    Ok "Created start_mining_test.bat (your start.bat is unchanged)"
    [IO.File]::WriteAllText((Join-Path $PSScriptRoot "server-path.local.cfg"), $ServerDir, $Utf8)

    Write-Host ""
    Write-Host "READY. Next:" -ForegroundColor Green
    Write-Host "  1. Double-click start_mining_test.bat in $ServerDir"
    Write-Host "  2. In the DayZ Launcher, add this local mod and join: $modDir"
    Write-Host "  3. If anything goes wrong, double-click 2-COLLECT-LOGS.bat"
    exit 0
} catch {
    Write-Host ""
    Write-Host "STOPPED: $($_.Exception.Message)" -ForegroundColor Red
    exit 1
}
