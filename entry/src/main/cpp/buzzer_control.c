/**
 * buzzer_control.c
 * 蜂鸣器控制实现 - RK2206智慧教室监控系统
 * GPIO9 PWM控制蜂鸣器
 */

#include "buzzer_control.h"
#include "ohos_init.h"
#include "hwdev_ctrl_if.h"
#include "hwdev_ctrl_gpio.h"
#include "hwdev_ctrl_pwm.h"
#include "ohos_time.h"
#include <stdio.h>

// 蜂鸣器状态变量
static bool g_buzzerOn = false;
static uint32_t g_frequency = BUZZER_FREQ_NORMAL;
static uint8_t g_dutyCycle = 50;

// 蜂鸣器PWM通道
#define BUZZER_PWM_CHANNEL  0

// 初始化GPIO
static int buzzer_init_gpio(void)
{
    int ret = GPIO_Init();
    if (ret != 0) {
        printf("Buzzer GPIO init failed: %d\n", ret);
        return -1;
    }
    
    // 设置GPIO9为输出模式（备用方案）
    ret = GPIO_SetDir(BUZZER_GPIO, GPIO_DIR_OUT);
    if (ret != 0) {
        printf("Buzzer GPIO direction set failed: %d\n", ret);
    }
    
    return 0;
}

// 初始化PWM
static int buzzer_init_pwm(void)
{
    int ret = PWM_Init(BUZZER_PWM_CHANNEL);
    if (ret != 0) {
        printf("Buzzer PWM init failed: %d\n", ret);
        return -1;
    }
    
    return 0;
}

// 设置PWM参数
static int buzzer_set_pwm_params(void)
{
    PwmConfig config;
    config.period = 1000000 / g_frequency;  // 周期（纳秒）
    config.duty = g_dutyCycle * config.period / 100;  // 占空比
    
    int ret = PWM_Config(BUZZER_PWM_CHANNEL, &config);
    if (ret != 0) {
        printf("Buzzer PWM config failed: %d\n", ret);
        return -1;
    }
    
    return 0;
}

// 初始化蜂鸣器控制
int buzzer_control_init(void)
{
    int ret;
    
    // 初始化GPIO
    ret = buzzer_init_gpio();
    if (ret != 0) {
        return -1;
    }
    
    // 初始化PWM
    ret = buzzer_init_pwm();
    if (ret != 0) {
        return -1;
    }
    
    // 设置默认参数
    g_frequency = BUZZER_FREQ_NORMAL;
    g_dutyCycle = 50;
    g_buzzerOn = false;
    
    printf("Buzzer control initialized\n");
    return 0;
}

// 设置蜂鸣器频率
int buzzer_control_set_frequency(uint32_t frequency)
{
    if (frequency == 0) {
        frequency = 1;  // 避免除零
    }
    
    g_frequency = frequency;
    
    if (g_buzzerOn) {
        return buzzer_set_pwm_params();
    }
    
    return 0;
}

// 设置蜂鸣器占空比
int buzzer_control_set_duty_cycle(uint8_t duty_cycle)
{
    if (duty_cycle > 100) {
        duty_cycle = 100;
    }
    
    g_dutyCycle = duty_cycle;
    
    if (g_buzzerOn) {
        return buzzer_set_pwm_params();
    }
    
    return 0;
}

// 开启蜂鸣器
int buzzer_control_on(void)
{
    int ret;
    
    if (g_buzzerOn) {
        return 0;  // 已经开启
    }
    
    // 设置PWM参数
    ret = buzzer_set_pwm_params();
    if (ret != 0) {
        return -1;
    }
    
    // 启动PWM
    ret = PWM_Start(BUZZER_PWM_CHANNEL);
    if (ret != 0) {
        printf("Buzzer PWM start failed: %d\n", ret);
        return -1;
    }
    
    g_buzzerOn = true;
    return 0;
}

// 关闭蜂鸣器
int buzzer_control_off(void)
{
    int ret;
    
    if (!g_buzzerOn) {
        return 0;  // 已经关闭
    }
    
    // 停止PWM
    ret = PWM_Stop(BUZZER_PWM_CHANNEL);
    if (ret != 0) {
        printf("Buzzer PWM stop failed: %d\n", ret);
        return -1;
    }
    
    g_buzzerOn = false;
    return 0;
}

// 单次鸣响
int buzzer_control_single_buzz(uint32_t duration)
{
    int ret = buzzer_control_on();
    if (ret != 0) {
        return -1;
    }
    
    usleep(duration * 1000);
    
    return buzzer_control_off();
}

// 双次鸣响
int buzzer_control_double_buzz(uint32_t duration, uint32_t interval)
{
    int ret = buzzer_control_single_buzz(duration);
    if (ret != 0) {
        return -1;
    }
    
    usleep(interval * 1000);
    
    return buzzer_control_single_buzz(duration);
}

// 连续鸣响
int buzzer_control_continuous_buzz(uint32_t duration, uint32_t interval)
{
    int ret = buzzer_control_on();
    if (ret != 0) {
        return -1;
    }
    
    usleep(duration * 1000);
    
    usleep(interval * 1000);
    
    return buzzer_control_off();
}

// 报警3秒
int buzzer_control_alarm_3s(void)
{
    uint32_t duration = 3000;  // 3秒
    uint32_t interval = 500;   // 500ms间隔
    
    // 高频报警模式
    buzzer_control_set_frequency(BUZZER_FREQ_HIGH);
    
    int ret = buzzer_control_on();
    if (ret != 0) {
        return -1;
    }
    
    usleep(duration * 1000);
    
    return buzzer_control_off();
}

// 设置蜂鸣器模式
int buzzer_control_set_mode(buzzer_mode_t mode)
{
    switch (mode) {
        case BUZZER_MODE_OFF:
            return buzzer_control_off();
        
        case BUZZER_MODE_ON:
            return buzzer_control_on();
        
        case BUZZER_MODE_SINGLE:
            return buzzer_control_single_buzz(200);  // 200ms
        
        case BUZZER_MODE_DOUBLE:
            return buzzer_control_double_buzz(200, 300);  // 200ms, 300ms间隔
        
        case BUZZER_MODE_CONTINUOUS:
            return buzzer_control_continuous_buzz(500, 500);  // 500ms on/off
        
        case BUZZER_MODE_ALARM:
            return buzzer_control_alarm_3s();
        
        default:
            return -1;
    }
}

// 获取蜂鸣器状态
bool buzzer_control_is_on(void)
{
    return g_buzzerOn;
}

// 释放蜂鸣器资源
void buzzer_control_cleanup(void)
{
    buzzer_control_off();
    PWM_Deinit(BUZZER_PWM_CHANNEL);
    GPIO_Deinit();
    printf("Buzzer control cleanup\n");
}
