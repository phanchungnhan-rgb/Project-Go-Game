$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$repoRoot  = Resolve-Path (Join-Path $scriptDir "..")
$outExe    = Join-Path $scriptDir "go_test_suite.exe"

Write-Host "Building tests/go_test_suite.cpp against actual Engine + DebugUtil sources..."
& g++ -std=c++17 -O2 -Wno-write-strings `
    -I"$repoRoot" `
    "$scriptDir\go_test_suite.cpp" `
    "$repoRoot\engine\engine.cpp" `
    "$repoRoot\engine\handler.cpp" `
    "$repoRoot\engine\MCTSRandomAI.cpp" `
    "$repoRoot\engine\MinimaxAI.cpp" `
    "$repoRoot\debug\log.cpp" `
    -o "$outExe"

if ($LASTEXITCODE -ne 0) {
    throw "Compilation failed with exit code $LASTEXITCODE"
}

Write-Host "Running go_test_suite.exe from tests/..."
Push-Location $scriptDir
try {
    & $outExe "$repoRoot\docs\test_data"
    if ($LASTEXITCODE -ne 0) {
        throw "Test suite execution failed with exit code $LASTEXITCODE"
    }
} finally {
    Pop-Location
}
