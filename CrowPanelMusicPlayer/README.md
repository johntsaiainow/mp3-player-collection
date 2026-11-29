# CrowPanel 7 Original Winamp 音樂播放器

Arduino sketch，適用於 Elecrow CrowPanel 7 Original（DIS08070H，ESP32-S3，800×480）。使用 moononournation 專案的 Winamp800x480 皮膚，包括原有的背景、按鈕圖、字型和 SquareLine 版面。背景以無損壓縮存入 flash，在開機時解壓到 PSRAM。[上游 Winamp800x480](https://github.com/moononournation/LVGL_Music_Player/tree/362f17e3b336d5b08f26109442fff1b44855fd83/Winamp800x480)

## Arduino IDE 設定

1. 在 Boards Manager 安裝 Espressif Systems 的 **esp32 3.3.8**。
2. 在 Library Manager 安裝 **lvgl 8.3.3** 和 schreibfaul1 的 **ESP32-audioI2S-master 3.4.4**。
3. 在 Arduino sketchbook 的 `libraries` 資料夾中，於 `lvgl` 資料夾旁建立 `lv_conf.h`。若已有設定檔，請合併下列設定並保留 LVGL 8 的預設 Label、Image、Button、Roller、Slider 及 Default Theme。

   ```c
   #ifndef LV_CONF_H
   #define LV_CONF_H
   #define LV_COLOR_DEPTH 16
   #define LV_COLOR_16_SWAP 0
   #define LV_MEM_SIZE (72U * 1024U)
   #define LV_FONT_FMT_TXT_LARGE 1
   #define LV_USE_FONT_COMPRESSED 1
   #endif
   ```

4. 開啟 [CrowPanelMusicPlayer.ino](CrowPanelMusicPlayer.ino)，在 **Tools** 選擇以下設定，選好序列埠後上傳。

| 選項 | 設定 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 4MB |
| Flash Mode | DIO 80MHz |
| PSRAM | OPI PSRAM |
| Partition Scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
| USB CDC On Boot | Disabled |
| Upload Speed | 460800 |
| Core Debug Level | None |

V1.0 如果無法自動進入下載模式，按住 BOOT、按一下 RESET，再放開 BOOT 後上傳。序列監控器使用 115200 baud。

## 播放音樂

- 將 MP3、PCM WAV 或 FLAC 放入 FAT32 microSD 卡的根目錄或任意子目錄。播放清單最多讀取 120 首。
- 將喇叭接到面板的 SPK 插座。I²S 使用 BCLK GPIO42、LRCLK GPIO18 和 DATA GPIO17。[Elecrow 硬體資料](https://www.elecrow.com/wiki/esp32-display-702727-intelligent-touch-screen-wi-fi26ble-800480-hmi-display.html)
- 點選歌曲開始播放。介面提供播放、暫停、停止、上一首、下一首、音量、進度拖曳與時間顯示。歌曲結束時會接續播放到清單末尾。
- 更換 microSD 後，點播放區右下角的**閃電圖示**重新載入。若觸控沒有反應，可從序列監控器檢查是否找到 GT911。Sketch 會偵測 V3.0 的 PCA9557，並探測 GT911 的兩種 I²C 位址。

右側 INFO 目前顯示歌曲檔名與播放狀態。

## USB-C 序列指令

用 USB-C 資料線連接面板，開啟 **115200 baud、8N1** 序列監控器，行尾設定為 **Newline** 或 **Both NL & CR**。Linux 通常使用 `/dev/ttyUSB0`。指令與日誌透過面板的 USB-UART（UART0）。

| 指令 | 功能 |
| --- | --- |
| `help` | 顯示指令 |
| `status` | 顯示開機階段、GT911 位址、可用記憶體、SD 掛載狀態及播放狀態 |
| `sd scan` | 停止播放、重新掛載卡片並掃描根目錄與所有子目錄，回報 SPI 速度與容量 |
| `list` | 列出歌曲編號與完整路徑 |
| `play` / `play 1` | 播放目前的歌曲或指定編號 |
| `pause` / `stop` / `next` / `prev` | 暫停、停止、下一首、上一首 |
| `vol` / `vol 8` | 讀取或設定音量，範圍 0–31 |

排查 SD 時依序送出 `status`、`sd scan`、`list`。若要看開機訊息，先開啟序列監控器，再按面板上的 **RESET**。
