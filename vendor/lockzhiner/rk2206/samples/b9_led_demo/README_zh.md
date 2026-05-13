# LED闪烁 + UART串口通信 示例

## 功能说明

本示例演示了如何在 RK2206 开发板上使用 GPIO 控制 LED 闪烁，并通过 UART 串口进行通信。

### 主要功能

1. **LED闪烁**: LED 每隔 1 秒闪烁一次
2. **UART状态输出**: 通过 UART0 发送 LED 状态信息
3. **UART命令控制**: 通过 UART0 接收命令控制 LED

## 硬件连接

### LED 连接
| 引脚 | 功能 | 说明 |
|------|------|------|
| GPIO0_PD3 | LED控制 | 输出高电平点亮LED，低电平熄灭 |

### UART 连接
| 引脚 | 功能 | 说明 |
|------|------|------|
| GPIO0_PB6 | UART0_RX | 串口接收引脚 |
| GPIO0_PB7 | UART0_TX | 串口发送引脚 |

**注意**: 使用 USB 转 TTL 串口模块连接开发板和电脑，波特率设置为 115200。

## 串口命令

通过串口发送以下命令控制 LED：

| 命令 | 功能 |
|------|------|
| `ON` | 点亮 LED |
| `OFF` | 熄灭 LED |
| `BLINK` | 切换闪烁模式（开始/停止闪烁） |
| `STATUS` | 查询 LED 当前状态 |
| `HELP` | 显示可用命令列表 |

## 编译配置

在 `vendor/lockzhiner/rk2206/samples/BUILD.gn` 中确保已启用本示例：

```gn
"./b9_led_demo:led_demo",
```

## 运行效果

系统启动后，串口将输出：

```
========================================
   LED Demo - OpenHarmony RK2206
========================================
Send HELP for available commands

[LED] ON
[LED] OFF
[LED] ON
...
```

## 代码结构

```
b9_led_demo/
├── BUILD.gn          # 构建配置文件
├── README_zh.md      # 说明文档
└── led_demo.c        # 主程序代码
```

## 注意事项

1. 确保串口线连接正确（TX接RX，RX接TX）
2. 串口工具波特率设置为 115200
3. 发送命令时需要添加换行符（回车）
