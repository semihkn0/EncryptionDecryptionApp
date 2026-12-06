# Qt kurulu olmayan bir Windows bilgisayarda çalışan, tek klasörlük paket hazırlar.
# Kullanım (repo kökünde):  powershell -ExecutionPolicy Bypass -File .\deploy.ps1
# Çıktı: dist\EncryptionApp\appEncryptionApp.exe  (klasörü olduğu gibi kopyalamak yeterli)
#
# Not: MSYS2 UCRT64 + Qt 6 ile derlenir. windeployqt Qt DLL'lerini ve QML modüllerini kopyalar;
# GCC çalışma zamanı, ICU, zlib gibi Qt dışı DLL'leri kopyalamaz. Onları aşağıda objdump ile
# bağımlılıkları tarayarak MSYS2'nin bin klasöründen ekliyoruz.

param(
    [string]$Msys = "C:\msys64\ucrt64"
)
$ErrorActionPreference = "Stop"

$root   = $PSScriptRoot
$src    = Join-Path $root "EncryptionApp"
$build  = Join-Path $root "build-release"
$dist   = Join-Path $root "dist\EncryptionApp"
$bin    = Join-Path $Msys "bin"
# windeployqt, qmlimportscanner PATH'te arar; MSYS2'de o share\qt6\bin altında durur
$env:PATH = "$bin;" + (Join-Path $Msys "share\qt6\bin") + ";$env:PATH"

Write-Host "1/4 Derleniyor (Release)..."
& cmake -S $src -B $build -G Ninja -DCMAKE_BUILD_TYPE=Release
if ($LASTEXITCODE -ne 0) { throw "cmake configure başarısız" }
& cmake --build $build
if ($LASTEXITCODE -ne 0) { throw "derleme başarısız" }

Write-Host "2/4 dist klasörü hazırlanıyor..."
if (Test-Path $dist) { Remove-Item -Recurse -Force $dist }
New-Item -ItemType Directory -Force $dist | Out-Null
Copy-Item (Join-Path $build "appEncryptionApp.exe") $dist

Write-Host "3/4 windeployqt (Qt DLL'leri, eklentiler, QML modülleri)..."
& (Join-Path $bin "windeployqt6.exe") --release --qmldir $src --no-translations (Join-Path $dist "appEncryptionApp.exe")
if ($LASTEXITCODE -ne 0) { throw "windeployqt başarısız" }

# MSYS2'nin Qt'si eklentileri ve QML modüllerini <önek>\share\qt6\... altında arar.
# windeployqt ise onları exe'nin yanına (platforms\, qml\ ...) koyar. qt.conf Qt'ye bu düzeni söyler.
Set-Content -Path (Join-Path $dist "qt.conf") -Encoding Ascii -Value @"
[Paths]
Prefix = .
Plugins = .
QmlImports = qml
"@

Write-Host "4/4 Qt dışı DLL'ler ekleniyor..."
# Paketteki her exe/dll'in içe aktardığı DLL'leri oku; MSYS2'de olup pakette olmayanları kopyala.
# Yeni kopyalanan DLL'lerin de bağımlılıkları olabilir: değişiklik kalmayana kadar tekrarla.
$objdump = Join-Path $bin "objdump.exe"
do {
    $added = 0
    $present = @{}
    Get-ChildItem $dist -Recurse -Include *.dll, *.exe | ForEach-Object { $present[$_.Name.ToLower()] = $true }
    foreach ($file in Get-ChildItem $dist -Recurse -Include *.dll, *.exe) {
        $imports = & $objdump -p $file.FullName | Select-String "DLL Name: (.+)$" | ForEach-Object { $_.Matches[0].Groups[1].Value.Trim() }
        foreach ($dll in $imports) {
            $candidate = Join-Path $bin $dll
            if (-not $present.ContainsKey($dll.ToLower()) -and (Test-Path $candidate)) {
                Copy-Item $candidate $dist
                $present[$dll.ToLower()] = $true
                $added++
                Write-Host "   + $dll"
            }
        }
    }
} while ($added -gt 0)

$size = (Get-ChildItem $dist -Recurse | Measure-Object -Property Length -Sum).Sum / 1MB
Write-Host ("Hazır: {0}  ({1:N0} MB)" -f $dist, $size)
