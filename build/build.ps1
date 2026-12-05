$ErrorActionPreference = 'Stop'

$project = Split-Path -Parent $PSScriptRoot
$src     = Join-Path $project 'src'
$dist    = Join-Path $project 'dist'
$obj     = Join-Path $PSScriptRoot 'obj'

New-Item -ItemType Directory -Force $obj, $dist | Out-Null

$gxx = (Get-Command g++ -ErrorAction Stop).Source
$windres = Join-Path (Split-Path $gxx) 'windres.exe'
if (-not (Test-Path $windres)) { throw "windres.exe not found next to g++" }

Push-Location $src
try {
    & $windres --codepage=65001 app.rc -O coff -o (Join-Path $obj 'app_res.o')
    if ($LASTEXITCODE -ne 0) { throw "windres failed" }
} finally {
    Pop-Location
}

$flags = @(
    '-std=c++17',
    '-DUNICODE', '-D_UNICODE',
    '-finput-charset=UTF-8', '-fexec-charset=UTF-8',
    '-O2', '-Wall', '-Wextra',
    '-static', '-static-libgcc', '-static-libstdc++'
)
$libs = @('-lole32', '-lshell32', '-lshlwapi', '-lgdiplus', '-lcomctl32', '-lbcrypt', '-luuid')

Write-Host 'Building FairStrikeWidePatch.exe...'
& $gxx @flags -municode -mwindows -s `
    -o (Join-Path $dist 'FairStrikeWidePatch.exe') `
    (Join-Path $src 'main.cpp') (Join-Path $obj 'app_res.o') @libs
if ($LASTEXITCODE -ne 0) { throw "build failed" }

$exe = Join-Path $dist 'FairStrikeWidePatch.exe'
$hash = (Get-FileHash $exe -Algorithm SHA256).Hash
Write-Host ("OK  {0}  ({1:N0} bytes)  SHA256={2}" -f $exe, (Get-Item $exe).Length, $hash)
