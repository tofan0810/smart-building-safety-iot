# ==============================================================================
# Script khoi dong Node-RED kem nap bien moi truong tu file .env o thu muc goc
# Cach dung: Mo PowerShell tai thu muc do an va chay:  .\node-red\start.ps1
# ==============================================================================

$RootDir = Split-Path -Parent $PSScriptRoot     # Dòng 6: Lùi ra 1 cấp thư mục gốc
$EnvFile = Join-Path $RootDir ".env"            # Dòng 7: Ghép đường dẫn tới file ".env"

if (Test-Path $EnvFile) {                       # Dòng 9: Kiểm tra file .env có tồn tại không
    Get-Content $EnvFile | ForEach-Object {     # Dòng 11: <-- CHỮ NÀY ĐỌC TỪNG DÒNG FILE .env
        $line = $_.Trim()                       # Dòng 12: Xóa khoảng trắng thừa 2 đầu dòng
        if ($line -and -not $line.StartsWith("#") -and $line -match '^([^=]+)=(.*)$') { # Dòng 13: Bỏ dòng trống & #; tách 2 vế quanh dấu "="
            $name = $matches[1].Trim()          # Dòng 14: Lấy vế trái (tên biến, vd: TELEGRAM_BOT_TOKEN)
            $value = $matches[2].Trim().Trim('"').Trim("'") # Dòng 15: Lấy vế phải (giá trị thật, bỏ dấu nháy nếu có)
            [Environment]::SetEnvironmentVariable($name, $value, "Process") # Dòng 16: <-- NẠP VÀO BIẾN MÔI TRƯỜNG
        }
    }
}
node-red                                        # Dòng 26: Chạy Node-RED (kế thừa toàn bộ biến vừa nạp)