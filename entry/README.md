# 智慧教室监控系统 - 项目说明

## 项目概述

本项目是基于OpenHarmony 3.0的智慧教室监控系统，运行在RK2206开发板上，用于实时监控和控制教室环境。

## 硬件接口

| 功能 | GPIO | 说明 |
|------|------|------|
| 空调继电器 | GPIO0 | 高电平触发 |
| 灯光继电器 | GPIO1 | 高电平触发 |
| DHT11数据 | GPIO2 | 单总线通信 |
| OLED SCL | GPIO7 | I2C时钟线 |
| OLED SDA | GPIO8 | I2C数据线 |
| 蜂鸣器PWM | GPIO9 | PWM控制 |

## 网络通信

- **协议**: UDP
- **端口**: 8080
- **PC端IP**: 192.168.1.100 (可配置)

## 通信协议

### PC → RK2206 (JSON)

```json
{
  "msg_type": "detection",
  "data": {
    "person_count": 25,
    "phone_detected": true
  }
}
```

### RK2206 → PC (JSON)

```json
{
  "msg_type": "status",
  "data": {
    "temp": 26.5,
    "humi": 60,
    "ac_on": true,
    "light_on": true
  }
}
```

## 项目结构

```
entry/
├── src/
│   └── main/
│       ├── cpp/          # Native C代码
│       │   ├── main.c              # 主程序入口
│       │   ├── udp_server.c/h      # UDP服务器
│       │   ├── relay_control.c/h   # 继电器控制
│       │   ├── oled_display.c/h    # OLED显示
│       │   ├── buzzer_control.c/h  # 蜂鸣器控制
│       │   ├── dht11_sensor.c/h    # DHT11传感器
│       │   └── native_bridge.c/h   # Native桥接
│       ├── ets/          # ArkTS应用代码
│       │   └── pages/
│       │       └── Index.ets       # 主界面
│       │   └── native/
│       │       └── NativeBridge.ts # Native桥接
│       └── profile.json  # 应用配置
├── build.json            # 编译配置
└── BUILD.gn              # GN编译配置
```

## 编译说明

### 前提条件

- OpenHarmony SDK 3.0
- Node.js 16+
- Python 3.8+

### 编译步骤

```bash
# 使用hb工具编译
hb build -f

# 或使用gn+ninja
gn gen out/rk2206 --args='target_os="ohos" target_cpu="arm"'
ninja -C out/rk2206
```

### 部署说明

```bash
# 安装HAP到设备
hdc install entry.hap

# 卸载应用
hdc uninstall com.example.smartclassroom
```

## 功能特性

1. **UDP通信**: 与PC端YOLO检测系统通信
2. **人数统计**: 实时显示教室人数
3. **手机检测**: 检测学生是否使用手机
4. **环境监控**: DHT11读取温湿度数据
5. **自动控制**: 根据检测结果自动控制空调和灯光
6. **OLED显示**: 实时显示系统状态
7. **手动控制**: ArkTS界面手动控制设备
8. **蜂鸣器报警**: 异常情况报警提示

## Python PC端示例

```python
import socket
import json

# UDP客户端
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
server_ip = "192.168.1.101"
server_port = 8080

# 发送检测数据
data = {
    "msg_type": "detection",
    "data": {
        "person_count": 25,
        "phone_detected": True
    }
}

sock.sendto(json.dumps(data).encode(), (server_ip, server_port))
response, addr = sock.recvfrom(1024)
print(f"Received: {response.decode()}")
sock.close()
```

## 调试说明

### 查看日志

```bash
# 查看系统日志
hdc shell dmesg

# 查看应用日志
hdc shell hilog
```

### 测试UDP连接

```bash
# 使用netcat测试
nc -u -l 8080
```

## 注意事项

1. 确保GPIO权限正确配置
2. 确保网络连接正常
3. OLED需要正确连接I2C接口
4. DHT11传感器需要稳定的电源供应

## 许可证

MIT License
