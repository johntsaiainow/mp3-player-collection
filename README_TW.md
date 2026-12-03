<p align="center"><img src="docs/branding/banner.svg" alt="MP3 Player Collection — Music Across Machines" width="100%"></p>

<p align="center"><strong>跨越不同硬體，讓音樂持續播放。</strong></p>

<p align="center">
  <img alt="Platforms: Raspberry Pi and ESP32-S3" src="https://img.shields.io/badge/platforms-Raspberry_Pi_%7C_ESP32--S3-27647d">
  <img alt="Four player projects" src="https://img.shields.io/badge/projects-4-c3a06b">
  <img alt="Interfaces: Qt, TUI and LVGL" src="https://img.shields.io/badge/interfaces-Qt_%7C_TUI_%7C_LVGL-408d93">
  <img alt="Repository visibility: private" src="https://img.shields.io/badge/visibility-private-475569">
</p>

<p align="center">
  <a href="README.md">English</a> ·
  <a href="#收錄專案一覽">專案總覽</a> ·
  <a href="#平台取向的比較">平台比較</a> ·
  <a href="README.md">English documentation</a>
</p>

---

## 四種播放器，兩個硬體家族

<table>
<tr>
<td align="center" width="25%"><a href="pi-agent-mp3-player/"><img src="docs/branding/pi-agent-mp3-player.svg" width="125" alt="Pi Agent MP3 Player badge"></a><br><strong>Pi Agent MP3</strong><br><small>Qt / Agent</small></td>
<td align="center" width="25%"><a href="pi-player/"><img src="docs/branding/pi-player.svg" width="125" alt="Pi Player badge"></a><br><strong>Pi Player</strong><br><small>Linux / mpv</small></td>
<td align="center" width="25%"><a href="CrowPanel-MP3-Player/"><img src="docs/branding/CrowPanel-MP3-Player.svg" width="125" alt="CrowPanel MP3 badge"></a><br><strong>CrowPanel</strong><br><small>ESP32 / LVGL 9</small></td>
<td align="center" width="25%"><a href="WinAmp-7Inch-LVGL/"><img src="docs/branding/WinAmp-7Inch-LVGL.svg" width="125" alt="WinAmp 7 Inch badge"></a><br><strong>WinAmp 7″</strong><br><small>ESP32 / LVGL 8</small></td>
</tr>
</table>

**原始專案的歷史與檔案保持不變。** 本頁展示四個工程方向，實際功能及開發狀態以以下技術文件為準。

---

這個 repository 把 `johntsaiainow` 底下與 MP3／音樂播放器有關的專案集中在一起。每個專案放在各自的子資料夾，**完整保留原本的 git 歷史**（以 `git subtree add` 合併，未 squash），所有檔案原封不動（每個子資料夾的 git tree hash 與原 repo 完全一致）。

