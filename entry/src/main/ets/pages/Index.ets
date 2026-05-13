/**
 * Index.ets
 * 主界面 - RK2206智慧教室监控系统
 * 显示人数、温度、设备状态
 * 手动控制继电器
 */

import { NativeBridge } from '../native/NativeBridge'
import router from '@ohos.router'

@Entry
@Component
struct Index {
  @State personCount: number = 0
  @State phoneDetected: boolean = false
  @State temperature: number = 0.0
  @State humidity: number = 0.0
  @State acOn: boolean = false
  @State lightOn: boolean = false
  @State showMessage: boolean = false
  @State messageText: string = ""

  // 生命周期：页面构建时
  aboutToAppear() {
    this.showMessage = false
  }

  // 测试蜂鸣器
  testBuzzer() {
    NativeBridge.testBuzzer(3000)
    this.showMessage = true
    this.messageText = "蜂鸣器测试中..."
    setTimeout(() => {
      this.showMessage = false
    }, 3000)
  }

  // 手动控制空调
  toggleAc() {
    this.acOn = !this.acOn
    NativeBridge.controlRelay(0, this.acOn)
    if (this.acOn) {
      this.showMessage = true
      this.messageText = "空调已开启"
    } else {
      this.showMessage = true
      this.messageText = "空调已关闭"
    }
    setTimeout(() => {
      this.showMessage = false
    }, 2000)
  }

  // 手动控制灯光
  toggleLight() {
    this.lightOn = !this.lightOn
    NativeBridge.controlRelay(1, this.lightOn)
    if (this.lightOn) {
      this.showMessage = true
      this.messageText = "灯光已开启"
    } else {
      this.showMessage = true
      this.messageText = "灯光已关闭"
    }
    setTimeout(() => {
      this.showMessage = false
    }, 2000)
  }

  // 构建UI
  build() {
    Column() {
      // 标题
      Text('智慧教室监控系统')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 20, bottom: 20 })
        .textAlign(TextAlign.Center)

      // 显示消息
      if (this.showMessage) {
        Text(this.messageText)
          .fontSize(16)
          .fontColor('#00FF00')
          .backgroundColor('#333333')
          .padding(10)
          .borderRadius(5)
          .margin({ bottom: 15 })
      }

      // 人数统计
      Row() {
        Text('人数统计: ')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
        Text(`${this.personCount}人`)
          .fontSize(18)
          .fontColor(this.personCount > 20 ? '#FF0000' : '#0000FF')
      }
      .width('90%')
      .height(50)
      .justifyContent(FlexAlign.SpaceBetween)
      .padding(10)
      .backgroundColor('#EEEEEE')
      .borderRadius(10)
      .margin({ bottom: 10 })

      // 手机检测状态
      Row() {
        Text('手机检测: ')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
        Text(this.phoneDetected ? '检测到' : '未检测')
          .fontSize(18)
          .fontColor(this.phoneDetected ? '#FFA500' : '#808080')
      }
      .width('90%')
      .height(50)
      .justifyContent(FlexAlign.SpaceBetween)
      .padding(10)
      .backgroundColor('#EEEEEE')
      .borderRadius(10)
      .margin({ bottom: 10 })

      // 温度显示
      Row() {
        Text('温度: ')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
        Text(`${this.temperature.toFixed(1)}°C`)
          .fontSize(18)
          .fontColor(this.temperature > 28 ? '#FF0000' : '#00FF00')
      }
      .width('90%')
      .height(50)
      .justifyContent(FlexAlign.SpaceBetween)
      .padding(10)
      .backgroundColor('#EEEEEE')
      .borderRadius(10)
      .margin({ bottom: 10 })

      // 湿度显示
      Row() {
        Text('湿度: ')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
        Text(`${this.humidity.toFixed(1)}%`)
          .fontSize(18)
          .fontColor(this.humidity > 70 ? '#0000FF' : '#808080')
      }
      .width('90%')
      .height(50)
      .justifyContent(FlexAlign.SpaceBetween)
      .padding(10)
      .backgroundColor('#EEEEEE')
      .borderRadius(10)
      .margin({ bottom: 20 })

      // 空调控制按钮
      Button(this.acOn ? '空调: 开' : '空调: 关')
        .width('80%')
        .height(60)
        .fontSize(18)
        .fontWeight(FontWeight.Bold)
        .backgroundColor(this.acOn ? '#00FF00' : '#FF0000')
        .fontColor('#FFFFFF')
        .onClick(() => { this.toggleAc() })
        .margin({ bottom: 15 })

      // 灯光控制按钮
      Button(this.lightOn ? '灯光: 开' : '灯光: 关')
        .width('80%')
        .height(60)
        .fontSize(18)
        .fontWeight(FontWeight.Bold)
        .backgroundColor(this.lightOn ? '#FFD700' : '#808080')
        .fontColor('#FFFFFF')
        .onClick(() => { this.toggleLight() })
        .margin({ bottom: 15 })

      // 测试蜂鸣器按钮
      Button('测试蜂鸣器')
        .width('80%')
        .height(60)
        .fontSize(18)
        .fontWeight(FontWeight.Bold)
        .backgroundColor('#1E90FF')
        .fontColor('#FFFFFF')
        .onClick(() => { this.testBuzzer() })
        .margin({ bottom: 20 })

      // 设备状态显示
      Column() {
        Text('设备状态:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
        Text(`空调: ${this.acOn ? '运行中' : '关闭'}`)
          .fontSize(14)
        Text(`灯光: ${this.lightOn ? '开启' : '关闭'}`)
          .fontSize(14)
        Text(`蜂鸣器: ${NativeBridge.getBuzzerState() ? '鸣响' : '静音'}`)
          .fontSize(14)
      }
      .width('90%')
      .padding(15)
      .backgroundColor('#F5F5F5')
      .borderRadius(10)
      .border({ width: 1, color: '#CCCCCC' })

      // 底部说明
      Text('系统运行中... UDP端口: 8080')
        .fontSize(12)
        .fontColor('#808080')
        .margin({ top: 20 })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F0F0F0')
  }
}
