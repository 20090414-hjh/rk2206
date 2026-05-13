/**
 * native_bridge.c
 * Native桥接实现 - RK2206智慧教室监控系统
 * 提供ArkTS与Native C代码之间的接口
 */

#include "native_bridge.h"
#include "ohos_init.h"
#include "udp_server.h"
#include "relay_control.h"
#include "buzzer_control.h"
#include "dht11_sensor.h"
#include "cJSON.h"
#include <stdio.h>
#include <string.h>

// Native桥接数据结构
typedef struct {
    udp_data_callback_t callback;
} native_bridge_context_t;

static native_bridge_context_t g_context;

// 初始化所有模块
int native_init(void)
{
    printf("Native Bridge: Initializing modules...\n");
    
    // 初始化GPIO
    int ret = GPIO_Init();
    if (ret != 0) {
        printf("GPIO init failed: %d\n", ret);
    }
    
    // 初始化继电器控制
    ret = relay_control_init();
    if (ret != 0) {
        printf("Relay control init failed\n");
    }
    
    // 初始化DHT11传感器
    ret = dht11_sensor_init();
    if (ret != 0) {
        printf("DHT11 init failed\n");
    }
    
    // 初始化蜂鸣器
    ret = buzzer_control_init();
    if (ret != 0) {
        printf("Buzzer init failed\n");
    }
    
    // 初始化UDP服务器
    ret = udp_server_init(8080, NULL);
    if (ret != 0) {
        printf("UDP init failed\n");
    }
    
    printf("Native Bridge: All modules initialized\n");
    return 0;
}

// 控制继电器
int native_control_relay(int gpio, bool state)
{
    int ret = 0;
    
    switch (gpio) {
        case 0:  // 空调
            ret = relay_control_set_ac(state ? RELAY_STATE_ON : RELAY_STATE_OFF);
            break;
        case 1:  // 灯光
            ret = relay_control_set_light(state ? RELAY_STATE_ON : RELAY_STATE_OFF);
            break;
        default:
            ret = relay_control_set(gpio, state ? RELAY_STATE_ON : RELAY_STATE_OFF);
            break;
    }
    
    return ret;
}

// 控制蜂鸣器
int native_control_buzzer(int duration)
{
    return buzzer_control_single_buzz(duration);
}

// 获取蜂鸣器状态
bool native_get_buzzer_state(void)
{
    return buzzer_control_is_on();
}

// 读取DHT11传感器
dht11_data_t native_read_dht11(void)
{
    dht11_data_t data;
    dht11_status_t status = dht11_sensor_read(&data);
    
    if (status != DHT11_OK) {
        data.temperature = 0.0f;
        data.humidity = 0.0f;
        data.valid = false;
    }
    
    return data;
}

// 设置UDP回调
int native_set_udp_callback(udp_data_callback_t callback)
{
    g_context.callback = callback;
    return udp_server_init(8080, callback);
}

// 发送UDP消息
int native_send_udp_message(const char* message)
{
    return udp_server_send("192.168.1.100", 8080, message);
}

// 初始化Native桥接
int native_bridge_init(void)
{
    memset(&g_context, 0, sizeof(g_context));
    return native_init();
}

// 释放Native桥接资源
void native_bridge_cleanup(void)
{
    relay_control_cleanup();
    dht11_sensor_cleanup();
    buzzer_control_cleanup();
    udp_server_cleanup();
    printf("Native Bridge: Cleanup complete\n");
}
