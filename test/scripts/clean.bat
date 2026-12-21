@echo off
:: Elevate working directory to the project root
cd %~dp0\..\..

echo =========================================
echo Cleaning Vitis HLS Workspace...
echo =========================================

:: Remove synthesis and simulation outputs
if exist synth_output rmdir /s /q synth_output
if exist csim_output rmdir /s /q csim_output

:: Remove hidden Vitis/Vivado cache folders
if exist .vitis rmdir /s /q .vitis
if exist .Xil rmdir /s /q .Xil

:: Remove testbench output images
if exist test\data\out\*.jpg del /q test\data\out\*.jpg

echo Workspace cleaned.
echo.
pause