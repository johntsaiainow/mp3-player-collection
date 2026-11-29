#include <Arduino.h>
#include <SD.h>
#include <SPI.h>
#include <Audio.h>
#include <algorithm>
#include <vector>
#include "CrowPanel.h"
#include "src/winamp/ui.h"

static Audio *audio;
static std::vector<String> tracks;
static int selected = -1;
static bool paused;
static bool playing;
static bool ready;
static lv_obj_t *infoLabel;
static uint32_t sdClockHz;
static uint64_t sdCapacityMiB;
static const char *startupStage = "panel";

constexpr size_t MaxTracks = 120;
constexpr int ProgressSteps = 1000;
constexpr int VolumeSteps = 31;
constexpr int InitialVolume = 8;

static const char *fileName(const String &path) {
    return path.c_str() + path.lastIndexOf('/') + 1;
}

static void showInfo(const char *message) {
    lv_label_set_text(infoLabel, message);
    Serial0.println(message);
}

static void updateProgress() {
    const uint32_t current = playing ? audio->getAudioCurrentTime() : 0;
    const uint32_t duration = playing ? audio->getAudioFileDuration() : 0;
    lv_label_set_text_fmt(ui_LabelProgress, "%02lu:%02lu",
                          (unsigned long)(current / 60), (unsigned long)(current % 60));
    lv_label_set_text_fmt(ui_LabelKbps, "%lu", playing ? (unsigned long)(audio->getBitRate() / 1000) : 0UL);
    lv_label_set_text_fmt(ui_LabelKHz, "%lu", playing ? (unsigned long)(audio->getSampleRate() / 1000) : 0UL);

    if (!lv_slider_is_dragged(ui_ScaleProgress)) {
        const int position = duration ? std::min<uint64_t>(ProgressSteps, uint64_t(current) * ProgressSteps / duration) : 0;
        lv_slider_set_value(ui_ScaleProgress, position, LV_ANIM_OFF);
        if (duration && playing && !paused && duration <= UINT16_MAX) {
            lv_obj_clear_state(ui_ScaleProgress, LV_STATE_DISABLED);
        } else {
            lv_obj_add_state(ui_ScaleProgress, LV_STATE_DISABLED);
        }
    }
}

static void playTrack(int index) {
    if (index < 0 || index >= static_cast<int>(tracks.size())) return;
    audio->stopSong();
    selected = index;
    paused = false;
    playing = audio->connecttoFS(SD, tracks[index].c_str());
    const char *name = fileName(tracks[index]);
    lv_label_set_text(ui_LabelPlaying, name);
    lv_roller_set_selected(ui_RollerPlayList, selected, LV_ANIM_OFF);
    if (playing) {
        lv_label_set_text(infoLabel, name);
        Serial0.printf("Playing %d: %s\n", selected + 1, tracks[index].c_str());
    } else {
        showInfo("Cannot open this file");
        Serial0.printf("Audio open failed: %s\n", tracks[index].c_str());
    }
    updateProgress();
}

static void stepTrack(int direction) {
    if (tracks.empty()) return;
    const int count = static_cast<int>(tracks.size());
    playTrack(selected < 0 ? (direction < 0 ? count - 1 : 0) : (selected + direction + count) % count);
}

static void changeTrack(lv_event_t *event) {
    stepTrack(static_cast<int>(reinterpret_cast<intptr_t>(lv_event_get_user_data(event))));
}

static void resumePlayback(lv_event_t *) {
    if (!playing) {
        playTrack(selected < 0 ? 0 : selected);
    } else if (paused && audio->pauseResume() && audio->isRunning()) {
        paused = false;
        lv_label_set_text(infoLabel, fileName(tracks[selected]));
    }
}

static void pausePlayback(lv_event_t *) {
    if (playing && !paused && audio->isRunning() && audio->pauseResume()) {
        paused = !audio->isRunning();
        if (paused) showInfo("Paused");
    }
}

static void stopPlayback(lv_event_t *) {
    audio->stopSong();
    playing = false;
    paused = false;
    showInfo("Stopped");
    updateProgress();
}

