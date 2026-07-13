# OLED Dino Game

在 ESP32-S3 与 128×64 SSD1306 OLED 上运行的迷你小恐龙跳跃游戏，使用开发板自带的 BOOT 键操作，不需要额外按钮。

## 功能

- 约 30 FPS 的单色像素动画
- BOOT 键启动、跳跃和重新开始
- 25 ms 按键消抖
- 随分数逐渐提高的游戏速度
- 随机宽度、高度和间距的障碍物
- 当前分数与本次上电期间的最高分

## 硬件

- ESP32-S3 N16R8 开发板
- 0.96 英寸 SSD1306 OLED，128×64，I2C 四针
- 四根杜邦线

## 接线

| OLED | ESP32-S3 |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 8 |
| SCL | GPIO 9 |

游戏使用板载 BOOT 键 GPIO0，不需要连接外部按钮。

## Arduino 环境

安装以下组件：

- ESP32 Arduino Core
- Adafruit GFX Library
- Adafruit SSD1306
- Adafruit BusIO

参考开发板配置：

| 选项 | 设置 |
| --- | --- |
| Board | ESP32S3 Dev Module |
| Flash Size | 16MB |
| PSRAM | OPI PSRAM |
| USB CDC On Boot | Disabled |
| Upload Speed | 115200 |

## 编译与上传

1. 使用 Arduino IDE 打开 `OLEDDinoGame/OLEDDinoGame.ino`。
2. 按照上表选择开发板配置与串口。
3. 点击 Verify 完成编译。
4. 点击 Upload 写入开发板。

如果上传失败，请关闭串口监视器，并保持上传速度为 `115200`。

## 操作

- 开始界面：按 BOOT 开始游戏。
- 游戏中：按 BOOT 跳跃。
- 游戏结束：按 BOOT 重新开始。

最高分保存在内存中，开发板断电或复位后会清零。

## 许可证

本项目使用 MIT License。
