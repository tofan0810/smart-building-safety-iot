# ==============================================================================
# Script khoi dong Node-RED kem nap bien moi truong tu file .env o thu muc goc
# Cach dung: Mo PowerShell tai thu muc do an va chay:  .\node-red\start.ps1
# ==============================================================================

$RootDir = Split-Path -Parent $PSScriptRoot
$EnvFile = Join-Path $RootDir ".env"

if (Test-Path $EnvFile) {
    Write-Host "[OK] Dang nap bien moi truong tu: $EnvFile" -ForegroundColor Green
    Get-Content $EnvFile | ForEach-Object {
        $line = $_.Trim()
        if ($line -and -not $line.StartsWith("#") -and $line -match '^([^=]+)=(.*)$') {
            $name = $matches[1].Trim()
            $value = $matches[2].Trim().Trim('"').Trim("'")
            [Environment]::SetEnvironmentVariable($name, $value, "Process")
            Write-Host "  + Loaded: $name" -ForegroundColor DarkCyan
        }
    }
} else {
    Write-Host "[CANH BAO] Khong tim thay file .env tai $EnvFile" -ForegroundColor Yellow
    Write-Host "           Hay copy .env.example thanh .env va dien Token/Key vao nhe!" -ForegroundColor Yellow
}

Write-Host "`n[INFO] Dang khoi chay Node-RED..." -ForegroundColor Cyan
node-red