相關的多功能 AI Box 專案不在此作品集內，見 [AIY-Box-Rebirth](https://github.com/johntsaiainow/AIY-Box-Rebirth)。

## 收錄專案一覽

| 子資料夾 | 原始 repo | 硬體平台 | 解碼／播放引擎 | 顯示／介面 | 儲存 | 語言／框架 | 主要特色 | 狀態 |
|---|---|---|---|---|---|---|---|---|
| [`pi-agent-mp3-player/`](pi-agent-mp3-player/) | [pi-agent-mp3-player](https://github.com/johntsaiainow/pi-agent-mp3-player) | Raspberry Pi 3 + Google AIY Voice HAT V1 | Qt Multimedia（GStreamer 後端）→ ALSA | Qt 6 / QML 觸控 GUI（EGLFS），專輯封面、ID3 | 本機目錄（可由 Yocto recipe 放入音樂） | Yocto + C++ / QML（另有 Python IPC 測試端） | 為「AI Agent 控制」而設計：UNIX Domain Socket IPC（`/tmp/pi_agent_mp3.sock`），預留 MQTT；AIY 按鈕／LED 服務 | 開發中：Phase 1–2 大致完成；語音、Agent、MQTT 尚在規劃 |
| [`pi-player/`](pi-player/) | [pi-player](https://github.com/johntsaiainow/pi-player) | Raspberry Pi／任何嵌入式或無頭 Linux | `mpv`（MP3／FLAC）＋ ALSA | 純文字終端機 TUI，可選 `chafa` 封面 | 本機目錄 | Python（單一 `player.py` + BitBake recipe） | 最精簡：僅 3 個檔案、極少相依；可開機自動從 tty1 啟動、可安全關機 | 早期小品（4 commits） |
| [`CrowPanel-MP3-Player/`](CrowPanel-MP3-Player/) | [CrowPanel-MP3-Player](https://github.com/johntsaiainow/CrowPanel-MP3-Player) | Elecrow CrowPanel 7.0" ESP32-S3（800×480 RGB、GT911 觸控） | ESP32-audioI2S 4.0.0（軟體解碼）→ I2S（BCLK 42／LRC 18／DOUT 17） | LVGL 9.1 + LovyanGFX 觸控 GUI，SD 檔案瀏覽器 | microSD（SPI：MOSI 11／MISO 13／SCK 12／CS 10） | C++／PlatformIO（Arduino framework） | 板子官方資料（資料手冊、Eagle 原理圖／PCB、3D 檔）一併收錄；WiFiManager 設定頁、DHT20 感測器、背光／繼電器控制 | 可運作的基礎版（`7-Inch-Baaic/`）；根目錄 README 仍是通用說明，尚未更新 |
| [`WinAmp-7Inch-LVGL/`](WinAmp-7Inch-LVGL/)（原 repo 為 **private**） | [WinAmp-7Inch-LVGL](https://github.com/johntsaiainow/WinAmp-7Inch-LVGL) | Elecrow CrowPanel 7 Original（DIS08070H，ESP32-S3，800×480） | ESP32-audioI2S 3.4.4 → I2S（BCLK 42／LRC 18／DATA 17），MP3／PCM WAV／FLAC | LVGL 8.3.3，Winamp 風格外觀（moononournation 的 Winamp800x480 skin），Cubic11／Noto Sans CJK 字型 | microSD（FAT32，播放清單最多 120 首） | C／Arduino IDE（`.ino`） | 經典 Winamp 介面；背景圖以 miniz 無損壓縮存於 flash、開機解壓到 PSRAM；USB 序列埠指令（`play`／`vol`／`sd scan`…）；進度、音量、跳播 | 新（2026-11-29），單一 commit，由 CrowPanel-MP3-Player 內被 revert 的同名 commit 獨立出來 |

## 各專案介紹與差異

### 1. pi-agent-mp3-player — 給 AI Agent 控制的圖形化播放器
以 Raspberry Pi 3 + AIY Voice HAT + Yocto 為平台，UI 走 **Qt 6／QML 觸控介面**，播放用 Qt Multimedia（GStreamer）。核心設計是把播放器與「Agent」分離：以 UNIX Domain Socket 接受 play／pause／next／volume／status 指令，並規劃 MQTT 遠端控制與語音（STT／TTS）。
**與其他專案的差異：** 唯一採用 C++／Qt 圖形 UI 的 Pi 專案，也是唯一以「AI Agent／語音指令」為架構中心的專案；功能面仍在 roadmap 階段。
> 注意：原 repo 的 `yocto/meta-openembedded`、`meta-qt6`、`meta-raspberrypi` 是 git submodule 指標（gitlink），但原 repo 並沒有 `.gitmodules`，所以保持原樣（只是指標，不含內容）；建置前需自行 clone 這些 layer。

### 2. pi-player — 最小化的終端機播放器
單一 Python 檔包裝 `mpv`，提供資料夾／專輯瀏覽、封面（`mutagen` + `chafa`）、音量與跳轉控制，並附 Yocto recipe 可在 tty1 自動啟動。
**與其他專案的差異：** 體積最小、相依最少，適合當作「嵌入式音訊播放核心」。

### 3. CrowPanel-MP3-Player — ESP32-S3 觸控螢幕 MP3 播放器（含板子資料）
以 7 吋 CrowPanel（ESP32-S3、PSRAM 8 MB）為目標，從 SD 卡瀏覽並以 ESP32-audioI2S 解碼 MP3／WAV，GUI 為 LVGL 9.1。實作位於 `7-Inch-Baaic/`（PlatformIO），並收錄原廠資料手冊、原理圖／PCB、3D 檔等硬體參考。
**與其他專案的差異：** 微控制器（無 OS）方案，沒有 Linux；介面是自製的 LVGL 深色 GUI，另外整合 Wi-Fi 設定入口與 DHT20 溫濕度。它也是此板子相關資源的「資料倉」。

### 4. WinAmp-7Inch-LVGL — 復古 Winamp 外觀的 ESP32-S3 播放器
同一塊 CrowPanel 7"，但改用 Arduino IDE + LVGL 8.3.3，介面完整還原 Winamp 風格（含 CJK 字型），支援 MP3／WAV／FLAC，並提供序列埠除錯指令。
**與 CrowPanel-MP3-Player 的差異：** 同硬體、不同取向——前者是 PlatformIO + LVGL 9.1 的現代 GUI 與硬體資料倉；後者是 Arduino IDE + LVGL 8 的 Winamp 皮膚，著重外觀與 FLAC 支援、記憶體技巧（壓縮背景圖）。

## 平台取向的比較

| 取向 | 專案 | 一句話 |
|---|---|---|
| Linux GUI + Agent | pi-agent-mp3-player | Qt 觸控介面，為 AI 語音控制設計 |
| Linux 極簡 TUI | pi-player | 單檔 Python + mpv |
| MCU 觸控（現代 GUI） | CrowPanel-MP3-Player | ESP32-S3、LVGL 9、含板子資料 |
| MCU 觸控（Winamp 風） | WinAmp-7Inch-LVGL | ESP32-S3、LVGL 8、復古外觀 |

## 關於歷史與來源

- 每個子資料夾的 git 歷史都完整保留（原始 commit SHA 不變，除 `WinAmp-7Inch-LVGL` 因原 repo 為 private，使用 GitHub API 取回內容後，以相同 tree、作者與時間重建為單一 commit，tree hash 與原 repo 完全相同）。
- 原始 repo 保持不變，未刪除、未封存。
- 若要追溯單一專案的歷史：`git log -- <子資料夾>`。
