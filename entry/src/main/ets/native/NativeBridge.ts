/**
 * NativeBridge.ts
 * ArkTS与Native C代码桥接
 * 提供对继电器、蜂鸣器等硬件的控制接口
 */

import intl from '@ohos.localizations'
import { BusinessError } from '@ohos.base'
import app from '@ohos.app.ability.common'

// Native库名称
const LIB_NAME = 'libnative_bridge.z.so'

// Native接口
declare namespace nativeBridge {
  // 初始化所有模块
  function nativeInit(): number
  
  // 控制继电器
  // gpio: 0=空调, 1=灯光
  // state: true=开启, false=关闭
  function nativeControlRelay(gpio: number, state: boolean): number
  
  // 控制蜂鸣器
  // duration: 持续时间(毫秒)
  function nativeControlBuzzer(duration: number): number
  
  // 获取蜂鸣器状态
  function nativeGetBuzzerState(): boolean
  
  // 读取DHT11传感器
  // 返回: { temperature: number, humidity: number }
  function nativeReadDht11(): { temperature: number, humidity: number }
  
  // 设置UDP回调
  function nativeSetUdpCallback(callback: Function): void
  
  // 发送UDP消息
  function nativeSendUdpMessage(message: string): number
}

try {
  const lib = app.getLibPath(LIB_NAME)
  console.log('Native Bridge Library Path: ' + lib)
} catch (error) {
  console.error('Failed to get lib path: ' + (error as BusinessError).message)
}

// 导出的Native接口
export const NativeBridge = {
  // 初始化所有模块
  init: function(): number {
    try {
      return nativeBridge.nativeInit()
    } catch (error) {
      console.error('Init failed: ' + (error as BusinessError).message)
      return -1
    }
  },
  
  // 控制继电器
  controlRelay: function(gpio: number, state: boolean): number {
    try {
      return nativeBridge.nativeControlRelay(gpio, state)
    } catch (error) {
      console.error('Control relay failed: ' + (error as BusinessError).message)
      return -1
    }
  },
  
  // 控制蜂鸣器
  testBuzzer: function(duration: number): number {
    try {
      return nativeBridge.nativeControlBuzzer(duration)
    } catch (error) {
      console.error('Test buzzer failed: ' + (error as BusinessError).message)
      return -1
    }
  },
  
  // 获取蜂鸣器状态
  getBuzzerState: function(): boolean {
    try {
      return nativeBridge.nativeGetBuzzerState()
    } catch (error) {
      console.error('Get buzzer state failed: ' + (error as BusinessError).message)
      return false
    }
  },
  
  // 读取DHT11传感器
  readDht11: function(): { temperature: number, humidity: number } {
    try {
      return nativeBridge.nativeReadDht11()
    } catch (error) {
      console.error('Read DHT11 failed: ' + (error as BusinessError).message)
      return { temperature: 0, humidity: 0 }
    }
  },
  
  // 设置UDP回调
  setUdpCallback: function(callback: Function): void {
    try {
      nativeBridge.nativeSetUdpCallback(callback)
    } catch (error) {
      console.error('Set UDP callback failed: ' + (error as BusinessError).message)
    }
  },
  
  // 发送UDP消息
  sendUdpMessage: function(message: string): number {
    try {
      return nativeBridge.nativeSendUdpMessage(message)
    } catch (error) {
      console.error('Send UDP message failed: ' + (error as BusinessError).message)
      return -1
    }
  }
}

// 导出默认对象
export default NativeBridge
