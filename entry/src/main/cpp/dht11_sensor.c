/**
 * dht11_sensor.c
 * DHT11传感器实现 - RK2206智慧教室监控系统
 * GPIO2单总线读取DHT11
 */

#include "dht11_sensor.h"
#include "ohos_init.h"
#include "hwdev_ctrl_if.h"
#include "hwdev_ctrl_gpio.h"
#include "hwdev_ctrl_pwm.h"
#include "ohos_time.h"
#include <stdio.h>
#include <string.h>

// DHT11数据变量
static dht11_data_t g_dht11Data = {
    .temperature = 0.0f,
    .humidity = 0.0f,
    .checksum = 0,
    .valid = false
};

// 延时函数（微秒级）
static void dht11_delay_us(uint32_t us)
{
    usleep(us);
}

// 延时函数（毫秒级）
static void dht11_delay_ms(uint32_t ms)
{
    usleep(ms * 1000);
}

// 获取GPIO电平
static int dht11_get_gpio_level(int gpio)
{
    GpioValue value;
    int ret = GPIO_Read(gpio, &value);
    return (ret == 0) ? (int)value : -1;
}

// 设置GPIO方向
static int dht11_set_gpio_dir(int gpio, int dir)
{
    return GPIO_SetDir(gpio, dir);
}

// 设置GPIO电平
static int dht11_set_gpio_level(int gpio, int level)
{
    return GPIO_Write(gpio, (GpioValue)level);
}

// 启动DHT11通信
static int dht11_start_communication(void)
{
    int ret;
    
    // 设置GPIO为输出模式
    ret = dht11_set_gpio_dir(DHT11_GPIO, GPIO_DIR_OUT);
    if (ret != 0) {
        return -1;
    }
    
    // 拉低电平至少18ms
    ret = dht11_set_gpio_level(DHT11_GPIO, GPIO_VAL_LOW);
    if (ret != 0) {
        return -1;
    }
    dht11_delay_ms(20);
    
    // 拉高电平20-40us
    ret = dht11_set_gpio_level(DHT11_GPIO, GPIO_VAL_HIGH);
    if (ret != 0) {
        return -1;
    }
    dht11_delay_us(30);
    
    // 设置GPIO为输入模式
    ret = dht11_set_gpio_dir(DHT11_GPIO, GPIO_DIR_IN);
    if (ret != 0) {
        return -1;
    }
    
    return 0;
}

// 读取DHT11的一个字节
static uint8_t dht11_read_byte(void)
{
    uint8_t byte = 0;
    int i;
    
    for (i = 0; i < 8; i++) {
        // 等待低电平开始（约50us）
        uint32_t timeout = 1000;
        while (dht11_get_gpio_level(DHT11_GPIO) == GPIO_VAL_LOW && timeout--) {
            dht11_delay_us(10);
        }
        if (timeout == 0) {
            return 0xFF; // 超时
        }
        
        // 等待高电平结束，判断是0还是1
        timeout = 1000;
        while (dht11_get_gpio_level(DHT11_GPIO) == GPIO_VAL_HIGH && timeout--) {
            dht11_delay_us(10);
        }
        if (timeout == 0) {
            return 0xFF; // 超时
        }
        
        // 如果高电平持续时间长（约70us）则为1，短（约26-28us）则为0
        // 这里简化处理，根据剩余时间判断
        byte <<= 1;
        if (timeout > 500) {
            byte |= 1; // 长高电平，表示1
        }
    }
    
    return byte;
}

// 读取DHT11数据
static int dht11_read_data(dht11_data_t* data)
{
    uint8_t humi_int = 0;
    uint8_t humi_dec = 0;
    uint8_t temp_int = 0;
    uint8_t temp_dec = 0;
    uint8_t checksum = 0;
    
    // 启动通信
    if (dht11_start_communication() != 0) {
        return DHT11_ERROR_COMM;
    }
    
    // 等待DHT11响应（80us低电平）
    uint32_t timeout = 10000;
    while (dht11_get_gpio_level(DHT11_GPIO) == GPIO_VAL_LOW && timeout--) {
        dht11_delay_us(10);
    }
    if (timeout == 0) {
        return DHT11_ERROR_TIMEOUT;
    }
    
    // 等待80us高电平
    timeout = 10000;
    while (dht11_get_gpio_level(DHT11_GPIO) == GPIO_VAL_HIGH && timeout--) {
        dht11_delay_us(10);
    }
    if (timeout == 0) {
        return DHT11_ERROR_TIMEOUT;
    }
    
    // 读取5个字节
    humi_int = dht11_read_byte();
    humi_dec = dht11_read_byte();
    temp_int = dht11_read_byte();
    temp_dec = dht11_read_byte();
    checksum = dht11_read_byte();
    
    // 检查校验和
    if (checksum != (humi_int + humi_dec + temp_int + temp_dec)) {
        return DHT11_ERROR_CHECKSUM;
    }
    
    // 存储数据
    data->humidity = (float)humi_int + (float)humi_dec / 10.0f;
    data->temperature = (float)temp_int + (float)temp_dec / 10.0f;
    data->checksum = checksum;
    data->valid = true;
    
    return DHT11_OK;
}

// 初始化DHT11传感器
int dht11_sensor_init(void)
{
    // 初始化GPIO
    int ret = GPIO_Init();
    if (ret != 0) {
        printf("DHT11 GPIO init failed: %d\n", ret);
        return -1;
    }
    
    printf("DHT11 sensor initialized\n");
    return 0;
}

// 读取DHT11数据
dht11_status_t dht11_sensor_read(dht11_data_t* data)
{
    if (data == NULL) {
        return DHT11_ERROR_COMM;
    }
    
    // 等待至少1秒再读取（DHT11采样率限制）
    static uint64_t last_read_time = 0;
    uint64_t current_time = OsTimeGetMs();
    
    if (current_time - last_read_time < 1000) {
        // 如果上次读取在1秒内，返回缓存数据
        if (g_dht11Data.valid) {
            memcpy(data, &g_dht11Data, sizeof(dht11_data_t));
            return DHT11_OK;
        }
    }
    
    last_read_time = current_time;
    
    // 读取数据
    dht11_status_t status = dht11_read_data(&g_dht11Data);
    
    if (status == DHT11_OK) {
        memcpy(data, &g_dht11Data, sizeof(dht11_data_t));
    }
    
    return status;
}

// 获取温度
dht11_status_t dht11_sensor_get_temperature(float* temperature)
{
    if (temperature == NULL) {
        return DHT11_ERROR_COMM;
    }
    
    dht11_data_t data;
    dht11_status_t status = dht11_sensor_read(&data);
    
    if (status == DHT11_OK) {
        *temperature = data.temperature;
    }
    
    return status;
}

// 获取湿度
dht11_status_t dht11_sensor_get_humidity(float* humidity)
{
    if (humidity == NULL) {
        return DHT11_ERROR_COMM;
    }
    
    dht11_data_t data;
    dht11_status_t status = dht11_sensor_read(&data);
    
    if (status == DHT11_OK) {
        *humidity = data.humidity;
    }
    
    return status;
}

// 获取完整数据
dht11_status_t dht11_sensor_get_data(dht11_data_t* data)
{
    return dht11_sensor_read(data);
}

// 检查数据有效性
bool dht11_data_is_valid(const dht11_data_t* data)
{
    if (data == NULL) {
        return false;
    }
    return data->valid;
}

// 释放DHT11资源
void dht11_sensor_cleanup(void)
{
    // 清理GPIO资源
    GPIO_Deinit();
    printf("DHT11 sensor cleanup\n");
}