static void chooseTrack(lv_event_t *) {
    playTrack(lv_roller_get_selected(ui_RollerPlayList));
}

static void changeVolume(lv_event_t *) {
    audio->setVolume(lv_slider_get_value(ui_ScaleVolume));
}

static void seekPlayback(lv_event_t *) {
    if (!playing || paused) return;
    const uint32_t duration = audio->getAudioFileDuration();
    if (duration && duration <= UINT16_MAX) {
        const uint32_t position = lv_slider_get_value(ui_ScaleProgress);
        audio->setAudioPlayTime((position * duration) / ProgressSteps);
    }
}

static bool collectTracks() {
    File directory = SD.open("/");
    if (!directory || !directory.isDirectory()) return false;
    // Keep only one directory open so scanning does not depend on nesting depth.
    std::vector<String> pendingDirectories;
    while (tracks.size() < MaxTracks) {
        File entry = directory.openNextFile();
        if (!entry) {
            directory.close();
            while (!pendingDirectories.empty() && !directory) {
                directory = SD.open(pendingDirectories.back());
                pendingDirectories.pop_back();
                if (directory && !directory.isDirectory()) directory.close();
            }
            if (!directory) break;
            continue;
        }
        String path(entry.path());
        if (entry.isDirectory()) {
            pendingDirectories.push_back(std::move(path));
            continue;
        }
        String extension = path.substring(path.lastIndexOf('.') + 1);
        extension.toLowerCase();
        if (extension == "mp3" || extension == "wav" || extension == "flac") {
            tracks.push_back(std::move(path));
        }
    }
    return true;
}

static void reloadCard(lv_event_t *) {
    stopPlayback(nullptr);
    selected = -1;
    tracks.clear();
    lv_roller_set_options(ui_RollerPlayList, "", LV_ROLLER_MODE_NORMAL);
    lv_label_set_text(ui_LabelPlaying, "");
    SD.end();
    sdClockHz = 0;
    sdCapacityMiB = 0;
    for (uint32_t clock : {4000000UL, 1000000UL}) {
        Serial0.printf("Mounting microSD at %lu Hz\n", (unsigned long)clock);
        if (SD.begin(CrowPanel::SdCs, SPI, clock, "/sd", 5, false)) {
            sdClockHz = clock;
            break;
        }
        SD.end();
    }
    if (!sdClockHz) {
        showInfo("Cannot mount microSD. Check the card is seated and formatted as FAT32.");
        return;
    }
    sdCapacityMiB = SD.cardSize() / (1024 * 1024);
    Serial0.printf("microSD mounted: %llu MiB at %lu Hz\n",
                   (unsigned long long)sdCapacityMiB, (unsigned long)sdClockHz);
    if (!collectTracks()) {
        tracks.clear();
        showInfo("microSD mounted, but the root directory cannot be read.");
        return;
    }
    std::sort(tracks.begin(), tracks.end(), [](const String &a, const String &b) {
        return a.compareTo(b) < 0;
    });
    if (tracks.empty()) {
        showInfo("microSD mounted. No MP3, WAV or FLAC files found.");
        return;
    }
    Serial0.printf("Found %u audio files\n", (unsigned)tracks.size());

    size_t optionsSize = 0;
    for (const String &path : tracks) optionsSize += strlen(fileName(path)) + 1;
    String options;
    if (!options.reserve(optionsSize)) {
        tracks.clear();
        showInfo("Cannot allocate playlist");
        return;
    }
    for (const String &path : tracks) {
        if (options.length()) options += '\n';
        String name(fileName(path));
        name.replace('\n', ' ');
        name.replace('\r', ' ');
        options += name;
    }
    lv_roller_set_options(ui_RollerPlayList, options.c_str(), LV_ROLLER_MODE_NORMAL);
    showInfo("Select a track or press Play");
}

