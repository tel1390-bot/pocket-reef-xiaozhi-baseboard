# Pocket Reef · 口袋鱼缸（小凌底板移植版）

把一小缸字符生物放在桌面，也能让它们游进手机。ESP32-S3 + ST7789 彩屏，手机浏览器即可互动，不需要 App 或云服务。

> **本仓库是移植版，适配 XIAOZHI AI BASEBOARD V1 + ESP32-S3-DevKitC-1 N16R8，屏幕引脚已按底板 PCB 固定为 SCK=21 / MOSI=47 / CS=41 / DC=40 / RST=45 / BLK=42。**
>
> **不要使用上游的网页烧录器或 Release 固件**——那是面包板接线（SCK12 / MOSI11 / RST8 / DC9 / CS10），刷到本底板上屏幕不会亮。请下载本仓库 [`firmware/`](firmware/) 下的镜像烧录：

```sh
esptool --chip esp32s3 -b 460800 --before default_reset --after hard_reset write_flash \
  --flash_mode dio --flash_freq 80m --flash_size 16MB 0x0 \
  pocket-reef-v30-xiaozhi-baseboard-merged.bin
```

只更新程序、保留 NVS 中的生物归属时，把 `pocket-reef-v30-xiaozhi-baseboard-app.bin` 刷到 `0x10000`（前提是已经用上面的整片镜像刷过一次，分区表一致）。

**烧录自查**：刷完连上热点，浏览器打开 `http://192.168.4.1/health`，应返回 `"version":"REEF_LINK_STABLE_V31","ui":"V31"`。若仍是 V30，说明烧录没成功（检查 COM 口、按住 BOOT 进入下载模式、确认写的是 `0x10000`）。仓库根目录的 `flash_v31.bat` 是 Windows 一键烧录脚本，双击后输入 COM 口即可。

