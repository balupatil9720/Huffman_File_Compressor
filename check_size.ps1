# File names
$original = "uploads\bal.txt"
$compressed = "uploads\bal.txt-compressed.bin"
$decompressed = "uploads\bal.txt-decompressed.txt"

# Get sizes
$origSize = (Get-Item $original).Length
$compSize = (Get-Item $compressed).Length
$decompSize = (Get-Item $decompressed).Length

# Display sizes
Write-Host "Original file size: $origSize bytes"
Write-Host "Compressed file size: $compSize bytes"
Write-Host "Decompressed file size: $decompSize bytes"

# Compression ratio
$ratio = [math]::Round(($compSize / $origSize) * 100, 2)
Write-Host "Compression ratio: $ratio %"
