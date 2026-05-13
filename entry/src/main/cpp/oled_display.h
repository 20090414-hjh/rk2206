/**
 * oled_display.h
 * OLED显示头文件 - RK2206智慧教室监控系统
 * I2C驱动SSD1306 OLED
 * GPIO7=SCL, GPIO8=SDA
 */

#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

#include <stdint.h>
#include <stdbool.h>

// OLED配置
#define OLED_I2C_ADDR       0x3C        // SSD1306 I2C地址
#define OLED_WIDTH          128         // 屏幕宽度
#define OLED_HEIGHT         64          // 屏幕高度
#define OLED_PAGE_SIZE      8           // 页面大小

// 字体大小枚举
typedef enum {
    FONT_SIZE_8 = 8,
    FONT_SIZE_12 = 12,
    FONT_SIZE_16 = 16,
    FONT_SIZE_20 = 20,
    FONT_SIZE_24 = 24
} font_size_t;

// 显示内容结构
typedef struct {
    int person_count;       // 人数
    float temperature;      // 温度
    float humidity;         // 湿度
    bool ac_on;             // 空调状态
    bool light_on;          // 灯光状态
    bool phone_detected;    // 手机检测状态
    bool alarm_active;      // 报警状态
} display_content_t;

/**
 * @brief 初始化OLED显示
 * @return 0表示成功，负数表示错误码
 */
int oled_display_init(void);

/**
 * @brief 清空屏幕
 */
void oled_display_clear(void);

/**
 * @brief 刷新屏幕
 */
void oled_display_refresh(void);

/**
 * @brief 显示文本
 * @param x x坐标
 * @param y y坐标
 * @param text 文本内容
 * @param size 字体大小
 * @return 0表示成功
 */
int oled_display_text(int x, int y, const char* text, font_size_t size);

/**
 * @brief 显示数字
 * @param x x坐标
 * @param y y坐标
 * @param number 数字
 * @param size 字体大小
 * @return 0表示成功
 */
int oled_display_number(int x, int y, int number, font_size_t size);

/**
 * @brief 显示浮点数
 * @param x x坐标
 * @param y y坐标
 * @param number 浮点数
 * @param precision 小数位数
 * @param size 字体大小
 * @return 0表示成功
 */
int oled_display_float(int x, int y, float number, int precision, font_size_t size);

/**
 * @brief 绘制矩形框
 * @param x x坐标
 * @param y y坐标
 * @param width 宽度
 * @param height 高度
 * @param filled 是否填充
 * @return 0表示成功
 */
int oled_display_rect(int x, int y, int width, int height, bool filled);

/**
 * @brief 绘制圆形
 * @param x 圆心x坐标
 * @param y 圆心y坐标
 * @param radius 半径
 * @param filled 是否填充
 * @return 0表示成功
 */
int oled_display_circle(int x, int y, int radius, bool filled);

/**
 * @brief 显示完整信息
 * @param content 显示内容结构
 * @return 0表示成功
 */
int oled_display_update(const display_content_t* content);

/**
 * @brief 设置显示亮度
 * @param brightness 亮度值 (0-255)
 * @return 0表示成功
 */
int oled_display_set_brightness(uint8_t brightness);

/**
 * @brief 设置显示反转模式
 * @param inverted true为反显，false为正常显示
 * @return 0表示成功
 */
int oled_display_set_invert(bool inverted);

/**
 * @brief 释放OLED资源
 */
void oled_display_cleanup(void);

/**
 * @brief 显示欢迎画面
 */
void oled_display_welcome(void);

#endif // OLED_DISPLAY_H
