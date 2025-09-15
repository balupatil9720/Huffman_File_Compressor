# Path for the file
$filepath = ".\uploads\large_sample.txt"

# Target size in MB
$sizeMB = 4

# Characters to use
$chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 .,!?`~"

# Random generator
$rand = New-Object System.Random

# Create uploads folder if it doesn't exist
if (-not (Test-Path ".\uploads")) { New-Item -ItemType Directory -Path ".\uploads" }

# Open file for writing
$out = New-Object System.IO.StreamWriter($filepath, $false)

# Write random lines until the file reaches ~4 MB
while ((Get-Item $filepath).Length -lt ($sizeMB * 1MB)) {
    $line = -join ((1..100) | ForEach-Object { $chars[$rand.Next(0, $chars.Length)] })
    $out.WriteLine($line)
}

$out.Close()
Write-Host "File generated at $filepath (~$sizeMB MB)"
