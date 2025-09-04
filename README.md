# DOOM Collection & C Game Development

This repository contains multiple DOOM ports and a simple C game project.

## DOOM Ports Included

### 1. Chocolate DOOM (Working ✅)
- Location: `chocolate-doom-win32/`
- A faithful recreation of the original DOOM
- Run with: `./chocolate-doom.exe`

### 2. DOOM Generic
- Location: `doomgeneric/`
- Cross-platform DOOM port
- Build with: `mingw32-make -f Makefile.win`

### 3. Linux DOOM 1.10
- Location: `DOOM/DOOM/linuxdoom-1.10/`
- Original Linux port source code

### 4. Web DOOM
- File: `doom_web.html`
- Play DOOM directly in your browser
- No installation required!

## C Game Project

Simple C game with SDL2:
- Source: `src/`
- Headers: `include/`
- Build: `make`

## Getting Started

### Play DOOM Immediately
1. Open `doom_web.html` in your browser, OR
2. Run `chocolate-doom-win32/chocolate-doom.exe`

### Build from Source
```bash
# For the C game
make

# For DOOM Generic
cd doomgeneric/doomgeneric
mingw32-make -f Makefile.win
```

## WAD Files
WAD files are game data files needed to run DOOM. This repo uses Freedoom (free alternative).

## Controls
- Arrow keys: Move
- Ctrl: Shoot  
- Space: Open doors/activate
- Tab: Show map

## License
Various licenses apply to different components. See individual directories for details.

---
*"Rip and tear, until it is done!"* 🔥