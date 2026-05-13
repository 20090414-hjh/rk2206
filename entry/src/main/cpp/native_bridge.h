/**
 * native_bridge.h
 * Native桥接头文件 - RK2206智慧教室监控系统
 * 提供ArkTS与Native C代码之间的接口
 */

#ifndef NATIVE_BRIDGE_H
#define NATIVE_BRIDGE_H

#include "ohos_init.h"
#include "udp_server.h"
#include "dht11_sensor.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// 初始化所有模块
int native_init(void);

// 控制继电器
// gpio: 0=空调, 1=灯光
// state: true=开启, false=关闭
int native_control_relay(int gpio, bool state);

// 控制蜂鸣器
// duration: 持续时间(毫秒)
int native_control_buzzer(int duration);

// 获取蜂鸣器状态
bool native_get_buzzer_state(void);

// 读取DHT11传感器
dht11_data_t native_read_dht11(void);

// 设置UDP回调
int native_set_udp_callback(udp_data_callback_t callback);

// 发送UDP消息
int native_send_udp_message(const char* message);

// 初始化Native桥接
int native_bridge_init(void);

// 释放Native桥接资源
void native_bridge_cleanup(void);

#ifdef __cplusplus
}
#endif

#endif // NATIVE_BRIDGE_H
