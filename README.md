# CodeL

A modern lightweight code editor for local files.

CodeL is a fast desktop editor written in C++ with Qt 6. It focuses on a clean editing experience: a file explorer, tabs, syntax highlighting, search, and a dark interface designed for long sessions.

**Created by Lynx.**

## Features

- Dark theme by default, with a theme architecture ready for Light and future palettes
- File explorer: open a folder, create, rename, delete, and refresh
- Tabbed editing with unsaved-change indicators
- Welcome page with recent files
- Line numbers and current-line highlight
- Syntax highlighting for C++, C, Python, JavaScript, HTML, CSS, JSON, Markdown, and plain text
- Find and replace (`Ctrl+F`, `Ctrl+H`)
- Indentation with spaces, Shift+Tab, and basic auto-indent
- Persist font size, recent files, and last opened folder
- Fully offline: no login, telemetry, ads, or network features

## Technology

- C++17
- Qt 6 Widgets
- CMake
- MinGW64 on Windows

No Python, Node.js, Electron, or other external runtimes are required to run the editor.

## Build on Windows with MinGW64

The project is prepared for CMake + MinGW64. Visual Studio is not required.

### Requirements

- CMake 3.16 or newer
- MinGW-w64 (g++, mingw32-make or Ninja)
- Qt 6 with the **Widgets**, **Gui**, and **Core** modules

CMake does not assume a Qt install path. You must tell it where Qt is installed.

### 1. Add the toolchain to PATH

Example if MinGW is already on your machine:

```bat
set PATH=C:\mingw64\mingw64\bin;%PATH%
```

Use your real MinGW `bin` directory if it is different.

### 2. Configure

If you use the official Qt installer:

```bat
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=C:/path/to/Qt/6.x.x/mingw_64
```

If you use MSYS2 MinGW64, open an **MSYS2 MinGW64** shell (or add `C:\msys64\mingw64\bin` to PATH) after installing:

```bat
pacman -S --needed mingw-w64-x86_64-qt6-base mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja
```

Then configure with Ninja or MinGW Makefiles:

```bat
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=C:/msys64/mingw64
```

or:

```bat
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=C:/msys64/mingw64
```

`CMAKE_PREFIX_PATH` must point to the Qt 6 prefix that contains `lib/cmake/Qt6`.

### 3. Build

```bat
cmake --build build
```

The executable is written to `build/CodeL.exe`.

After a successful build on Windows, CMake deploys Qt plugins and then copies **every** required MinGW/Qt DLL next to the executable. That includes `Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`, compiler runtimes, and transitive libraries such as `libpng16-16.dll`, `libfreetype-6.dll`, `libharfbuzz-0.dll`, and `libmd4c.dll`.

Double-click `build\CodeL.exe`. No extra PATH setup is required.

If you already built before this deploy step existed, rebuild once:

```bat
cmake --build build
```

## Project structure

```
CodeL/
├── CMakeLists.txt
├── README.md
├── LICENSE
├── assets/
│   ├── icons/
│   └── themes/
├── src/
│   ├── main.cpp
│   ├── app/            Application and main window
│   ├── core/           Settings, recent files, themes
│   ├── editor/         Editor, tabs, highlighting, line numbers
│   ├── filesystem/     File I/O and explorer
│   ├── ui/             Welcome, About, find/replace, status bar
│   └── utils/          Icons and path helpers
└── resources/
    └── resources.qrc
```

## Keyboard shortcuts

| Action | Shortcut |
| --- | --- |
| New File | `Ctrl+N` |
| Open File | `Ctrl+O` |
| Open Folder | `Ctrl+Shift+O` |
| Save | `Ctrl+S` |
| Save As | `Ctrl+Shift+S` |
| Close tab | `Ctrl+W` |
| Undo | `Ctrl+Z` |
| Redo | `Ctrl+Y` |
| Cut / Copy / Paste | `Ctrl+X` / `Ctrl+C` / `Ctrl+V` |
| Select All | `Ctrl+A` |
| Find | `Ctrl+F` |
| Replace | `Ctrl+H` |
| Toggle Explorer | `Ctrl+B` |
| Zoom In | `Ctrl++` or `Ctrl+=` |
| Zoom Out | `Ctrl+-` |
| Reset Zoom | `Ctrl+0` |
| Fullscreen | `F11` |

## Roadmap

The V1 architecture leaves room for later work without changing the editor core:

- Light theme toggle in the UI
- Settings page (word wrap, tab width, theme)
- Terminal
- Git integration
- Language intelligence / go to definition
- Extensions

Those items are intentionally out of scope for V1.

## Credits

Created by Lynx.

Built with C++ and Qt.
