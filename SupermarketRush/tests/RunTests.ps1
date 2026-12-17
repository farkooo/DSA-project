# Run from a Visual Studio Developer PowerShell: .\tests\RunTests.ps1
$ErrorActionPreference = 'Stop'
if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue)) {
    throw 'Run this script from a Visual Studio Developer PowerShell.'
}

$projectPath = Split-Path -Parent $PSScriptRoot
Push-Location -LiteralPath $projectPath
try {
    New-Item -ItemType Directory -Path 'bin/loader-tests' -Force | Out-Null
    # Build a standalone test executable with embedded compiler symbols.
        & cl.exe /nologo /std:c++20 /EHsc /W3 /WX /Z7 /I 'SupermarketRush' `
        'tests/InputLoaderTests.cpp' 'SupermarketRush/InputLoader.cpp' `
        'SupermarketRush/Product.cpp' 'SupermarketRush/ProductCatalogue.cpp' `
        'SupermarketRush/Customer.cpp' 'SupermarketRush/Transaction.cpp' `
        /Fo'bin/loader-tests/' /Fe'bin/loader-tests/InputLoaderTests.exe' `
        /link /DEBUG:NONE /INCREMENTAL:NO
    if ($LASTEXITCODE -ne 0) { throw 'Test build failed.' }

    & './bin/loader-tests/InputLoaderTests.exe' './tests/data'
    if ($LASTEXITCODE -ne 0) { throw 'Tests failed.' }
}
finally {
    Pop-Location
}
