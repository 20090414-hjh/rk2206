/**
 * main.c
 * 主程序入口 - RK2206智慧教室监控系统
 * 功能：初始化所有模块，启动UDP服务器，主循环处理
 */

#include "ohos_init.h"
#include "ohos_time.h"
#include "udp_server.h"
#include "relay_control.h"
#include "oled_display.h"
#include "buzzer_control.h"
#include "dht11_sensor.h"
#include "cJSON.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

// 系统状态变量
typedef struct {
    int person_count;
    bool phone_detected;
    float temperature;
    float humidity;
    bool ac_on;
    bool light_on;
    bool buzzer_on;
    uint64_t last_update;
} system_state_t;

static system_state_t g_systemState = {
    .person_count = 0,
    .phone_detected = false,
    .temperature = 0.0f,
    .humidity = 0.0f,
    .ac_on = false,
    .light_on = false,
    .buzzer_on = false,
    .last_update = 0
};

// UDP数据回调函数
static void udp_data_callback(const udp_data_t* data)
{
    printf("UDP callback: msg_type='%s'\n", data->msg_type);
    
    // 更新系统状态
    g_systemState.person_count = (int)data->person_count;
    g_systemState.phone_detected = data->phone_detected;
    
    // 根据人数控制空调
    if (data->person_count > 0) {
        if (!g_systemState.ac_on) {
            relay_control_set_ac(RELAY_STATE_ON);
            g_systemState.ac_on = true;
        }
    } else {
        if (g_systemState.ac_on) {
            relay_control_set_ac(RELAY_STATE_OFF);
            g_systemState.ac_on = false;
        }
    }
    
    // 根据手机检测控制灯光
    if (data->phone_detected) {
        if (!g_systemState.light_on) {
            relay_control_set_light(RELAY_STATE_ON);
            g_systemState.light_on = true;
        }
    } else {
        if (g_systemState.light_on) {
            relay_control_set_light(RELAY_STATE_OFF);
            g_systemState.light_on = false;
        }
    }
    
    // 如果检测到手机且人数超过阈值，触发报警
    if (g_systemState.phone_detected && g_systemState.person_count > 20) {
        buzzer_control_alarm_3s();
    }
}

// 读取传感器数据
static void read_sensors(void)
{
    // 读取DHT11传感器
    dht11_data_t dht11Data;
    dht11_status_t status = dht11_sensor_read(&dht11Data);
    
    if (status == DHT11_OK) {
        g_systemState.temperature = dht11Data.temperature;
        g_systemState.humidity = dht11Data.humidity;
    } else {
        printf("DHT11 read failed: %d\n", status);
    }
}

// 更新OLED显示
static void update_display(void)
{
    display_content_t content;
    content.person_count = g_systemState.person_count;
    content.temperature = g_systemState.temperature;
    content.humidity = g_systemState.humidity;
    content.ac_on = g_systemState.ac_on;
    content.light_on = g_systemState.light_on;
    
    oled_display_update(&content);
}

// 构建状态JSON
static char* build_status_json(void)
{
    cJSON* root = cJSON_CreateObject();
    if (root == NULL) return NULL;
    
    cJSON_AddStringToObject(root, "msg_type", "status");
    
    cJSON* data = cJSON_CreateObject();
    if (data == NULL) {
        cJSON_Delete(root);
        return NULL;
    }
    
    cJSON_AddNumberToObject(data, "temp", g_systemState.temperature);
    cJSON_AddNumberToObject(data, "humi", g_systemState.humidity);
    cJSON_AddBoolToObject(data, "ac_on", g_systemState.ac_on);
    cJSON_AddBoolToObject(data, "light_on", g_systemState.light_on);
    
    cJSON_AddItemToObject(root, "data", data);
    
    char* jsonStr = cJSON_Print(root);
    cJSON_Delete(root);
    
    return jsonStr;
}

// 传感器和显示任务
static void* sensor_task(void* arg)
{
    while (1) {
        // 读取传感器
        read_sensors();
        
        // 更新显示
        update_display();
        
        // 构建并发送状态JSON
        char* statusJson = build_status_json();
        if (statusJson != NULL) {
            printf("Status: %s\n", statusJson);
            cJSON_free(statusJson);
        }
        
        usleep(2000000);  // 2秒间隔
    }
    
    return NULL;
}

// 主函数
int main(void)
{
    printf("========================================\n");
    printf("  Smart Classroom Monitor - RK2206\n");
    printf("========================================\n");
    
    // 初始化各个模块
    printf("Initializing modules...\n");
    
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
    
    // 初始化OLED显示
    ret = oled_display_init();
    if (ret != 0) {
        printf("OLED display init failed\n");
    }
    
    // 显示欢迎画面
    oled_display_welcome();
    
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
    ret = udp_server_init(8080, udp_data_callback);
    if (ret != 0) {
        printf("UDP init failed\n");
    }
    
    printf("All modules initialized\n\n");
    
    // 启动UDP服务器
    ret = udp_server_start();
    if (ret != 0) {
        printf("UDP start failed\n");
    }
    
    // 创建传感器任务线程
    pthread_t sensorThread;
    pthread_attr_t attr;
    
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    
    ret = pthread_create(&sensorThread, &attr, sensor_task, NULL);
    if (ret != 0) {
        printf("Sensor task create failed\n");
    }
    
    printf("System started\n");
    
    // 主循环
    while (1) {
        usleep(100000);  // 100ms
    }
    
    // 清理资源（不会执行到这里）
    printf("Cleaning up...\n");
    
    relay_control_cleanup();
    oled_display_cleanup();
    dht11_sensor_cleanup();
    buzzer_control_cleanup();
    udp_server_cleanup();
    
    return 0;
}
