@echo off
echo Cleaning test/data/out/ directory...

:: %~dp0 resolves to the folder where the script lives (test/scripts/)
del /Q /S "%~dp0..\data\out\*.*"

echo Done.
pause