上游原始项目：[gmchenn-sys/pocket-reef](https://github.com/gmchenn-sys/pocket-reef)。本移植保留上游 MIT 许可与归属。

### 本机适配改动（相对上游）

- 屏幕旋转 `setRotation(2)`：适配底板屏幕安装方向（上游为 `0`，在这块板上上下颠倒；`1` 会让缸底跑到右侧）。
- **BOOT 短按投喂**：点一下 BOOT 即从水面撒 12 颗鱼食，鱼、乌贼、螃蟹会游过去吃掉；长按 2 秒仍是重试 Wi-Fi。投喂只在鱼缸独立运行时生效，跨屏连接时的投喂仍以手机端为准。
- 追食逻辑：离鱼食较远才转向，接近后放开方向恢复随机游动。
- **顶部状态栏**：屏幕左上角显示本地时间（白色 `HH:MM`，字号为 5×7 字体的 2 倍），右上角显示 16×16 天气图标 + 实时温度 + 当日最低-最高温度，例如 `11:30    ☀13℃ 8-20℃`。未收到天气时右上角显示 `WX--`。
- **ESP32 直连天气（推荐）**：浏览器无权读取手机里的天气 App 数据，手机连热点后外网请求也常被系统拦掉。页面"天气与 WiFi"里填入家里 WiFi 名称和密码，ESP32 以 **AP+STA 双模式**工作——`PocketReef` 热点照常给手机连，同时自己连家里 WiFi，用 NTP 校时、按 IP 定位、直接请求 Open-Meteo 取天气（每 10 分钟刷新）。配置存在 ESP32 的 NVS 里，断电不丢。此时手机页面不再推送天气，避免覆盖。
  - ESP32 只做 Wi-Fi 热点、本身没有外网，所以数据由手机网页代取：页面打开时用 IP 定位（`ipwho.is`）取得经纬度，向 Open-Meteo 查询实况和当日高低温，再 POST 到 `/api/ambient` 推送给鱼缸。
  - 时间每 15 秒校准一次，关掉页面后 ESP32 按本地时钟继续走时；天气每 10 分钟刷新并缓存在手机本地，最多使用 6 小时。
  - IP 定位失败时回退到默认坐标（江苏丹阳 32.01, 119.59）；定位结果和天气缓存只存在手机浏览器本地，不上传本仓库或任何自有服务器。
  - 页面菜单行显示 **V31**，反馈区有一行"天气"状态，会显示正在定位 / 正在获取 / 已同步城市温度 / 失败原因。如果菜单行还是"口袋水族箱"（没有 V31），说明浏览器在用缓存的旧页面，关掉标签页重新打开即可（服务端已改为 `no-store` 禁止缓存）。天气出不来最常见的原因是**手机连上 PocketReef 热点后没有外网**：请在手机上保持蜂窝数据开启，或让手机在连热点的同时允许其他网络上网；失败后每 30 秒自动重试。
- **撞壁回头**：鱼缸外沿是实体缸壁，鱼、乌贼、螃蟹游到边界会转身，不再"从左屏出、右屏进"地穿墙。上游原版和手机网页都是穿出后从对面重新进入；本机改为撞壁反弹。
  - 不跨屏时：屏幕四边都是缸壁，前半屏与后半屏的鱼都在自己屏内来回游。
  - 跨屏时：两屏拼成一个长鱼缸，接缝（手机左边缘 ↔ 屏幕右边缘）仍可跨越；拼接后的外壁——**手机右边缘**和 **ESP32 屏左边缘**——是缸壁，撞到就回头。ESP32 端和手机端行为一致。

当前稳定版 **V30 / REEF_LINK_STABLE_V30**，已在 ESP32-S3 N16R8 + 1.54 英寸 ST7789 240×240 上实机验证，手机跨屏连接已确认可持续打开。

![Pocket Reef 手机界面](docs/images/phone-ui.png)

*上图是本项目网页实际运行的截图，使用本地演示数据，非硬件实拍。字符造型与实体屏幕使用同样的像素字形和几何尺寸。*

## 可以做什么

两条一大一小的鱼、简笔小乌贼和白色小螃蟹各自随机游动、避让、吐泡泡，鱼缸底部有摆动的水草。手机端与实体屏幕使用同一套造型。

手机放在实体屏幕**右侧**，连接热点并保持网页前台；靠近时打开左右相接的通道。谁自然游到接缝，谁就跨过去，头部在另一边逐渐出现，尾部通过后才确认归属。手机里的生物游到左侧可以回家。拿开后已完成跨屏的生物留在各自鱼缸，不会被一键拉回。

点击手机上的生物可以让它转身；点击空白处会撒下鱼食，所有手机端生物都能追逐、逐颗吃掉，包括会上来吃食的螃蟹。手机页面采用 Windows 98 风格，全部资源嵌在固件里。

> **靠近判断使用 Wi-Fi RSSI，只是信号强弱估计，不是厘米级触碰传感器。** 满格信号不保证精准测距。手、手机方向、外壳和遮挡都会影响触发；页面里可以记录一个常用摆放位置。

## 硬件与接线

预编译固件仅针对 **ESP32-S3 N16R8（16MB Flash / 8MB OPI PSRAM）** 和 **ST7789 SPI 240×240**。不是通用 ESP32 固件，也不适用于 SSD1306 OLED。屏幕不需要触摸功能，互动发生在手机上。

上游原版接线（面包板 / 独立屏）：

| 屏幕标识 | ESP32-S3 引脚 |
| --- | --- |
| GND | GND |
| VCC | 3V3 |
| BL | 3V3 |
| SCL / SCK | GPIO12 |
| SDA / MOSI | GPIO11 |
| RST | GPIO8 |
| DC | GPIO9 |
| CS | GPIO10 |

本机移植版（XIAOZHI AI BASEBOARD V1 + ESP32-S3-DevKitC-1 N16R8，板载已接好，无需改线）：

| 功能 | GPIO |
| --- | --- |
| 屏幕 SPI MOSI / SDA | 47 |
| 屏幕 SPI SCLK / SCL | 21 |
| 屏幕 CS | 41 |
| 屏幕 DC | 40 |
| 屏幕 RST | 45 |
| 屏幕 BLK 背光 | 42 |
| 按键 BOOT | 0 |
| 指示灯 WS2812 | 48（本固件未使用） |
| 麦克风 INMP441 / 功放 MAX98357A | 本固件未使用 |

断电后接线。BL 与 VCC 可以共用 3V3，GND 必须接 GND；这里的 SDA/SCL 是 **SPI 数据/时钟**，不是 I²C。供电和信号以模块的实际标识为准。

## 直接烧录

1. 按表接好屏幕，用能传数据的 USB 线连接开发板 **UART** 接口与电脑。
2. 电脑 Chrome / Edge 打开 **[烧录页面](https://gmchenn-sys.github.io/pocket-reef/)**，选择串口并安装。首次使用新板可擦除数据；更新现有鱼缸时不要勾选清空数据，以保留生物归属。
3. 烧录后等待启动，手机连接热点 **PocketReef**，密码 **Reef-258614**。
4. 手机 Safari 或其他浏览器打开 **http://192.168.4.1/**，手机放在实体屏幕右侧，网页保持前台。

浏览器烧录需要电脑的 Web Serial 支持；iPhone Safari 用于鱼缸互动，不用于 USB 烧录。不想使用网页烧录，可下载 Release 中的固件包并按 [FLASHING.md](FLASHING.md) 操作。

## 从源码编译

安装 Arduino CLI，使用下列已验证版本：

```sh
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core install esp32:esp32@3.3.10 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli lib install "Adafruit ST7735 and ST7789 Library@1.11.0"
arduino-cli lib install "Adafruit GFX Library@1.12.6" "Adafruit BusIO@1.17.4"
python3 scripts/build.py
```

构建使用 `esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,CDCOnBoot=default`。也可在 Arduino IDE 中打开 `AquariumHome/AquariumHome.ino`，选择 ESP32S3 Dev Module、16MB Flash、OPI PSRAM、USB CDC On Boot Disabled，然后编译上传。发布固件的 SPI / Flash 配置见 `docs/firmware/build-info.json`。

修改网页后先运行 `python3 AquariumHome/bundle_page.py`，再编译。手机端必须刷新页面才能加载新固件中的网页。更换 GPIO、屏幕驱动或尺寸时应自行适配并重新编译。

## 测试与预览

需要 Python 3、Node.js 和 C++17 编译器：

```sh
python3 scripts/test.py
python3 AquariumHome/preview_server.py
```

预览在 `http://127.0.0.1:8765`，十分钟后自动停止。预览服务器有专用模拟端点，**没有编进固件**。测试覆盖像素造型一致、随机游动/避让、逐颗喂食、跨屏拼接、重试幂等、归属保存、信号抖动与连接恢复。

## 常见问题

- **满格但通道关闭：**先区分“鱼缸已连接”和“通道已打开”。V30 会容忍短暂请求丢失；连续约 6 秒没有确认才因失联关闭。确认拿远、切后台或主动暂停另有关闭逻辑。
- **屏幕黑或静止：**先核对供电、GPIO、面包板接触和屏幕型号。无法烧录时按住 BOOT、短按 RST 后松开 BOOT；完成后只按 RST 或断电重插。UART 调试连接可能触发复位。
- **有画面但没有热点：**启动保护可能回退到纯鱼缸。程序运行时按住 BOOT 约 2 秒可以重试 Wi-Fi；不要关闭欠压保护来掩盖供电问题。
- **手机里少了某个生物：**归属保存在开发板 NVS 与浏览器身份中。不要随意清除 Safari 网站数据；清除后不会自动认回旧身份。当前没有云账号找回功能，需要重新初始化时可选择完整擦除安装。
- **能否自动知道手机在哪一侧：**不能。当前固定约定实体屏幕在左、手机在右，RSSI 无法判断方向，也无法保证贴合时的物理像素完全对齐。

更多实现细节见 [技术说明](AquariumHome/README.md)。现有固件不实现 OTA、账号系统、云同步或精确距离传感。

## 开源许可

本项目原创部分采用 [MIT](LICENSE)。Adafruit 字体、Arduino-ESP32、ESP-IDF 等依赖保留各自许可证，见 [第三方说明](THIRD_PARTY_NOTICES.md)。这是独立实现，不是其他创作者的原版源码。
