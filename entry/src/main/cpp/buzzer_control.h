/**
 * buzzer_control.h
 * 蜂鸣器控制头文件 - RK2206智慧教室监控系统
 * GPIO9 PWM控制蜂鸣器
 */

#ifndef BUZZER_CONTROL_H
#define BUZZER_CONTROL_H

#include <stdint.h>
#include <stdbool.h>

// 蜂鸣器GPIO引脚
#define BUZZER_GPIO         9

// 蜂鸣器频率配置（Hz）
#define BUZZER_FREQ_NORMAL  1000    // 正常频率1kHz
#define BUZZER_FREQ_HIGH    2000    // 高频2kHz
#define BUZZER_FREQ_LOW     500     // 低频500Hz

// 蜂鸣器模式
typedef enum {
    BUZZER_MODE_OFF = 0,        // 关闭
    BUZZER_MODE_ON,             // 持续开启
    BUZZER_MODE_SINGLE,         // 单次鸣响
    BUZZER_MODE_DOUBLE,         // 双次鸣响
    BUZZER_MODE_CONTINUOUS,     // 连续鸣响
    BUZZER_MODE_ALARM           // 报警模式
} buzzer_mode_t;

/**
 * @brief 初始化蜂鸣器控制
 * @return 0表示成功，负数表示错误码
 */
int buzzer_control_init(void);

/**
 * @brief 设置蜂鸣器频率
 * @param frequency 频率（Hz）
 * @return 0表示成功
 */
int buzzer_control_set_frequency(uint32_t frequency);

/**
 * @brief 设置蜂鸣器占空比
 * @param duty_cycle 占空比 (0-100)
 * @return 0表示成功
 */
int buzzer_control_set_duty_cycle(uint8_t duty_cycle);

/**
 * @brief 开启蜂鸣器
 * @return 0表示成功
 */
int buzzer_control_on(void);

/**
 * @brief 关闭蜂鸣器
 * @return 0表示成功
 */
int buzzer_control_off(void);

/**
 * @brief 单次鸣响（短促）
 * @param duration 持续时间（毫秒）
 * @return 0表示成功
 */
int buzzer_control_single_buzz(uint32_t duration);

/**
 * @brief 双次鸣响
 * @param duration 单次持续时间（毫秒）
 * @param interval 间隔时间（毫秒）
 * @return 0表示成功
 */
int buzzer_control_double_buzz(uint32_t duration, uint32_t interval);

/**
 * @brief 连续鸣响（报警模式）
 * @param duration 持续时间（毫秒）
 * @param interval 间隔时间（毫秒）
 * @return 0表示成功
 */
int buzzer_control_continuous_buzz(uint32_t duration, uint32_t interval);

/**
 * @brief 报警3秒
 * @return 0表示成功
 */
int buzzer_control_alarm_3s(void);

/**
 * @brief 设置蜂鸣器模式
 * @param mode 模式
 * @return 0表示成功
 */
int buzzer_control_set_mode(buzzer_mode_t mode);

/**
 * @brief 获取蜂鸣器状态
 * @return true表示开启，false表示关闭
 */
bool buzzer_control_is_on(void);

/**
 * @brief 释放蜂鸣器资源
 */
void buzzer_control_cleanup(void);

#endif // BUZZER_CONTROL_H
