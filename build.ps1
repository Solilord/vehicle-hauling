param(
    [string]$Sdk = "$PSScriptRoot\build\deps\VISE-0.8.0\sdk",
    [string]$Zig = 'zig'
)
$ErrorActionPreference = 'Stop'
$Sdk = (Resolve-Path -LiteralPath $Sdk).Path
$include = Join-Path $Sdk 'include'
foreach ($header in 'vise.h','vise_natives.hpp') {
    if (!(Test-Path -LiteralPath "$include\$header")) { throw "Missing VISE SDK header $include\$header" }
}
Push-Location $PSScriptRoot
try {
    $flags = @('c++','-std=c++17','-fno-rtti','-fno-exceptions','-Wall','-Wextra','-I',$include)
    New-Item -ItemType Directory -Force -Path build | Out-Null
    & $Zig @flags -O1 tests\vise.cpp -o build\vise-test.exe
    if ($LASTEXITCODE) { throw 'VISE test compilation failed' }
    & .\build\vise-test.exe
    if ($LASTEXITCODE) { throw 'VISE tests failed' }
    & $Zig @flags -O1 tests\offline.cpp -o build\offline.exe
    if ($LASTEXITCODE) { throw 'Vehicle Hauling test compilation failed' }
    & .\build\offline.exe
    if ($LASTEXITCODE) { throw 'Vehicle Hauling tests failed' }

    & $Zig @flags -O2 -shared src\VehicleHauling.cpp -luser32 -lxinput1_4 -s -o build\VehicleHauling.dll
    if ($LASTEXITCODE) { throw 'Vehicle Hauling plugin compilation failed' }
    Copy-Item -LiteralPath build\VehicleHauling.dll -Destination build\VehicleHauling.asi -Force
    Get-FileHash -LiteralPath build\VehicleHauling.asi
} finally {
    Pop-Location
}
