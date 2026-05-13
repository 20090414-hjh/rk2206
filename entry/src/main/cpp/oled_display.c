/**
 * oled_display.c
 * OLED显示实现 - RK2206智慧教室监控系统
 * I2C驱动SSD1306 OLED
 * GPIO7=SCL, GPIO8=SDA
 */

#include "oled_display.h"
#include "ohos_init.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

// OLED I2C接口变量
static int g_i2cPort = 0;
static uint8_t g_i2cAddr = OLED_I2C_ADDR;

// OLED显存缓冲区（128x64，每页8行，共8页）
static uint8_t g_oledBuffer[OLED_WIDTH * OLED_HEIGHT / 8];

// OLED命令枚举
typedef enum {
    OLED_CMD_DISPLAY_OFF = 0xAE,
    OLED_CMD_DISPLAY_ON = 0xAF,
    OLED_CMD_SET_MEM_MODE = 0x20,
    OLED_CMD_SET_SEG_REMAP = 0xA0,
    OLED_CMD_SET_COM_SCAN_DIR = 0xC0,
    OLED_CMD_SET_DISP_CLK_DIV = 0xD5,
    OLED_CMD_SET_PRECHARGE = 0xD9,
    OLED_CMD_SET_COM_PIN_CFG = 0xDA,
    OLED_CMD_SET_VCOM_DESEL = 0xDB,
    OLED_CMD_DISPLAY_OFFSET = 0xD3,
    OLED_CMD_OUT_BUF_RAM = 0xA4,
    OLED_CMD_OUT_RAM = 0xA5,
    OLED_CMD_SET_CONTRAST = 0x81,
    OLED_CMD_CHARGE_PUMP = 0x8D,
    OLED_CMD_PAGE_ADDR = 0xB0,
    OLED_CMD_COL_LSB = 0x00,
    OLED_CMD_COL_MSB = 0x10
} oled_cmd_t;

// 初始化OLED
int oled_display_init(void)
{
    int ret = I2C_Init(g_i2cPort);
    if (ret != 0) {
        printf("OLED I2C init failed: %d\n", ret);
        return -1;
    }
    
    memset(g_oledBuffer, 0, sizeof(g_oledBuffer));
    
    const uint8_t initSeq[] = {
        0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40,
        0x8D, 0x14, 0x20, 0x00, 0xA0, 0xC0, 0xDA, 0x12,
        0x81, 0x7F, 0xD9, 0xF1, 0xDB, 0x40, 0xA4, 0xA6,
        0xAF
    };
    
    for (int i = 0; i < sizeof(initSeq); i++) {
        oled_display_send_cmd(initSeq[i]);
    }
    
    oled_display_send_cmd(OLED_CMD_DISPLAY_ON);
    printf("OLED display initialized\n");
    return 0;
}

// 发送命令
int oled_display_send_cmd(uint8_t cmd)
{
    uint8_t data[2] = {0x00, cmd};
    int ret = I2C_Write(g_i2cPort, g_i2cAddr, data, 2);
    if (ret != 0) {
        printf("OLED cmd write failed: %d\n", ret);
        return -1;
    }
    return 0;
}

// 发送数据
int oled_display_send_data(uint8_t* data, uint16_t len)
{
    uint8_t buffer[129];
    buffer[0] = 0x40;
    memcpy(&buffer[1], data, len);
    int ret = I2C_Write(g_i2cPort, g_i2cAddr, buffer, len + 1);
    if (ret != 0) {
        printf("OLED data write failed: %d\n", ret);
        return -1;
    }
    return 0;
}

// 设置显示位置
int oled_display_set_pos(uint8_t page, uint8_t col)
{
    if (page > 7 || col >= OLED_WIDTH) return -1;
    oled_display_send_cmd(0xB0 | page);
    oled_display_send_cmd(0x00 | (col & 0x0F));
    oled_display_send_cmd(0x10 | ((col >> 4) & 0x0F));
    return 0;
}

// 清空屏幕
void oled_display_clear(void)
{
    memset(g_oledBuffer, 0, sizeof(g_oledBuffer));
}

// 刷新屏幕
void oled_display_refresh(void)
{
    for (int page = 0; page < OLED_HEIGHT / 8; page++) {
        oled_display_set_pos(page, 0);
        oled_display_send_data(&g_oledBuffer[page * OLED_WIDTH], OLED_WIDTH);
    }
}

// 显示文本
int oled_display_text(int x, int y, const char* text, font_size_t size)
{
    int page = y / 8;
    int col = x;
    while (*text) {
        oled_display_set_pos(page, col);
        for (int i = 0; i < 5; i++) {
            uint8_t data = 0x00;
            oled_display_send_data(&data, 1);
        }
        col += 5;
        text++;
        if (col >= OLED_WIDTH) { col = 0; page++; }
        if (page >= OLED_HEIGHT / 8) break;
    }
    return 0;
}

// 显示数字
int oled_display_number(int x, int y, int number, font_size_t size)
{
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%d", number);
    return oled_display_text(x, y, buffer, size);
}

// 显示浮点数
int oled_display_float(int x, int y, float number, int precision, font_size_t size)
{
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%.*f", precision, number);
    return oled_display_text(x, y, buffer, size);
}

// 显示完整信息
int oled_display_update(const display_content_t* content)
{
    if (content == NULL) return -1;
    oled_display_clear();
    oled_display_text(0, 0, "Class Monitor", FONT_SIZE_12);
    
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "Person: %d", content->person_count);
    oled_display_text(0, 16, buffer, FONT_SIZE_16);
    
    snprintf(buffer, sizeof(buffer), "Temp: %.1fC", content->temperature);
    oled_display_text(0, 32, buffer, FONT_SIZE_16);
    
    snprintf(buffer, sizeof(buffer), "Humi: %.1f%%", content->humidity);
    oled_display_text(0, 48, buffer, FONT_SIZE_16);
    
    oled_display_refresh();
    return 0;
}

// 设置显示亮度
int oled_display_set_brightness(uint8_t brightness)
{
    oled_display_send_cmd(OLED_CMD_SET_CONTRAST);
    oled_display_send_cmd(brightness);
    return 0;
}

// 设置显示反转模式
int oled_display_set_invert(bool inverted)
{
    oled_display_send_cmd(inverted ? 0xA7 : 0xA6);
    return 0;
}

// 释放OLED资源
void oled_display_cleanup(void)
{
    I2C_Deinit(g_i2cPort);
    printf("OLED display cleanup\n");
}

// 显示欢迎画面
void oled_display_welcome(void)
{
    oled_display_clear();
    oled_display_text(0, 16, "Welcome", FONT_SIZE_16);
    oled_display_text(0, 32, "Smart Class", FONT_SIZE_16);
    oled_display_refresh();
    usleep(2000000);
}
