/**
 * relay_control.h
 * 继电器控制头文件 - RK2206智慧教室监控系统
 * GPIO0: 空调继电器（高电平触发）
 * GPIO1: 灯光继电器
 */

#ifndef RELAY_CONTROL_H
#define RELAY_CONTROL_H

#include <stdint.h>

// GPIO引脚定义
#define RELAY_AC_GPIO       0   // 空调继电器
#define RELAY_LIGHT_GPIO    1   // 灯光继电器

// 继电器状态枚举
typedef enum {
    RELAY_STATE_OFF = 0,
    RELAY_STATE_ON = 1
} relay_state_t;

/**
 * @brief 初始化继电器控制
 * @return 0表示成功，负数表示错误码
 */
int relay_control_init(void);

/**
 * @brief 设置空调继电器状态
 * @param state 状态：RELAY_STATE_ON 或 RELAY_STATE_OFF
 * @return 0表示成功，负数表示错误码
 */
int relay_control_set_ac(relay_state_t state);

/**
 * @brief 设置灯光继电器状态
 * @param state 状态：RELAY_STATE_ON 或 RELAY_STATE_OFF
 * @return 0表示成功，负数表示错误码
 */
int relay_control_set_light(relay_state_t state);

/**
 * @brief 获取空调继电器状态
 * @return RELAY_STATE_ON 或 RELAY_STATE_OFF
 */
relay_state_t relay_control_get_ac(void);

/**
 * @brief 获取灯光继电器状态
 * @return RELAY_STATE_ON 或 RELAY_STATE_OFF
 */
relay_state_t relay_control_get_light(void);

/**
 * @brief 设置指定继电器状态
 * @param gpio GPIO编号
 * @param state 状态
 * @return 0表示成功，负数表示错误码
 */
int relay_control_set(int gpio, relay_state_t state);

/**
 * @brief 获取指定继电器状态
 * @param gpio GPIO编号
 * @return RELAY_STATE_ON 或 RELAY_STATE_OFF
 */
relay_state_t relay_control_get(int gpio);

/**
 * @brief 关闭所有继电器（安全模式）
 * @return 0表示成功，负数表示错误码
 */
int relay_control_all_off(void);

/**
 * @brief 释放继电器控制资源
 */
void relay_control_cleanup(void);

#endif // RELAY_CONTROL_H
