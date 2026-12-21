@echo off
:: Elevate working directory to the project root
cd %~dp0\..\..

set TB_FILE=hls/tb/tb_resize.cpp

echo =========================================
echo 1. Configuring Testbench: %TB_FILE%
echo =========================================
:: Wipe previous csim build so main() symbols from other TBs don't collide
if exist csim_output rmdir /s /q csim_output

:: Match any existing tb.file=... line and swap in the target testbench
powershell -Command "(Get-Content hls/hls_config.cfg) -replace '^tb\.file=.*', 'tb.file=%TB_FILE%' | Set-Content hls/hls_config.cfg"

echo =========================================
echo 2. Building C-Simulation via Vitis HLS...
echo =========================================
call vitis-run --mode hls --csim --config hls/hls_config.cfg --work_dir ./csim_output

echo.
echo =========================================
echo 3. Setting up Runtime Environment...
echo =========================================
set PATH=C:\opencv\build\x64\gcc\install\x64\mingw\bin;%PATH%

echo.
echo =========================================
echo 4. Running C-Simulation...
echo =========================================
.\csim_output\hls\csim\build\csim.exe

echo.
pause