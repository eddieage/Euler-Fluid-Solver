# Euler-Fluid-Solver
C++ Euler equation solver for 2D wing profiles.

## Build

Needs Visual Studio with "Desktop development with C++" (it includes CMake and Ninja). In PowerShell:

```powershell
.\build.ps1 -Test
.\build\release\euler.exe --mach 0.8 --alpha 1.25
```

## Layout

| Folder | Content |
|---|---|
| `src/` | The solver library `euler_core`: all the real code |
| `app/` | The command-line program, which only calls the library |
| `tests/` | One small test program per file |
| `profiles/` | Input profiles |
| `build/` | Generated, never edited, not in git |
