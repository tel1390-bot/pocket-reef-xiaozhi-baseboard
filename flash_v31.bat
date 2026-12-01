@echo off
setlocal
set ESPTOOL=C:\Users\lbxsn\AppData\Local\Arduino15\packages\esp32\tools\esptool_py\5.3.1\esptool.exe
set APP=C:\Users\lbxsn\WorkBuddy\2026-12-01-21-53-07\pocket-reef\firmware\pocket-reef-v30-xiaozhi-baseboard-app.bin

echo Pocket Reef V31 flasher
echo.
if not exist "%ESPTOOL%" (
  echo ERROR: esptool not found at %ESPTOOL%
  pause
  exit /b 1
)
if not exist "%APP%" (
  echo ERROR: firmware not found at %APP%
  pause
  exit /b 1
)

echo Detected COM ports:
mode | findstr "COM"
echo.
set /p PORT=Enter COM port (for example COM3):
echo.
"%ESPTOOL%" --chip esp32s3 --port %PORT% -b 460800 --before default_reset --after hard_reset write_flash --flash_mode dio --flash_freq 80m --flash_size 16MB 0x10000 "%APP%"
echo.
echo If flashing succeeded, the board reboots into V31.
echo Verify at http://192.168.4.1/health
echo.
pause
