/**
 * relay_control.c
 * 继电器控制实现 - RK2206智慧教室监控系统
 * GPIO0: 空调继电器（高电平触发）
 * GPIO1: 灯光继电器
 */

#include "relay_control.h"
#include "ohos_init.h"
#include "hwdev_ctrl_if.h"
#include "hwdev_ctrl_gpio.h"
#include <stdio.h>

// 继电器状态变量
static relay_state_t g_acState = RELAY_STATE_OFF;
static relay_state_t g_lightState = RELAY_STATE_OFF;

// 初始化GPIO
static int relay_init_gpio(void)
{
    int ret;
    
    // 初始化GPIO子系统
    ret = GPIO_Init();
    if (ret != 0) {
        printf("Relay GPIO init failed: %d\n", ret);
        return -1;
    }
    
    // 设置GPIO0（空调）为输出模式
    ret = GPIO_SetDir(RELAY_AC_GPIO, GPIO_DIR_OUT);
    if (ret != 0) {
        printf("Relay AC GPIO direction set failed: %d\n", ret);
        return -1;
    }
    
    // 设置GPIO1（灯光）为输出模式
    ret = GPIO_SetDir(RELAY_LIGHT_GPIO, GPIO_DIR_OUT);
    if (ret != 0) {
        printf("Relay Light GPIO direction set failed: %d\n", ret);
        return -1;
    }
    
    // 初始化为关闭状态
    ret = GPIO_Write(RELAY_AC_GPIO, GPIO_VAL_LOW);
    if (ret != 0) {
        printf("Relay AC init failed: %d\n", ret);
        return -1;
    }
    
    ret = GPIO_Write(RELAY_LIGHT_GPIO, GPIO_VAL_LOW);
    if (ret != 0) {
        printf("Relay Light init failed: %d\n", ret);
        return -1;
    }
    
    return 0;
}

// 初始化继电器控制
int relay_control_init(void)
{
    int ret = relay_init_gpio();
    if (ret != 0) {
        return -1;
    }
    
    g_acState = RELAY_STATE_OFF;
    g_lightState = RELAY_STATE_OFF;
    
    printf("Relay control initialized\n");
    return 0;
}

// 设置空调继电器状态
int relay_control_set_ac(relay_state_t state)
{
    int ret;
    int level = (state == RELAY_STATE_ON) ? GPIO_VAL_HIGH : GPIO_VAL_LOW;
    
    ret = GPIO_Write(RELAY_AC_GPIO, level);
    if (ret != 0) {
        printf("Relay AC set failed: %d\n", ret);
        return -1;
    }
    
    g_acState = state;
    return 0;
}

// 设置灯光继电器状态
int relay_control_set_light(relay_state_t state)
{
    int ret;
    int level = (state == RELAY_STATE_ON) ? GPIO_VAL_HIGH : GPIO_VAL_LOW;
    
    ret = GPIO_Write(RELAY_LIGHT_GPIO, level);
    if (ret != 0) {
        printf("Relay Light set failed: %d\n", ret);
        return -1;
    }
    
    g_lightState = state;
    return 0;
}

// 获取空调继电器状态
relay_state_t relay_control_get_ac(void)
{
    return g_acState;
}

// 获取灯光继电器状态
relay_state_t relay_control_get_light(void)
{
    return g_lightState;
}

// 设置指定继电器状态
int relay_control_set(int gpio, relay_state_t state)
{
    int ret;
    int level = (state == RELAY_STATE_ON) ? GPIO_VAL_HIGH : GPIO_VAL_LOW;
    
    ret = GPIO_Write(gpio, level);
    if (ret != 0) {
        printf("Relay GPIO %d set failed: %d\n", gpio, ret);
        return -1;
    }
    
    return 0;
}

// 获取指定继电器状态
relay_state_t relay_control_get(int gpio)
{
    // 注意：GPIO_Read需要先设置为输入模式，这里简化处理
    // 实际使用时需要根据GPIO当前配置来读取
    return RELAY_STATE_OFF;  // 简化返回
}

// 关闭所有继电器（安全模式）
int relay_control_all_off(void)
{
    int ret;
    
    // 关闭空调继电器
    ret = GPIO_Write(RELAY_AC_GPIO, GPIO_VAL_LOW);
    if (ret != 0) {
        printf("Relay AC off failed: %d\n", ret);
        return -1;
    }
    g_acState = RELAY_STATE_OFF;
    
    // 关闭灯光继电器
    ret = GPIO_Write(RELAY_LIGHT_GPIO, GPIO_VAL_LOW);
    if (ret != 0) {
        printf("Relay Light off failed: %d\n", ret);
        return -1;
    }
    g_lightState = RELAY_STATE_OFF;
    
    return 0;
}

// 释放继电器控制资源
void relay_control_cleanup(void)
{
    relay_control_all_off();
    GPIO_Deinit();
    printf("Relay control cleanup\n");
}
