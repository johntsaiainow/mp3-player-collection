English | [繁體中文](README_TW.md)

# MP3 Player Collection

This repository consolidates John Tsai's MP3 / music-player projects into one place. Each project lives in its own subfolder with its **full original git history preserved** (merged via `git subtree add`, no squash). File contents are unchanged: each subfolder's git tree hash matches the original repository. The four projects span two platform families: Raspberry Pi + Yocto (2 projects) and ESP32-S3 CrowPanel touchscreen (2 projects).

The related multi-function AI Box project is not part of this collection; see [AIY-Box-Rebirth](https://github.com/johntsaiainow/AIY-Box-Rebirth).

## Projects at a glance

| Subfolder | Original repo | Hardware | Decoder / playback | Display / UI | Storage | Language / framework | Key features | Status |
|---|---|---|---|---|---|---|---|---|
| [`pi-agent-mp3-player/`](pi-agent-mp3-player/) | [pi-agent-mp3-player](https://github.com/johntsaiainow/pi-agent-mp3-player) | Raspberry Pi 3 + Google AIY Voice HAT V1 | Qt Multimedia (GStreamer backend) → ALSA | Qt 6 / QML touch GUI (EGLFS), album art, ID3 | Local directory (Yocto recipe can ship music) | Yocto + C++ / QML (plus a Python IPC test client) | Designed for AI-agent control: UNIX domain socket IPC (`/tmp/pi_agent_mp3.sock`), MQTT planned; AIY button / LED service | In development: Phases 1–2 largely done; voice, agent, and MQTT still planned |
| [`pi-player/`](pi-player/) | [pi-player](https://github.com/johntsaiainow/pi-player) | Raspberry Pi / any embedded or headless Linux | `mpv` (MP3 / FLAC) + ALSA | Plain-text terminal TUI, optional `chafa` cover art | Local directory | Python (a single `player.py` plus a BitBake recipe) | Minimal: only three files and few dependencies; can auto-start on tty1 at boot; safe shutdown | Early sketch (4 commits) |
| [`CrowPanel-MP3-Player/`](CrowPanel-MP3-Player/) | [CrowPanel-MP3-Player](https://github.com/johntsaiainow/CrowPanel-MP3-Player) | Elecrow CrowPanel 7.0" ESP32-S3 (800×480 RGB, GT911 touch) | ESP32-audioI2S 4.0.0 (software decode) → I2S (BCLK 42 / LRC 18 / DOUT 17) | LVGL 9.1 + LovyanGFX touch GUI, SD file browser | microSD (SPI: MOSI 11 / MISO 13 / SCK 12 / CS 10) | C++ / PlatformIO (Arduino framework) | Board documentation bundled (datasheets, Eagle schematics / PCB, 3D files); WiFiManager setup portal, DHT20 sensor, backlight / relay control | Working basic build in `7-Inch-Baaic/`; the root README is still a generic board guide and has not been updated |
| [`WinAmp-7Inch-LVGL/`](WinAmp-7Inch-LVGL/) (original repo is **private**) | [WinAmp-7Inch-LVGL](https://github.com/johntsaiainow/WinAmp-7Inch-LVGL) | Elecrow CrowPanel 7 Original (DIS08070H, ESP32-S3, 800×480) | ESP32-audioI2S 3.4.4 → I2S (BCLK 42 / LRC 18 / DATA 17), MP3 / PCM WAV / FLAC | LVGL 8.3.3, Winamp-style UI (moononournation's Winamp800x480 skin), Cubic11 / Noto Sans CJK fonts | microSD (FAT32, playlist up to 120 tracks) | C / Arduino IDE (`.ino`) | Classic Winamp interface; background art stored losslessly compressed in flash with miniz and decompressed into PSRAM at boot; USB serial commands (`play` / `vol` / `sd scan`…); progress, volume, skip | New (2026-11-29), a single commit, split out of a later-reverted commit in CrowPanel-MP3-Player |

## Project introductions and how they differ

### 1. pi-agent-mp3-player — a graphical player built for AI-agent control

Targets Raspberry Pi 3 + AIY Voice HAT + Yocto. The UI is a **Qt 6 / QML touch interface**; playback uses Qt Multimedia (GStreamer). The design keeps the player and the “agent” separate: a UNIX domain socket accepts play / pause / next / volume / status commands, with MQTT remote control and voice (STT / TTS) on the roadmap.

**What makes it different:** the only Pi project with a C++ / Qt graphical UI, and the only one built around AI-agent / voice commands. Feature work is still on the roadmap.

> Note: the original repo's `yocto/meta-openembedded`, `meta-qt6`, and `meta-raspberrypi` entries are git submodule pointers (gitlinks), but the original repo has no `.gitmodules` file, so they are kept as-is (pointers only, no content). Clone those layers yourself before building.

### 2. pi-player — a minimal terminal player

A single Python file wrapping `mpv`, with folder / album browsing, cover art (`mutagen` + `chafa`), volume and seek controls, and a Yocto recipe that can start it automatically on tty1.

**What makes it different:** smallest footprint and fewest dependencies; intended as a lightweight embedded audio playback core.

### 3. CrowPanel-MP3-Player — an ESP32-S3 touchscreen MP3 player (plus board docs)

Targets the 7-inch CrowPanel (ESP32-S3, 8 MB PSRAM). It browses a microSD card and decodes MP3 / WAV with ESP32-audioI2S; the GUI is LVGL 9.1. The implementation lives in `7-Inch-Baaic/` (PlatformIO), together with vendor datasheets, schematics / PCB files, and 3D models.

**What makes it different:** a microcontroller (no OS) approach, not Linux; a custom dark LVGL GUI, plus a Wi-Fi setup portal and DHT20 temperature / humidity. It also serves as a documentation store for this board.

### 4. WinAmp-7Inch-LVGL — a retro Winamp-style ESP32-S3 player

Same CrowPanel 7" hardware, but Arduino IDE + LVGL 8.3.3, with a full Winamp-style skin (including CJK fonts). It plays MP3 / WAV / FLAC and exposes serial debug commands.

**How it differs from CrowPanel-MP3-Player:** same board, different approach — the former is PlatformIO + LVGL 9.1 with a modern GUI and board documentation; this one is Arduino IDE + LVGL 8 with a Winamp skin, emphasizing appearance, FLAC support, and memory tricks (compressed background art).

## Platform approaches

| Approach | Project | In one sentence |
|---|---|---|
| Linux GUI + agent | pi-agent-mp3-player | Qt touch UI, designed for AI voice control |
| Minimal Linux TUI | pi-player | Single-file Python + mpv |
| MCU touch (modern GUI) | CrowPanel-MP3-Player | ESP32-S3, LVGL 9, plus board docs |
| MCU touch (Winamp style) | WinAmp-7Inch-LVGL | ESP32-S3, LVGL 8, retro look |

## History and sources

- Each subfolder preserves its full git history (original commit SHAs are unchanged, except `WinAmp-7Inch-LVGL`: the original repo is private, so the files were fetched via the GitHub API and rebuilt as a single commit with the same tree, author, and date; the tree hash matches the original repo exactly).
- The original repositories have not been deleted or archived.
- To follow one project's history: `git log -- <subfolder>`.
