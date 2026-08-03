[CmdletBinding()]
param(
  [Parameter(Mandatory = $true, Position = 0)]
  [string]$Apk,

  [Parameter(Position = 1)]
  [string]$Output = (Join-Path $PSScriptRoot '..\sd_card\hmd_nx')
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

Add-Type -AssemblyName System.IO.Compression.FileSystem

$apkPath = (Resolve-Path -LiteralPath $Apk).Path
$outputPath = [IO.Path]::GetFullPath($Output)
$assetsPath = Join-Path $outputPath 'assets'
$projectPath = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$nroPath = Join-Path $projectPath 'hmd_nx.nro'

New-Item -ItemType Directory -Force -Path $assetsPath | Out-Null

$archive = [IO.Compression.ZipFile]::OpenRead($apkPath)
try {
  $runner = $archive.GetEntry('lib/arm64-v8a/libyoyo.so')
  $gameData = $archive.GetEntry('assets/game.droid')
  if ($null -eq $runner) {
    throw 'APK does not contain lib/arm64-v8a/libyoyo.so (ARM64 GameMaker build required).'
  }
  if ($null -eq $gameData) {
    throw 'APK does not contain assets/game.droid.'
  }

  [IO.Compression.ZipFileExtensions]::ExtractToFile(
    $runner, (Join-Path $outputPath 'libyoyo.so'), $true)

  foreach ($entry in $archive.Entries) {
    if (!$entry.FullName.StartsWith('assets/', [StringComparison]::Ordinal)) { continue }
    if ($entry.FullName.EndsWith('/')) { continue }

    $relative = $entry.FullName.Substring('assets/'.Length).Replace('/', [IO.Path]::DirectorySeparatorChar)
    $target = [IO.Path]::GetFullPath((Join-Path $assetsPath $relative))
    if (!$target.StartsWith($assetsPath + [IO.Path]::DirectorySeparatorChar,
                            [StringComparison]::OrdinalIgnoreCase)) {
      throw "Unsafe APK entry path: $($entry.FullName)"
    }
    New-Item -ItemType Directory -Force -Path ([IO.Path]::GetDirectoryName($target)) | Out-Null
    [IO.Compression.ZipFileExtensions]::ExtractToFile($entry, $target, $true)
  }
}
finally {
  $archive.Dispose()
}

Copy-Item -LiteralPath $apkPath -Destination (Join-Path $outputPath 'game.apk') -Force
if (Test-Path -LiteralPath $nroPath) {
  Copy-Item -LiteralPath $nroPath -Destination (Join-Path $outputPath 'hmd_nx.nro') -Force
}
else {
  Write-Warning 'hmd_nx.nro has not been built yet; run make and rerun this script.'
}

$hash = (Get-FileHash -LiteralPath $apkPath -Algorithm SHA256).Hash
Write-Host "Prepared: $outputPath"
Write-Host "APK SHA-256: $hash"
