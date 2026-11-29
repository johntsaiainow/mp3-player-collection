# CrowPanel 7 Original Winamp Music Player

An Arduino music player for the Elecrow CrowPanel 7 Original (DIS08070H, ESP32-S3, 800 × 480). It uses moononournation’s Winamp800x480 skin, including the background, button graphics, fonts, and SquareLine layout. The firmware stores the background as losslessly compressed data in flash and decompresses it into PSRAM at startup. [Upstream Winamp800x480 source](https://github.com/moononournation/LVGL_Music_Player/tree/362f17e3b336d5b08f26109442fff1b44855fd83/Winamp800x480)

## About Winamp

Winamp is a classic Windows desktop music player known for its interchangeable skins, playlists, and visualization plug-ins. This project brings the upstream Winamp-style interface to the CrowPanel’s 7-inch touchscreen and plays music from microSD through the board’s I²S speaker connector. [Winamp Help Center](https://support.winamp.com/winamp-desktop-player-for-windows)

## References

- Adafruit’s 2023 article features a Winamp-style music player built with an ESP32 and LCD. [Adafruit Blog](https://blog.adafruit.com/2023/05/17/a-winamp-clone-music-player-on-an-esp32-with-lcd-display-music-esp32/)
- moononournation’s upstream project provides LVGL player layouts at several resolutions. This project uses its 800 × 480 skin and SquareLine layout. [LVGL_Music_Player](https://github.com/moononournation/LVGL_Music_Player)

## Arduino IDE setup

1. In Boards Manager, install **esp32 3.3.8** by Espressif Systems.
2. In Library Manager, install **lvgl 8.3.3** and **ESP32-audioI2S-master 3.4.4** by schreibfaul1.
3. In the Arduino sketchbook’s `libraries` directory, create `lv_conf.h` next to the `lvgl` folder. If you already have a configuration, merge the settings below and keep LVGL 8’s Label, Image, Button, Roller, Slider, and Default Theme enabled.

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

4. Open [CrowPanelMusicPlayer.ino](CrowPanelMusicPlayer/CrowPanelMusicPlayer.ino). Apply these settings in **Tools**, select the serial port, and upload.

| Option | Setting |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 4MB |
| Flash Mode | DIO 80MHz |
| PSRAM | OPI PSRAM |
| Partition Scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
| USB CDC On Boot | Disabled |
| Upload Speed | 460800 |
| Core Debug Level | None |

If a V1.0 board does not enter download mode automatically, hold **BOOT**, press **RESET** once, and release **BOOT** before uploading. The serial monitor runs at 115200 baud.

## Playing music

- Put MP3, PCM WAV, or FLAC files in the root or any subdirectory of a FAT32 microSD card. The playlist holds up to 120 tracks.
- Connect a speaker to the board’s SPK connector. The I²S signals are BCLK on GPIO42, LRCLK on GPIO18, and DATA on GPIO17. [Elecrow hardware documentation](https://www.elecrow.com/wiki/esp32-display-702727-intelligent-touch-screen-wi-fi26ble-800480-hmi-display.html)
- Tap a track to play it. The touchscreen provides playback controls, volume, a seek slider, and an elapsed-time display. Playback advances to the next track until the end of the playlist.
- After changing the microSD card, tap the **lightning icon** at the lower-right corner of the playback panel to rescan it. If touch is unresponsive, open the serial monitor to check whether the sketch detected the GT911. The sketch checks for the V3.0 PCA9557 expander and probes both GT911 I²C addresses.

The **INFO** panel displays the track filename and playback status.

## USB-C serial commands

Connect the panel with a USB-C data cable. Open a serial monitor at **115200 baud, 8N1** and select **Newline** or **Both NL & CR**. On Linux, the port is typically `/dev/ttyUSB0`. Commands and logs use the panel’s USB-to-UART bridge (UART0).

| Command | Function |
| --- | --- |
| `help` | Show available commands |
| `status` | Report startup stage, GT911 address, free memory, SD mount status, and playback state |
| `sd scan` | Stop playback, remount the card, scan the root and all subdirectories, and report SPI speed and card capacity |
| `list` | List track numbers and full paths |
| `play` / `play 1` | Play or resume the selected track, or play a track by number |
| `pause` / `stop` / `next` / `prev` | Pause, stop, or skip to the next or previous track |
| `vol` / `vol 8` | Read or set the volume, from 0 to 31 |

To troubleshoot SD access, send `status`, `sd scan`, and `list` in that order. To capture startup messages, open the serial monitor before pressing **RESET**.
