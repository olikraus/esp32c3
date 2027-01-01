#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "esp_rom_sys.h"
#include "u8g2.h"

static const char *TAG = "hello_oled";

#define I2C_MASTER_SDA_IO 5
#define I2C_MASTER_SCL_IO 6
#define I2C_MASTER_NUM I2C_NUM_0
#define I2C_MASTER_FREQ_HZ 400000
#define OLED_I2C_ADDRESS 0x3C

static i2c_master_bus_handle_t bus_handle = NULL;
static i2c_master_dev_handle_t dev_handle = NULL;

static uint8_t u8x8_byte_esp32_hw_i2c(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
    static uint8_t buffer[64];
    static uint8_t buf_idx = 0;

    switch(msg) {
        case U8X8_MSG_BYTE_INIT:
            break;
        case U8X8_MSG_BYTE_START_TRANSFER:
            buf_idx = 0;
            break;
        case U8X8_MSG_BYTE_SEND:
            {
                uint8_t *data = (uint8_t *)arg_ptr;
                for (int i = 0; i < arg_int; i++) {
                    if (buf_idx < sizeof(buffer)) {
                        buffer[buf_idx++] = data[i];
                    }
                }
            }
            break;
        case U8X8_MSG_BYTE_END_TRANSFER:
            if (buf_idx > 0) {
                esp_err_t err = i2c_master_transmit(dev_handle, buffer, buf_idx, pdMS_TO_TICKS(1000));
                if (err != ESP_OK) {
                    ESP_LOGE(TAG, "I2C transmit failed: %d", err);
                    return 0;
                }
            }
            break;
        case U8X8_MSG_BYTE_SET_DC:
            break;
        default:
            return 0;
    }
    return 1;
}

static uint8_t u8x8_gpio_and_delay_esp32(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
    switch(msg) {
        case U8X8_MSG_DELAY_MILLI:
            vTaskDelay(pdMS_TO_TICKS(arg_int));
            break;
        case U8X8_MSG_DELAY_10MICRO:
            esp_rom_delay_us(10);
            break;
        case U8X8_MSG_DELAY_100NANO:
            break;
        default:
            return 1;
    }
    return 1;
}

void app_main(void)
{
    ESP_LOGI(TAG, "Initializing I2C...");
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_MASTER_NUM,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus_handle));

    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = OLED_I2C_ADDRESS,
        .scl_speed_hz = I2C_MASTER_FREQ_HZ,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_config, &dev_handle));

    ESP_LOGI(TAG, "Initializing U8g2 for SH1106 I2C 72x40...");
    u8g2_t u8g2;
    u8g2_Setup_sh1106_i2c_72x40_wise_f(&u8g2, U8G2_R0, u8x8_byte_esp32_hw_i2c, u8x8_gpio_and_delay_esp32);
    u8g2_InitDisplay(&u8g2);
    u8g2_SetPowerSave(&u8g2, 0);

    ESP_LOGI(TAG, "Drawing 'Hello World'...");
    u8g2_ClearBuffer(&u8g2);
    u8g2_SetFont(&u8g2, u8g2_font_6x10_tf);
    u8g2_DrawStr(&u8g2, 2, 20, "Hello World!");
    u8g2_SendBuffer(&u8g2);

    ESP_LOGI(TAG, "Hello World displayed successfully on 72x40 SH1106 OLED!");

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
