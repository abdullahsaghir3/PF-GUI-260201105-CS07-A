# Pixel Art Gallery Card - Computer Monitor

**Library:** Raylib  
**Artwork:** Retro computer monitor with a digital landscape  
**Grid:** 24 x 24  
**Palette:** 9 colour codes (0 to 8), including background code 0

## Student details
- Name: Abdullah Saghir
- Registration: 260201105
- Section: CS07(A)

## Requirements covered
- Five bordered card regions: outer frame, header, canvas, legend/statistics, footer.
- Artwork stored in a 2D integer array (`int art[ROWS][COLS] = {};`).
- Colour names stored in a 1D string array.
- Nested loops draw each cell.
- Switch statement maps colour codes to Raylib colours.
- Pixel totals are calculated dynamically by scanning the 2D array with bounds checking; counts are not hardcoded.
- 24x24 grid and 9 distinct colours meet the advanced scale/palette requirement.

## Build & Run (MSYS2 UCRT64 on Windows)

### Option 1: Using `build.bat`
Double-click `build.bat` or run in PowerShell / Command Prompt:

```cmd
.\build.bat
```

### Option 2: Manual command (MSYS2 UCRT64 terminal)
```bash
g++ main.cpp -o main.exe -std=c++17 -lraylib -lopengl32 -lgdi32 -lwinmm
./main.exe
```

If your Raylib installation uses a different compiler or library path, adjust the `-I` and `-L` paths in `build.bat`.

## Submission files
- `main.cpp` - fixed source code
- `build.bat` - build & run script
- `main.exe` - compiled executable (rebuild using `build.bat` after extracting)
- `output.png` - screenshot of the running program
- `README.md` - this file
