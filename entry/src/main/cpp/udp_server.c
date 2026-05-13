/**
 * udp_server.c
 * UDP服务器实现 - RK2206智慧教室监控系统
 * UDP端口：8080
 * 接收PC端JSON数据，发送设备状态JSON数据
 */

#include "udp_server.h"
#include "ohos_init.h"
#include "lwip/sockets.h"
#include "lwip/inet.h"
#include "lwip/netdb.h"
#include "cJSON.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// UDP服务器变量
static int g_udpSocket = -1;
static struct sockaddr_in g_serverAddr;
static struct sockaddr_in g_clientAddr;
static socklen_t g_clientAddrLen = sizeof(g_clientAddrAddr);
static udp_callback_t g_callback = NULL;

// 解析JSON数据
static int udp_parse_json(const char* jsonStr, udp_data_t* data)
{
    cJSON* root = cJSON_Parse(jsonStr);
    if (root == NULL) {
        return -1;
    }
    
    const char* msgType = cJSON_GetStringValue(cJSON_GetObjectItem(root, "msg_type"));
    if (msgType == NULL) {
        cJSON_Delete(root);
        return -1;
    }
    
    strncpy(data->msg_type, msgType, sizeof(data->msg_type) - 1);
    data->msg_type[sizeof(data->msg_type) - 1] = '\0';
    
    cJSON* dataObj = cJSON_GetObjectItem(root, "data");
    if (dataObj == NULL) {
        cJSON_Delete(root);
        return -1;
    }
    
    cJSON* personCount = cJSON_GetObjectItem(dataObj, "person_count");
    if (personCount != NULL && cJSON_IsNumber(personCount)) {
        data->person_count = personCount->valuedouble;
    }
    
    cJSON* phoneDetected = cJSON_GetObjectItem(dataObj, "phone_detected");
    if (phoneDetected != NULL && cJSON_IsBool(phoneDetected)) {
        data->phone_detected = phoneDetected->valuebool;
    }
    
    cJSON_Delete(root);
    return 0;
}

// 生成JSON响应
static char* udp_build_response(const udp_data_t* data)
{
    cJSON* root = cJSON_CreateObject();
    if (root == NULL) {
        return NULL;
    }
    
    cJSON_AddStringToObject(root, "msg_type", "status");
    
    cJSON* dataObj = cJSON_CreateObject();
    if (dataObj == NULL) {
        cJSON_Delete(root);
        return NULL;
    }
    
    cJSON_AddNumberToObject(dataObj, "temp", data->temperature);
    cJSON_AddNumberToObject(dataObj, "humi", data->humidity);
    cJSON_AddBoolToObject(dataObj, "ac_on", data->ac_on);
    cJSON_AddBoolToObject(dataObj, "light_on", data->light_on);
    
    cJSON_AddItemToObject(root, "data", dataObj);
    
    char* jsonStr = cJSON_Print(root);
    cJSON_Delete(root);
    
    return jsonStr;
}

// UDP服务器线程
static void* udp_server_thread(void* arg)
{
    char buffer[1024];
    
    while (1) {
        // 接收数据
        ssize_t recvLen = recvfrom(g_udpSocket, buffer, sizeof(buffer) - 1, 0,
                                   (struct sockaddr*)&g_clientAddr, &g_clientAddrLen);
        
        if (recvLen > 0) {
            buffer[recvLen] = '\0';
            
            // 打印接收到的数据
            printf("UDP: Received '%s'\n", buffer);
            
            // 解析JSON数据
            udp_data_t data;
            if (udp_parse_json(buffer, &data) == 0) {
                // 调用回调函数处理数据
                if (g_callback != NULL) {
                    g_callback(&data);
                }
            }
            
            // 构建响应数据
            udp_data_t response;
            strcpy(response.msg_type, "status");
            response.person_count = 0;
            response.phone_detected = false;
            response.temperature = 0.0f;
            response.humidity = 0.0f;
            response.ac_on = false;
            response.light_on = false;
            
            char* responseJson = udp_build_response(&response);
            if (responseJson != NULL) {
                // 发送响应
                sendto(g_udpSocket, responseJson, strlen(responseJson), 0,
                       (struct sockaddr*)&g_clientAddr, g_clientAddrLen);
                printf("UDP: Sent '%s'\n", responseJson);
                
                cJSON_free(responseJson);
            }
        }
        
        usleep(10000);  // 10ms延迟
    }
    
    return NULL;
}

// 初始化UDP服务器
int udp_server_init(uint16_t port, udp_callback_t callback)
{
    // 创建socket
    g_udpSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (g_udpSocket < 0) {
        printf("UDP: Socket create failed\n");
        return -1;
    }
    
    // 设置服务器地址
    memset(&g_serverAddr, 0, sizeof(g_serverAddr));
    g_serverAddr.sin_family = AF_INET;
    g_serverAddr.sin_port = htons(port);
    g_serverAddr.sin_addr.s_addr = INADDR_ANY;
    
    // 绑定socket
    int ret = bind(g_udpSocket, (struct sockaddr*)&g_serverAddr, sizeof(g_serverAddr));
    if (ret < 0) {
        printf("UDP: Bind failed\n");
        close(g_udpSocket);
        g_udpSocket = -1;
        return -1;
    }
    
    // 设置回调函数
    g_callback = callback;
    
    printf("UDP: Server initialized on port %d\n", port);
    return 0;
}

// 启动UDP服务器
int udp_server_start(void)
{
    if (g_udpSocket < 0) {
        printf("UDP: Socket not initialized\n");
        return -1;
    }
    
    // 创建线程
    pthread_t thread;
    pthread_attr_t attr;
    
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    
    int ret = pthread_create(&thread, &attr, udp_server_thread, NULL);
    if (ret != 0) {
        printf("UDP: Thread create failed\n");
        return -1;
    }
    
    printf("UDP: Server started\n");
    return 0;
}

// 发送UDP数据
int udp_server_send(const char* ip, uint16_t port, const char* jsonStr)
{
    if (g_udpSocket < 0) {
        return -1;
    }
    
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);
    
    ssize_t sentLen = sendto(g_udpSocket, jsonStr, strlen(jsonStr), 0,
                             (struct sockaddr*)&addr, sizeof(addr));
    
    return (sentLen > 0) ? 0 : -1;
}

// 释放UDP资源
void udp_server_cleanup(void)
{
    if (g_udpSocket >= 0) {
        close(g_udpSocket);
        g_udpSocket = -1;
    }
    printf("UDP: Server cleanup\n");
}
