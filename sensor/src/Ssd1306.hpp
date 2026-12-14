#pragma once
// Minimal SSD1306 (128x64, I2C) driver using the ESP-IDF legacy I2C driver.
// Self-contained on purpose: no third-party display library is needed.
#include <cstdint>
#include <cstring>
#include "freertos/FreeRTOS.h"
#include "driver/i2c.h"
#include "driver/gpio.h"
#include "Font5x8.hpp"

class Ssd1306
{
public:
    static constexpr int WIDTH = 128;
    static constexpr int HEIGHT = 64;
    static constexpr int PAGES = HEIGHT / 8;

    // Sets up the I2C bus and the display. Returns ESP_OK on success.
    esp_err_t init(i2c_port_t port, gpio_num_t sda, gpio_num_t scl,
                   uint8_t addr = 0x3C, uint32_t freq_hz = 400000)
    {
        m_port = port;
        m_addr = addr;

        i2c_config_t conf = {};
        conf.mode = I2C_MODE_MASTER;
        conf.sda_io_num = sda;
        conf.scl_io_num = scl;
        conf.sda_pullup_en = GPIO_PULLUP_ENABLE;
        conf.scl_pullup_en = GPIO_PULLUP_ENABLE;
        conf.master.clk_speed = freq_hz;
        esp_err_t err = i2c_param_config(port, &conf);
        if (err != ESP_OK)
        {
            return err;
        }
        err = i2c_driver_install(port, I2C_MODE_MASTER, 0, 0, 0);
        if (err != ESP_OK)
        {
            return err;
        }

        static const uint8_t init_seq[][2] = {
            {0xAE, 0xFF}, // display off
            {0xD5, 0x80}, // clock divide
            {0xA8, 0x3F}, // multiplex 64
            {0xD3, 0x00}, // display offset
            {0x40, 0xFF}, // start line 0
            {0x8D, 0x14}, // charge pump on
            {0x20, 0x02}, // page addressing mode
            {0xA1, 0xFF}, // segment remap
            {0xC8, 0xFF}, // COM scan direction
            {0xDA, 0x12}, // COM pins
            {0x81, 0xCF}, // contrast
            {0xD9, 0xF1}, // pre-charge
            {0xDB, 0x40}, // VCOMH
            {0xA4, 0xFF}, // follow RAM
            {0xA6, 0xFF}, // normal (not inverted)
            {0xAF, 0xFF}, // display on
        };
        for (const auto &c : init_seq)
        {
            err = (c[1] == 0xFF) ? command(c[0]) : command(c[0], c[1]);
            if (err != ESP_OK)
            {
                return err;
            }
        }
        clear();
        return flush();
    }

    void clear() { memset(m_fb, 0, sizeof(m_fb)); }

    void setPixel(int x, int y, bool on = true)
    {
        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        {
            return;
        }
        uint8_t mask = 1u << (y & 7);
        if (on)
        {
            m_fb[(y >> 3) * WIDTH + x] |= mask;
        }
        else
        {
            m_fb[(y >> 3) * WIDTH + x] &= ~mask;
        }
    }

    // Draws one 5x8 character; each font pixel becomes a scale x scale block.
    // Returns the horizontal advance in pixels.
    int drawChar(int x, int y, char ch, int scale = 1)
    {
        if (ch < 32 || ch > 126)
        {
            ch = '?';
        }
        const uint8_t *glyph = FONT5X8[ch - 32];
        for (int col = 0; col < 5; col++)
        {
            for (int row = 0; row < 8; row++)
            {
                if ((glyph[col] >> row) & 1)
                {
                    for (int dx = 0; dx < scale; dx++)
                    {
                        for (int dy = 0; dy < scale; dy++)
                        {
                            setPixel(x + col * scale + dx, y + row * scale + dy);
                        }
                    }
                }
            }
        }
        return 6 * scale;
    }

    void drawText(int x, int y, const char *text, int scale = 1)
    {
        while (*text)
        {
            x += drawChar(x, y, *text++, scale);
        }
    }

    // Sends the frame buffer to the display.
    esp_err_t flush()
    {
        uint8_t buf[WIDTH + 1];
        buf[0] = 0x40; // data
        for (int page = 0; page < PAGES; page++)
        {
            esp_err_t err = command(0xB0 | page);
            if (err == ESP_OK) err = command(0x00); // column low
            if (err == ESP_OK) err = command(0x10); // column high
            if (err != ESP_OK)
            {
                return err;
            }
            memcpy(buf + 1, &m_fb[page * WIDTH], WIDTH);
            err = i2c_master_write_to_device(m_port, m_addr, buf, sizeof(buf),
                                             pdMS_TO_TICKS(100));
            if (err != ESP_OK)
            {
                return err;
            }
        }
        return ESP_OK;
    }

private:
    i2c_port_t m_port = I2C_NUM_1;
    uint8_t m_addr = 0x3C;
    uint8_t m_fb[WIDTH * PAGES] = {0};

    esp_err_t command(uint8_t c)
    {
        uint8_t buf[2] = {0x00, c};
        return i2c_master_write_to_device(m_port, m_addr, buf, 2,
                                          pdMS_TO_TICKS(100));
    }

    esp_err_t command(uint8_t c, uint8_t arg)
    {
        uint8_t buf[3] = {0x00, c, arg};
        return i2c_master_write_to_device(m_port, m_addr, buf, 3,
                                          pdMS_TO_TICKS(100));
    }
};
