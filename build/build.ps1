param(
    [ValidateSet('all', 'zh', 'en')]
    [string]$Lang = 'all'
)

$ErrorActionPreference = 'Stop'

$project = Split-Path -Parent $PSScriptRoot
$src     = Join-Path $project 'src'
$dist    = Join-Path $project 'dist'
$obj     = Join-Path $PSScriptRoot 'obj'

New-Item -ItemType Directory -Force $obj, $dist | Out-Null

$gxx = (Get-Command g++ -ErrorAction Stop).Source
$windres = Join-Path (Split-Path $gxx) 'windres.exe'
if (-not (Test-Path $windres)) { throw "windres.exe not found next to g++" }

$flags = @(
    '-std=c++17',
    '-DUNICODE', '-D_UNICODE',
    '-finput-charset=UTF-8', '-fexec-charset=UTF-8',
    '-O2', '-Wall', '-Wextra',
    '-static', '-static-libgcc', '-static-libstdc++'
)
$libs = @('-lole32', '-lshell32', '-lshlwapi', '-lgdiplus', '-lcomctl32', '-lbcrypt', '-luuid')

$targets = @()
if ($Lang -eq 'all' -or $Lang -eq 'zh') {
    $targets += [pscustomobject]@{ Name = 'FairStrikeWidePatch.exe'; Source = 'main.cpp'; Rc = 'app.rc'; Res = 'app_res.o' }
}
if ($Lang -eq 'all' -or $Lang -eq 'en') {
    $targets += [pscustomobject]@{ Name = 'FairStrikeWidePatch_EN.exe'; Source = 'main_en.cpp'; Rc = 'app_en.rc'; Res = 'app_en_res.o' }
}

foreach ($t in $targets) {
    Push-Location $src
    try {
        & $windres --codepage=65001 $t.Rc -O coff -o (Join-Path $obj $t.Res)
        if ($LASTEXITCODE -ne 0) { throw "windres failed: $($t.Rc)" }
    } finally {
        Pop-Location
    }

    Write-Host "Building $($t.Name)..."
    & $gxx @flags -municode -mwindows -s `
        -o (Join-Path $dist $t.Name) `
        (Join-Path $src $t.Source) (Join-Path $obj $t.Res) @libs
    if ($LASTEXITCODE -ne 0) { throw "build failed: $($t.Name)" }

    $exe = Join-Path $dist $t.Name
    $hash = (Get-FileHash $exe -Algorithm SHA256).Hash
    Write-Host ("OK  {0}  ({1:N0} bytes)  SHA256={2}" -f $exe, (Get-Item $exe).Length, $hash)
}
