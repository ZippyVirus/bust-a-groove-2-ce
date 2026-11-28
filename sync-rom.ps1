# Copies only the latest successfully built ROM pair, never the candidate tree.
[CmdletBinding(SupportsShouldProcess = $true)]
param(
    [string]$Destination
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

function Get-RomHash([string]$Path) {
    $stream = [IO.File]::OpenRead($Path)
    $sha = [Security.Cryptography.SHA256]::Create()
    try {
        return [BitConverter]::ToString($sha.ComputeHash($stream)).Replace('-', '')
    } finally {
        $sha.Dispose()
        $stream.Dispose()
    }
}

try {
    if ([string]::IsNullOrWhiteSpace($Destination)) {
        $oneDriveRoot = $env:OneDriveConsumer
        if ([string]::IsNullOrWhiteSpace($oneDriveRoot)) { $oneDriveRoot = $env:OneDrive }
        if ([string]::IsNullOrWhiteSpace($oneDriveRoot) -or
            -not (Test-Path -LiteralPath $oneDriveRoot -PathType Container)) {
            throw 'OneDrive folder not found. Sign in to OneDrive or pass -Destination.'
        }
        $Destination = Join-Path $oneDriveRoot 'ROMs\Bust a Groove 2 CE'
    }
    $Destination = [IO.Path]::GetFullPath($Destination)
    $candidate = Join-Path $PSScriptRoot 'BAG2_build\candidate'
    if ($Destination.TrimEnd('\') -ieq $candidate.TrimEnd('\')) {
        throw 'Destination must differ from the candidate folder.'
    }
    $names = @('BAG2CE_USA.bin', 'BAG2CE_USA.cue')
    $receipt = Get-Content -LiteralPath (Join-Path $candidate 'BUILD.json') -Raw | ConvertFrom-Json
    # The 80-minute CD-R image (tools/disc_layout.py) is copied too when the build made one.
    if ($null -ne $receipt.PSObject.Properties['BAG2CE_USA_80MIN.bin']) {
        $names += @('BAG2CE_USA_80MIN.bin', 'BAG2CE_USA_80MIN.cue')
    }
    $hashes = @{}
    # Validate both files before creating the destination or replacing anything.
    foreach ($name in $names) {
        $source = Join-Path $candidate $name
        $expected = $receipt.PSObject.Properties[$name]
        if ($null -eq $expected -or $expected.Value -notmatch '^[a-fA-F0-9]{64}$') {
            throw "Missing or invalid build digest for $name. Rebuild the candidate."
        }
        $hashes[$name] = Get-RomHash $source
        if ($hashes[$name] -ine $expected.Value) {
            throw "Candidate changed since its successful build: $name. Rebuild before copying."
        }
    }
    foreach ($name in $names) {
        $target = Join-Path $Destination $name
        if ((Test-Path -LiteralPath $target -PathType Leaf) -and
            (Get-RomHash $target) -ieq $hashes[$name]) {
            Write-Output "Already current: $target"
            continue
        }
        if ($PSCmdlet.ShouldProcess($target, 'Copy verified candidate ROM file')) {
            if (-not (Test-Path -LiteralPath $Destination -PathType Container)) {
                $null = New-Item -ItemType Directory -Path $Destination -Force
            }
            Copy-Item -LiteralPath (Join-Path $candidate $name) -Destination $target -Force
            if ((Get-RomHash $target) -ine $hashes[$name]) {
                throw "Copy verification failed: $target"
            }
            Write-Output "Copied and SHA256 verified: $target"
        }
    }
    Write-Output 'Local ROM copy checked. OneDrive handles cloud upload separately.'
} catch {
    Write-Error -Message $_ -ErrorAction Continue
    exit 1
}
