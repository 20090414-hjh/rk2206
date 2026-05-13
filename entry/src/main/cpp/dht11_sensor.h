/**
 * dht11_sensor.h
 * DHT11传感器头文件 - RK2206智慧教室监控系统
 * GPIO2单总线读取DHT11
 */

#ifndef DHT11_SENSOR_H
#define DHT11_SENSOR_H

#include <stdint.h>
#include <stdbool.h>

// DHT11 GPIO引脚
#define DHT11_GPIO          2

// DHT11数据结构
typedef struct {
    float temperature;      // 温度（℃）
    float humidity;         // 湿度（%RH）
    uint8_t checksum;       // 校验和
    bool valid;             // 数据是否有效
} dht11_data_t;

// 读取状态枚举
typedef enum {
    DHT11_OK = 0,
    DHT11_ERROR_TIMEOUT = -1,       // 超时错误
    DHT11_ERROR_CHECKSUM = -2,      // 校验和错误
    DHT11_ERROR_COMM = -3,          // 通信错误
    DHT11_ERROR_NOT_PRESENT = -4    // 设备未响应
} dht11_status_t;

/**
 * @brief 初始化DHT11传感器
 * @return 0表示成功，负数表示错误码
 */
int dht11_sensor_init(void);

/**
 * @brief 读取DHT11数据
 * @param data 数据结构指针
 * @return DHT11_OK表示成功，其他表示错误码
 */
dht11_status_t dht11_sensor_read(dht11_data_t* data);

/**
 * @brief 获取温度
 * @param temperature 温度指针
 * @return DHT11_OK表示成功
 */
dht11_status_t dht11_sensor_get_temperature(float* temperature);

/**
 * @brief 获取湿度
 * @param humidity 湿度指针
 * @return DHT11_OK表示成功
 */
dht11_status_t dht11_sensor_get_humidity(float* humidity);

/**
 * @brief 获取完整数据
 * @param data 数据结构指针
 * @return DHT11_OK表示成功
 */
dht11_status_t dht11_sensor_get_data(dht11_data_t* data);

/**
 * @brief 检查数据有效性
 * @param data 数据结构
 * @return true表示有效
 */
bool dht11_data_is_valid(const dht11_data_t* data);

/**
 * @brief 释放DHT11资源
 */
void dht11_sensor_cleanup(void);

#endif // DHT11_SENSOR_H
