# Headless dump of one BAG1 flat image (disposable project under C:\workspace\bag1_floor_ghidra\proj, deleted after).
#   powershell -File run_dump.ps1 IMAGE OUTFILE ITEM...
param([string]$Image, [string]$Out, [Parameter(ValueFromRemainingArguments = $true)][string[]]$Items)
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$proj = 'C:\workspace\bag1_floor_ghidra\proj'
New-Item -ItemType Directory -Force $proj | Out-Null
$name = 'p' + [IO.Path]::GetFileNameWithoutExtension($Image) + (Get-Random)
& 'C:\Bust a Groove 2 CE\ghidra_12.1.4_PUBLIC\support\analyzeHeadless.bat' $proj $name `
    -import $Image -loader BinaryLoader -loader-baseAddr 0x80010000 -processor 'MIPS:LE:32:default' `
    -noanalysis -scriptPath $here -postScript BAG1FloorDump.java $Out @Items -deleteProject 2>&1 |
    Select-String -Pattern 'ERROR|Exception|SCRIPT' | Select-Object -First 20
