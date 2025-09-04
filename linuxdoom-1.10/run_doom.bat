@echo off
echo Setting up environment...
set HOME=%USERPROFILE%

REM Check if any WAD files exist
if exist doom1.wad goto :run_doom
if exist doom.wad goto :run_doom
if exist doom2.wad goto :run_doom
if exist doomu.wad goto :run_doom
if exist plutonia.wad goto :run_doom
if exist tnt.wad goto :run_doom

echo.
echo *** NO WAD FILES FOUND ***
echo.
echo DOOM needs game data files to run.
echo Please read README_WAD.txt for instructions.
echo.
type README_WAD.txt
echo.
pause
goto :end

:run_doom
echo Starting DOOM...
.\linux\doom.exe
echo DOOM exited with code %ERRORLEVEL%
pause

:end