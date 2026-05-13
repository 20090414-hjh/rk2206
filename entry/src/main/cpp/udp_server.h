/**
 * udp_server.h
 * UDP服务器头文件 - RK2206智慧教室监控系统
 * 用于接收PC端YOLO检测结果并发送设备状态
 */

#ifndef UDP_SERVER_H
#define UDP_SERVER_H

#include <stdint.h>

// 最大UDP数据包大小
#define UDP_MAX_PACKET_SIZE 1024

// 最大服务器地址长度
#define UDP_MAX_ADDR_LEN 16

// UDP服务器句柄类型
typedef void* udp_server_handle_t;

// 回调函数类型 - 当接收到UDP数据包时调用
typedef void (*udp_recv_callback_t)(const char* data, uint32_t len, const char* src_ip, uint16_t src_port);

// UDP服务器配置结构
typedef struct {
    uint16_t port;              // 监听端口
    uint32_t buffer_size;       // 接收缓冲区大小
} udp_server_config_t;

/**
 * @brief 初始化UDP服务器
 * @param config 服务器配置
 * @return 服务器句柄，失败返回NULL
 */
udp_server_handle_t udp_server_init(const udp_server_config_t* config);

/**
 * @brief 设置接收回调函数
 * @param handle 服务器句柄
 * @param callback 回调函数
 */
void udp_server_set_callback(udp_server_handle_t handle, udp_recv_callback_t callback);

/**
 * @brief 启动UDP服务器
 * @param handle 服务器句柄
 * @return 0表示成功，负数表示错误码
 */
int udp_server_start(udp_server_handle_t handle);

/**
 * @brief 停止UDP服务器
 * @param handle 服务器句柄
 */
void udp_server_stop(udp_server_handle_t handle);

/**
 * @brief 发送数据到指定IP和端口
 * @param handle 服务器句柄
 * @param data 要发送的数据
 * @param len 数据长度
 * @param dest_ip 目标IP地址
 * @param dest_port 目标端口
 * @return 0表示成功，负数表示错误码
 */
int udp_server_send(udp_server_handle_t handle, const char* data, uint32_t len, 
                    const char* dest_ip, uint16_t dest_port);

/**
 * @brief 发送数据到上次通信的IP
 * @param handle 服务器句柄
 * @param data 要发送的数据
 * @param len 数据长度
 * @return 0表示成功，负数表示错误码
 */
int udp_server_send_last(udp_server_handle_t handle, const char* data, uint32_t len);

/**
 * @brief 释放UDP服务器资源
 * @param handle 服务器句柄
 */
void udp_server_destroy(udp_server_handle_t handle);

/**
 * @brief 获取服务器本地IP地址
 * @param handle 服务器句柄
 * @param ip 缓冲区用于存储IP地址
 * @param size 缓冲区大小
 * @return 0表示成功
 */
int udp_server_get_local_ip(udp_server_handle_t handle, char* ip, uint32_t size);

#endif // UDP_SERVER_H
