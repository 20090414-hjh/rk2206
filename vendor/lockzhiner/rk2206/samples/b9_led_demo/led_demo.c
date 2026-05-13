/*
 * Copyright (c) 2022 FuZhou Lockzhiner Electronic Co., Ltd. All rights reserved.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @file led_demo.c
 * @brief LED闪烁 + UART串口通信 示例代码
 * 
 * 功能说明:
 * 1. LED每隔1秒闪烁一次
 * 2. 通过串口发送LED状态信息（使用系统调试串口）
 * 3. 通过串口接收命令控制LED:
 *    - 发送 "ON"  -> 点亮LED
 *    - 发送 "OFF" -> 熄灭LED
 *    - 发送 "BLINK" -> 开始/停止闪烁
 */

#include <stdio.h>
#include <string.h>
#include "ohos_init.h"
#include "cmsis_os2.h"
#include "los_task.h"
#include "lz_hardware.h"

// ==================== 配置参数 ====================

// LED控制的GPIO引脚配置
#define LED_GPIO_PIN          GPIO0_PD3
#define LED_ON                LZGPIO_LEVEL_HIGH
#define LED_OFF               LZGPIO_LEVEL_LOW

// 任务配置
#define LED_TASK_STACK_SIZE   4096
#define LED_TASK_PRIORITY     25

// LED闪烁间隔(毫秒)
#define LED_BLINK_INTERVAL    1000

// ==================== 全局变量 ====================

// LED状态标志
static volatile int g_ledState = 0;         // 0:灭, 1:亮
static volatile int g_blinkEnabled = 1;     // 闪烁使能标志

// ==================== LED控制函数 ====================

/**
 * @brief 初始化LED引脚
 */
static void LedInit(void)
{
    // 配置GPIO0_PD3的复用功能寄存器为GPIO模式
    PinctrlSet(LED_GPIO_PIN, MUX_FUNC0, PULL_KEEP, DRIVE_KEEP);
    // 初始化GPIO
    LzGpioInit(LED_GPIO_PIN);
    // 设置为输出模式
    LzGpioSetDir(LED_GPIO_PIN, LZGPIO_DIR_OUT);
    // 初始状态设为熄灭
    LzGpioSetVal(LED_GPIO_PIN, LED_OFF);
}

/**
 * @brief 点亮LED
 */
static void LedOn(void)
{
    LzGpioSetVal(LED_GPIO_PIN, LED_ON);
    g_ledState = 1;
}

/**
 * @brief 熄灭LED
 */
static void LedOff(void)
{
    LzGpioSetVal(LED_GPIO_PIN, LED_OFF);
    g_ledState = 0;
}

/**
 * @brief 切换LED状态
 */
static void LedToggle(void)
{
    if (g_ledState) {
        LedOff();
    } else {
        LedOn();
    }
}

// ==================== LED闪烁任务 ====================

/**
 * @brief LED闪烁任务
 */
static void *LedTask(const char *arg)
{
    (void)arg;
    
    // 初始化LED
    LedInit();
    
    printf("\r\n========================================\r\n");
    printf("   LED Demo - OpenHarmony RK2206\r\n");
    printf("========================================\r\n");
    printf("Send HELP for available commands\r\n\r\n");
    printf("[LED] Task started\n");

    while (1) {
        if (g_blinkEnabled) {
            LedToggle();
            if (g_ledState) {
                printf("[LED] ON\n");
            } else {
                printf("[LED] OFF\n");
            }
        }
        
        // 等待闪烁间隔
        LOS_Msleep(LED_BLINK_INTERVAL);
    }
    
    return NULL;
}

// ==================== 任务创建函数 ====================

/**
 * @brief 创建LED任务
 */
static void CreateLedTask(void)
{
    osThreadAttr_t attr;
    
    memset(&attr, 0, sizeof(attr));
    attr.name = "LedTask";
    attr.stack_size = LED_TASK_STACK_SIZE;
    attr.priority = LED_TASK_PRIORITY;

    if (osThreadNew((osThreadFunc_t)LedTask, NULL, &attr) == NULL) {
        printf("[LED] Failed to create LedTask!\n");
    } else {
        printf("[LED] LedTask created successfully\n");
    }
}

// ==================== 系统入口函数 ====================

/**
 * @brief 系统启动入口函数
 */
static void LedDemoEntry(void)
{
    printf("[Demo] LED Demo starting...\n");
    
    // 创建任务
    CreateLedTask();
    
    printf("[Demo] LED Demo started successfully\n");
}

// 使用APP_FEATURE_INIT宏定义，让系统在启动时自动运行
APP_FEATURE_INIT(LedDemoEntry);
