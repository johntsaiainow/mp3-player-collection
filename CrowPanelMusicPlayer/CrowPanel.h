#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <esp_heap_caps.h>
#include <esp_lcd_panel_ops.h>
#include <esp_lcd_panel_rgb.h>
#include <lvgl.h>

namespace CrowPanel {
constexpr int Width = 800;
constexpr int Height = 480;
constexpr int Backlight = 2;
constexpr int SdCs = 10, SdMosi = 11, SdClock = 12, SdMiso = 13;
constexpr int AudioClock = 42, AudioWordSelect = 18, AudioData = 17;

static esp_lcd_panel_handle_t panel;
static uint8_t touchAddress;
static lv_point_t lastTouch;
static bool touchPressed;
static lv_disp_draw_buf_t drawBuffer;
static lv_disp_drv_t displayDriver;
static lv_indev_drv_t touchDriver;

static bool writeRegister(uint8_t address, uint16_t reg, uint8_t value, bool wide) {
    Wire.beginTransmission(address);
    if (wide) Wire.write(static_cast<uint8_t>(reg >> 8));
    Wire.write(static_cast<uint8_t>(reg));
    Wire.write(value);
    return Wire.endTransmission() == 0;
}

static bool readTouchRegister(uint16_t reg, uint8_t *bytes, size_t count) {
    Wire.beginTransmission(touchAddress);
    Wire.write(static_cast<uint8_t>(reg >> 8));
    Wire.write(static_cast<uint8_t>(reg));
    if (Wire.endTransmission(false) != 0 || Wire.requestFrom(touchAddress, count) != count) {
        return false;
    }
    for (size_t i = 0; i < count; ++i) bytes[i] = Wire.read();
    return true;
}

static void beginTouch() {
    Wire.begin(19, 20, 400000);
    constexpr uint8_t expander = 0x18;
    // V3.0 sets the GT911 address through PCA9557. Older boards skip this sequence.
    if (writeRegister(expander, 1, 0x00, false)) {
        writeRegister(expander, 3, 0x00, false);
        delay(20);
        writeRegister(expander, 1, 0x01, false);
        delay(100);
        writeRegister(expander, 3, 0xff, false);
    }
    for (uint8_t address : {0x5d, 0x14}) {
        touchAddress = address;
        uint8_t product[3];
        if (readTouchRegister(0x8140, product, sizeof(product)) &&
            memcmp(product, "911", sizeof(product)) == 0) {
            Serial0.printf("GT911 found at 0x%02x\n", address);
            return;
        }
    }
    touchAddress = 0;
    Serial0.println("GT911 not detected");
}

static void readTouch(lv_indev_drv_t *, lv_indev_data_t *data) {
    uint8_t status;
    if (readTouchRegister(0x814e, &status, 1) && (status & 0x80)) {
        const uint8_t count = status & 0x0f;
        uint8_t point[5];
        touchPressed = count > 0 && count <= 5 && readTouchRegister(0x814f, point, sizeof(point));
        if (touchPressed) {
            // Raw GT911 coordinates correspond to the panel's landscape axes.
            lastTouch.x = constrain(point[1] | (point[2] << 8), 0, Width - 1);
            lastTouch.y = constrain(point[3] | (point[4] << 8), 0, Height - 1);
        }
        writeRegister(touchAddress, 0x814e, 0, true);
    }
    data->point = lastTouch;
    data->state = touchPressed ? LV_INDEV_STATE_PR : LV_INDEV_STATE_REL;
}

static void flush(lv_disp_drv_t *display, const lv_area_t *area, lv_color_t *pixels) {
    esp_lcd_panel_draw_bitmap(panel, area->x1, area->y1, area->x2 + 1, area->y2 + 1, pixels);
    lv_disp_flush_ready(display);
}

static bool begin() {
    pinMode(Backlight, OUTPUT);
    digitalWrite(Backlight, LOW);
    if (!psramFound()) {
        Serial0.println("Enable OPI PSRAM in Arduino Tools.");
        return false;
    }

    beginTouch();
    esp_lcd_rgb_panel_config_t config = {};
    config.clk_src = LCD_CLK_SRC_DEFAULT;
    config.data_width = 16;
    config.num_fbs = 1;
    config.bounce_buffer_size_px = Width * 10;
    config.hsync_gpio_num = 39;
    config.vsync_gpio_num = 40;
    config.de_gpio_num = 41;
    config.pclk_gpio_num = 0;
    config.disp_gpio_num = -1;
    const int pins[] = {15, 7, 6, 5, 4, 9, 46, 3, 8, 16, 1, 14, 21, 47, 48, 45};
    memcpy(config.data_gpio_nums, pins, sizeof(pins));
    config.flags.fb_in_psram = true;
    config.timings.pclk_hz = 15000000;
    config.timings.h_res = Width;
    config.timings.v_res = Height;
    config.timings.hsync_front_porch = 40;
    config.timings.hsync_pulse_width = 48;
    config.timings.hsync_back_porch = 40;
    config.timings.vsync_front_porch = 1;
    config.timings.vsync_pulse_width = 31;
    config.timings.vsync_back_porch = 13;
    config.timings.flags.pclk_active_neg = true;

    esp_err_t result = esp_lcd_new_rgb_panel(&config, &panel);
    if (result == ESP_OK) result = esp_lcd_panel_reset(panel);
    if (result == ESP_OK) result = esp_lcd_panel_init(panel);
    if (result != ESP_OK) {
        Serial0.printf("RGB panel initialization failed: %s\n", esp_err_to_name(result));
        return false;
    }

    constexpr size_t pixelCount = Width * 32;
    auto *pixels = static_cast<lv_color_t *>(
        heap_caps_malloc(pixelCount * sizeof(lv_color_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
    if (!pixels) {
        Serial0.println("Cannot allocate LVGL buffer");
        return false;
    }
    lv_init();
    lv_disp_draw_buf_init(&drawBuffer, pixels, nullptr, pixelCount);
    lv_disp_drv_init(&displayDriver);
    displayDriver.hor_res = Width;
    displayDriver.ver_res = Height;
    displayDriver.draw_buf = &drawBuffer;
    displayDriver.flush_cb = flush;
    lv_disp_drv_register(&displayDriver);
    if (touchAddress) {
        lv_indev_drv_init(&touchDriver);
        touchDriver.type = LV_INDEV_TYPE_POINTER;
        touchDriver.read_cb = readTouch;
        lv_indev_drv_register(&touchDriver);
    }
    return true;
}
}
