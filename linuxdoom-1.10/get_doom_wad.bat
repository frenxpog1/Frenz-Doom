@echo off
echo Downloading DOOM shareware WAD file...
echo This may take a moment...

REM Try to download the shareware DOOM WAD using PowerShell
powershell -Command "& {Invoke-WebRequest -Uri 'https://distro.ibiblio.org/slitaz/sources/packages/d/doom1.wad' -OutFile 'doom1.wad' -ErrorAction SilentlyContinue}"

if exist doom1.wad (
    echo Successfully downloaded doom1.wad!
    echo You can now run DOOM with: run_doom.bat
) else (
    echo Download failed. You can manually download doom1.wad from:
    echo https://archive.org/details/DoomsharewareEpisode
    echo Or search for "doom shareware wad" online
    echo Place the doom1.wad file in this directory.
)

pause