static void createInterface() {
    ui_init();
    lv_obj_add_flag(ui_RollerLyrics, LV_OBJ_FLAG_HIDDEN);
    infoLabel = lv_label_create(ui_Panel2);
    lv_obj_set_width(infoLabel, 474);
    lv_obj_align(infoLabel, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_label_set_long_mode(infoLabel, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_font(infoLabel, &ui_font_NotoSansCJKhk, 0);
    lv_obj_set_style_text_color(infoLabel, lv_color_hex(0xb7b7c5), 0);

    lv_obj_clear_flag(ui_RollerPlayList, LV_OBJ_FLAG_SCROLL_MOMENTUM);
    lv_obj_add_event_cb(ui_RollerPlayList, chooseTrack, LV_EVENT_VALUE_CHANGED, nullptr);
    lv_obj_add_event_cb(ui_ButtonPrev, changeTrack, LV_EVENT_CLICKED, reinterpret_cast<void *>(-1));
    lv_obj_add_event_cb(ui_ButtonPlay, resumePlayback, LV_EVENT_CLICKED, nullptr);
    lv_obj_add_event_cb(ui_ButtonPause, pausePlayback, LV_EVENT_CLICKED, nullptr);
    lv_obj_add_event_cb(ui_ButtonStop, stopPlayback, LV_EVENT_CLICKED, nullptr);
    lv_obj_add_event_cb(ui_ButtonNext, changeTrack, LV_EVENT_CLICKED, reinterpret_cast<void *>(1));

    lv_slider_set_range(ui_ScaleVolume, 0, VolumeSteps);
    lv_slider_set_value(ui_ScaleVolume, InitialVolume, LV_ANIM_OFF);
    lv_obj_add_event_cb(ui_ScaleVolume, changeVolume, LV_EVENT_VALUE_CHANGED, nullptr);
    lv_slider_set_range(ui_ScaleProgress, 0, ProgressSteps);
    lv_obj_set_ext_click_area(ui_ScaleProgress, 6);
    lv_obj_add_event_cb(ui_ScaleProgress, seekPlayback, LV_EVENT_RELEASED, nullptr);

    lv_obj_t *reload = lv_btn_create(ui_Screen1);
    lv_obj_remove_style_all(reload);
    lv_obj_set_pos(reload, 244, 86);
    lv_obj_set_size(reload, 27, 25);
    lv_obj_add_event_cb(reload, reloadCard, LV_EVENT_CLICKED, nullptr);
}

static void printStatus() {
    Serial0.printf("startup=%s touch=0x%02x heap=%lu psram=%lu\n", startupStage,
                   CrowPanel::touchAddress, (unsigned long)ESP.getFreeHeap(),
                   (unsigned long)ESP.getFreePsram());
    Serial0.printf("sd=%s clock_hz=%lu capacity_mib=%llu tracks=%u\n",
                   sdClockHz ? "mounted" : "unmounted", (unsigned long)sdClockHz,
                   (unsigned long long)sdCapacityMiB, (unsigned)tracks.size());
    if (!ready) return;
    Serial0.printf("audio=%s track=%d volume=%ld time=%lu/%lu s\n",
                   paused ? "paused" : (playing ? "playing" : "stopped"),
                   selected + 1, (long)lv_slider_get_value(ui_ScaleVolume),
                   playing ? (unsigned long)audio->getAudioCurrentTime() : 0UL,
                   playing ? (unsigned long)audio->getAudioFileDuration() : 0UL);
}

static void runSerialCommand(const char *line) {
    if (!strcmp(line, "help")) {
        Serial0.println("help | status | sd scan | list | play [number] | pause | stop | next | prev | vol [0-31]");
        return;
    }
    if (!strcmp(line, "status")) {
        printStatus();
        return;
    }
    if (!ready) {
        Serial0.println("ERR startup incomplete; run status");
        return;
    }

    if (!strcmp(line, "sd scan")) {
        reloadCard(nullptr);
        printStatus();
    } else if (!strcmp(line, "list")) {
        Serial0.printf("%u tracks\n", (unsigned)tracks.size());
        for (size_t index = 0; index < tracks.size(); ++index) {
            Serial0.printf("%u %s\n", (unsigned)index + 1, tracks[index].c_str());
        }
    } else if (!strcmp(line, "vol")) {
        Serial0.printf("volume=%ld\n", (long)lv_slider_get_value(ui_ScaleVolume));
    } else if (!strncmp(line, "vol ", 4) || !strncmp(line, "play ", 5)) {
        const bool volumeCommand = line[0] == 'v';
        const char *argument = line + (volumeCommand ? 4 : 5);
        char *end;
        const long value = strtol(argument, &end, 10);
        if (end == argument || *end ||
            (volumeCommand ? (value < 0 || value > VolumeSteps) :
                             (value < 1 || value > static_cast<long>(tracks.size())))) {
            Serial0.println(volumeCommand ? "ERR use vol 0-31" : "ERR use a track number from list");
            return;
        }
        if (volumeCommand) {
            lv_slider_set_value(ui_ScaleVolume, value, LV_ANIM_OFF);
            changeVolume(nullptr);
        } else {
            playTrack(value - 1);
        }
        printStatus();
    } else if (!strcmp(line, "play") || !strcmp(line, "next") || !strcmp(line, "prev")) {
        if (tracks.empty()) {
            Serial0.println("ERR no tracks; run sd scan");
            return;
        }
        if (!strcmp(line, "play")) resumePlayback(nullptr);
        else stepTrack(line[0] == 'n' ? 1 : -1);
        printStatus();
    } else if (!strcmp(line, "pause")) {
        pausePlayback(nullptr);
        printStatus();
    } else if (!strcmp(line, "stop")) {
        stopPlayback(nullptr);
        printStatus();
    } else {
        Serial0.println("ERR unknown command; run help");
    }
}

static void pollSerial() {
    static char line[64];
    static size_t length;
    static bool overflow;
    for (size_t budget = 64; budget && Serial0.available(); --budget) {
        const char character = Serial0.read();
        if (character == '\r' || character == '\n') {
            if (overflow) {
                Serial0.println("ERR command too long");
            } else if (length) {
                line[length] = '\0';
                runSerialCommand(line);
            }
            length = 0;
            overflow = false;
        } else if (character == '\b' || character == 127) {
            if (length && !overflow) --length;
        } else if (character >= ' ' && character <= '~') {
            if (length < sizeof(line) - 1) line[length++] = character;
            else overflow = true;
        }
    }
}

void setup() {
    Serial0.begin(115200);
    Serial0.println("CrowPanel Winamp starting. Type help for commands.");
    if (!CrowPanel::begin()) return;
    startupStage = "skin";
    if (!winamp_load_background()) {
        Serial0.println("Cannot load the Winamp skin background");
        return;
    }
    startupStage = "audio";
    static Audio player;
    audio = &player;
    audio->setPinout(CrowPanel::AudioClock, CrowPanel::AudioWordSelect, CrowPanel::AudioData);
    audio->setVolumeSteps(VolumeSteps);
    audio->setVolume(InitialVolume);
    SPI.begin(CrowPanel::SdClock, CrowPanel::SdMiso, CrowPanel::SdMosi, CrowPanel::SdCs);
    startupStage = "sd";
    createInterface();
    reloadCard(nullptr);
    lv_refr_now(nullptr);
    digitalWrite(CrowPanel::Backlight, HIGH);
    ready = true;
    startupStage = "ready";
    printStatus();
}

void loop() {
    pollSerial();
    if (!ready) {
        delay(100);
        return;
    }
#if !LV_TICK_CUSTOM
    static uint32_t lastTick = millis();
    const uint32_t now = millis();
    lv_tick_inc(now - lastTick);
    lastTick = now;
#endif

    audio->loop();
    if (playing && !paused && !audio->isRunning()) {
        if (selected + 1 < static_cast<int>(tracks.size())) {
            playTrack(selected + 1);
        } else {
            stopPlayback(nullptr);
            showInfo("End of playlist");
        }
    }

    static uint32_t lastUpdate;
    if (millis() - lastUpdate >= 250) {
        updateProgress();
        lastUpdate = millis();
    }
    lv_timer_handler();
    delay(1);
}
