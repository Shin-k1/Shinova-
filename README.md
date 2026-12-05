# SHINOVA Media Converter
Open-source, offline, glass-style media converter (Windows first, Android planned). Qt 6 / QML + C++, FFmpeg as external process.
**Status: Stage 1-3 + parts of 5/8** (window, glass UI, wallpapers, colour detection, appearance). Conversion engine, history and packaging of FFmpeg come next.
## Build
Easiest: push to GitHub, open Actions, download `SHINOVA-windows`.
Manual: install Qt 6.5+ (MSVC), CMake, Ninja; `set QT_DIR=...` and run `build-windows.bat`.
## Licenses
MIT (see LICENSE). Qt is LGPLv3 (dynamic linking). FFmpeg (to be bundled later) is LGPL/GPL depending on build; see THIRD_PARTY_NOTICES.md.

## FFmpeg
SHINOVA runs `ffmpeg`/`ffprobe` as separate programs. Install with `winget install Gyan.FFmpeg`, or put `ffmpeg.exe` and `ffprobe.exe` in a folder named `ffmpeg` next to SHINOVA.exe, or use Settings → Locate.
