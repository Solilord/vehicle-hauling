#requires -Version 7.2
# Downloads the compiler and VISE SDK once, then builds and tests. Installs nothing.
[CmdletBinding()]
param([string]$Zig, [string]$Sdk)
$ErrorActionPreference = 'Stop'
$compiler = & "$PSScriptRoot/tools/Zig.ps1" -Zig $Zig
$include = & "$PSScriptRoot/tools/Sdk.ps1" -Sdk $Sdk
& "$PSScriptRoot/build.ps1" -Zig $compiler -Sdk $include
