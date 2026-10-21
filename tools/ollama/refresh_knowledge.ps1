# Recopies the .md/.txt files from docs\ and notes\ into knowledge\BAG2 CE notes,
# the folder uploaded or synced into the Open WebUI "BAG2 CE Notes" knowledge base.
# Subfolder paths are flattened into the file name (notes\a\b.md -> notes__a__b.md).
# Run: powershell -ExecutionPolicy Bypass -File tools\ollama\refresh_knowledge.ps1
$root = Resolve-Path (Join-Path $PSScriptRoot "..\..")
$out = Join-Path $root "knowledge\BAG2 CE notes"
if (Test-Path $out) { Remove-Item (Join-Path $out "*") -Force }
New-Item -ItemType Directory -Force $out | Out-Null
foreach ($dir in "docs", "notes") {
    Get-ChildItem (Join-Path $root $dir) -Recurse -File -Include *.md, *.txt | ForEach-Object {
        $rel = $_.FullName.Substring($root.Path.Length + 1) -replace '[\\/]', '__'
        Copy-Item $_.FullName (Join-Path $out $rel)
    }
}
"Copied $((Get-ChildItem $out).Count) files to $out"
