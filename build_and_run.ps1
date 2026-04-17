# Build and Run script for metal-metrics
$ErrorActionPreference = "Stop"

# Create build directory
if (-Not (Test-Path "build")) {
    New-Item -ItemType Directory -Path "build" | Out-Null
}

Set-Location build

Write-Host "Configuring CMake..." -ForegroundColor Cyan
cmake .. -DCMAKE_BUILD_TYPE=Release

Write-Host "`nBuilding the project..." -ForegroundColor Cyan
cmake --build . --config Release

Write-Host "`nRunning benchmarks..." -ForegroundColor Green
.\Release\metal_metrics.exe

Set-Location ..
Write-Host "`nDone!" -ForegroundColor Green
