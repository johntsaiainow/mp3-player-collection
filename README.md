# MP3 Player Collection｜MP3 播放器作品集

> **English summary:** This repository consolidates all of John Tsai's MP3/music-player projects into one place. Each project lives in its own subfolder with its **full original git history preserved** (merged via `git subtree add`, no squash). The projects span three platform families: Raspberry Pi + Yocto (3 projects) and ESP32-S3 CrowPanel touchscreen (2 projects).

這個 repository 把 `johntsaiainow` 底下所有與 MP3／音樂播放器有關的專案集中在一起。每個專案放在各自的子資料夾，**完整保留原本的 git 歷史**（以 `git subtree add` 合併，未 squash），所有檔案原封不動（每個子資料夾的 git tree hash 與原 repo 完全一致）。

## 收錄專案一覽

| 子資料夾 | 原始 repo | 硬體平台 | 解碼／播放引擎 | 顯示／介面 | 儲存 | 語言／框架 | 主要特色 | 狀態 |
|---|---|---|---|---|---|---|---|---|
| [`AIY-Box-Rebirth/`](AIY-Box-Rebirth/) | [AIY-Box-Rebirth](https://github.com/johntsaiainow/AIY-Box-Rebirth) | Raspberry Pi 3 + Google AIY Voice HAT V1 | `mpv`（MP3／FLAC）、PulseAudio、BlueZ／oFono | HDMI／TTY 終端機選單（kmscon，支援 UTF-8／CJK），Chafa 專輯封面，儀表板（時鐘、天氣、路況） | 本機 SD、`AION-MUSIC` 分割區、SMB、Google Drive（rclone） | Yocto Scarthgap + Python | 完整成品級 SD 映像：網路電台、藍牙 A2DP／HFP 通話、藍牙簡訊、Wi-Fi／儲存管理、播放清單 | 已發佈 release v20261118（含 .wic.bz2 映像）；已移除 AI 語音功能 |
| [`pi-agent-mp3-player/`](pi-agent-mp3-player/) | [pi-agent-mp3-player](https://github.com/johntsaiainow/pi-agent-mp3-player) | Raspberry Pi 3 + Google AIY Voice HAT V1 | Qt Multimedia（GStreamer 後端）→ ALSA | Qt 6 / QML 觸控 GUI（EGLFS），專輯封面、ID3 | 本機目錄（可由 Yocto recipe 放入音樂） | Yocto + C++ / QML（另有 Python IPC 測試端） | 為「AI Agent 控制」而設計：UNIX Domain Socket IPC（`/tmp/pi_agent_mp3.sock`），預留 MQTT；AIY 按鈕／LED 服務 | 開發中：Phase 1–2 大致完成；語音、Agent、MQTT 尚在規劃 |
| [`pi-player/`](pi-player/) | [pi-player](https://github.com/johntsaiainow/pi-player) | Raspberry Pi／任何嵌入式或無頭 Linux | `mpv`（MP3／FLAC）＋ ALSA | 純文字終端機 TUI，可選 `chafa` 封面 | 本機目錄 | Python（單一 `player.py` + BitBake recipe） | 最精簡：僅 3 個檔案、極少相依；可開機自動從 tty1 啟動、可安全關機 | 早期小品（4 commits），與 AIY-Box-Rebirth 的播放器屬同一系列（後者是大幅擴充版） |
| [`CrowPanel-MP3-Player/`](CrowPanel-MP3-Player/) | [CrowPanel-MP3-Player](https://github.com/johntsaiainow/CrowPanel-MP3-Player) | Elecrow CrowPanel 7.0" ESP32-S3（800×480 RGB、GT911 觸控） | ESP32-audioI2S 4.0.0（軟體解碼）→ I2S（BCLK 42／LRC 18／DOUT 17） | LVGL 9.1 + LovyanGFX 觸控 GUI，SD 檔案瀏覽器 | microSD（SPI：MOSI 11／MISO 13／SCK 12／CS 10） | C++／PlatformIO（Arduino framework） | 板子官方資料（資料手冊、Eagle 原理圖／PCB、3D 檔）一併收錄；WiFiManager 設定頁、DHT20 感測器、背光／繼電器控制 | 可運作的基礎版（`7-Inch-Baaic/`）；根目錄 README 仍是通用說明，尚未更新 |
| [`WinAmp-7Inch-LVGL/`](WinAmp-7Inch-LVGL/)（原 repo 為 **private**） | [WinAmp-7Inch-LVGL](https://github.com/johntsaiainow/WinAmp-7Inch-LVGL) | Elecrow CrowPanel 7 Original（DIS08070H，ESP32-S3，800×480） | ESP32-audioI2S 3.4.4 → I2S（BCLK 42／LRC 18／DATA 17），MP3／PCM WAV／FLAC | LVGL 8.3.3，Winamp 風格外觀（moononournation 的 Winamp800x480 skin），Cubic11／Noto Sans CJK 字型 | microSD（FAT32，播放清單最多 120 首） | C／Arduino IDE（`.ino`） | 經典 Winamp 介面；背景圖以 miniz 無損壓縮存於 flash、開機解壓到 PSRAM；USB 序列埠指令（`play`／`vol`／`sd scan`…）；進度、音量、跳播 | 新（2026-11-29），單一 commit，由 CrowPanel-MP3-Player 內被 revert 的同名 commit 獨立出來 |

## 各專案介紹與差異

### 1. AIY-Box-Rebirth — 成品級的 Raspberry Pi MP3 盒子
把 Google AIY Voice Kit V1 改造成可聯網的音樂／網路電台播放器，並支援藍牙免持通話。以 Yocto（Scarthgap 5.0 LTS）建置完整映像 `core-image-aion-mp3`，UI 是 kmscon 上的 UTF-8/CJK 終端機選單與儀表板。
**與其他專案的差異：** 功能最完整（網路電台、SMB／Google Drive、藍牙音樂與通話／簡訊、天氣路況儀表板、Wi-Fi／儲存管理、SD 備份／燒錄腳本），並且已有可下載的 SD 卡映像 release。重點在「像家電一樣可交付」，而非單純播放。
> 注意：GitHub Release 上的大型資產（`.wic.bz2`，約 200 MB）不屬於 git 內容，**沒有**被複製進本 repo；原 repo 的 release 仍保留在 [這裡](https://github.com/johntsaiainow/AIY-Box-Rebirth/releases/tag/v20261118)。本 repo 以 tag `AIY-Box-Rebirth/v20261118` 標記同一個 commit。

### 2. pi-agent-mp3-player — 給 AI Agent 控制的圖形化播放器
同樣是 Raspberry Pi 3 + AIY Voice HAT + Yocto，但 UI 走 **Qt 6／QML 觸控介面**，播放用 Qt Multimedia（GStreamer）。核心設計是把播放器與「Agent」分離：以 UNIX Domain Socket 接受 play／pause／next／volume／status 指令，並規劃 MQTT 遠端控制與語音（STT／TTS）。
**與其他專案的差異：** 唯一採用 C++／Qt 圖形 UI 的 Pi 專案，也是唯一以「AI Agent／語音指令」為架構中心的專案；功能面仍在 roadmap 階段。
> 注意：原 repo 的 `yocto/meta-openembedded`、`meta-qt6`、`meta-raspberrypi` 是 git submodule 指標（gitlink），但原 repo 並沒有 `.gitmodules`，所以保持原樣（只是指標，不含內容）；建置前需自行 clone 這些 layer。

### 3. pi-player — 最小化的終端機播放器
單一 Python 檔包裝 `mpv`，提供資料夾／專輯瀏覽、封面（`mutagen` + `chafa`）、音量與跳轉控制，並附 Yocto recipe 可在 tty1 自動啟動。
**與其他專案的差異：** 體積最小、相依最少，適合當作「嵌入式音訊播放核心」；AIY-Box-Rebirth 的 `player.py`（1,262 行）可視為它的大幅擴充版。

### 4. CrowPanel-MP3-Player — ESP32-S3 觸控螢幕 MP3 播放器（含板子資料）
以 7 吋 CrowPanel（ESP32-S3、PSRAM 8 MB）為目標，從 SD 卡瀏覽並以 ESP32-audioI2S 解碼 MP3／WAV，GUI 為 LVGL 9.1。實作位於 `7-Inch-Baaic/`（PlatformIO），並收錄原廠資料手冊、原理圖／PCB、3D 檔等硬體參考。
**與其他專案的差異：** 微控制器（無 OS）方案，沒有 Linux；介面是自製的 LVGL 深色 GUI，另外整合 Wi-Fi 設定入口與 DHT20 溫濕度。它也是此板子相關資源的「資料倉」。

### 5. WinAmp-7Inch-LVGL — 復古 Winamp 外觀的 ESP32-S3 播放器
同一塊 CrowPanel 7"，但改用 Arduino IDE + LVGL 8.3.3，介面完整還原 Winamp 風格（含 CJK 字型），支援 MP3／WAV／FLAC，並提供序列埠除錯指令。
**與 CrowPanel-MP3-Player 的差異：** 同硬體、不同取向——前者是 PlatformIO + LVGL 9.1 的現代 GUI 與硬體資料倉；後者是 Arduino IDE + LVGL 8 的 Winamp 皮膚，著重外觀與 FLAC 支援、記憶體技巧（壓縮背景圖）。

## 三種平台取向的比較

| 取向 | 專案 | 一句話 |
|---|---|---|
| Linux 成品／家電 | AIY-Box-Rebirth | 功能最全、可直接燒錄映像 |
| Linux GUI + Agent | pi-agent-mp3-player | Qt 觸控介面，為 AI 語音控制設計 |
| Linux 極簡 TUI | pi-player | 單檔 Python + mpv |
| MCU 觸控（現代 GUI） | CrowPanel-MP3-Player | ESP32-S3、LVGL 9、含板子資料 |
| MCU 觸控（Winamp 風） | WinAmp-7Inch-LVGL | ESP32-S3、LVGL 8、復古外觀 |

## 關於歷史與來源

- 每個子資料夾的 git 歷史都完整保留（原始 commit SHA 不變，除 `WinAmp-7Inch-LVGL` 因原 repo 為 private，使用 GitHub API 取回內容後，以相同 tree、作者與時間重建為單一 commit，tree hash 與原 repo 完全相同）。
- 原始 repo 保持不變，未刪除、未封存。
- 若要追溯單一專案的歷史：`git log -- <子資料夾>`。
