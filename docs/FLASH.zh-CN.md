# 编译和烧录（详细版）

[English](FLASH.md) | **简体中文** | [日本語](FLASH.ja.md)

简短的步骤见 [README](../README.zh-CN.md#编译和烧录)。这一页补充可能遇到的问题，以及恢复手表的两种方法。

## 需要准备

- M5Stack StopWatch Dev Kit，型号 C152 或 C152-V11
- 支持数据传输的 USB-C 线。只能充电的线不能使用。
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html)、Python 3.8 或更新版本、Git。绘制眼睛需要 Python 3.12。

固件在 macOS 上编译，每次改动也在 Linux 上自动编译检查。Windows 尚未测试。如果在 Windows 上编译，请用 issue 报告结果。

## 编译

在已激活 ESP-IDF 的终端里运行：

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py                 # 把依赖组件下载到 components/，需要几分钟
idf.py -DIDF_TARGET=esp32s3 build
```

以上命令编译默认包（写轮眼）。编译其他包时，指定包的名字和单独的编译目录：

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
```

包的名字，以及更换眼形和性格的编译方法，见[包的说明页](../main/apps/app_eyes/packs/README.md#build-a-pack)（英文）。

**编译失败时：**

- 目录的路径不能包含空格，否则 M5GFX 无法编译。
- 如果组件管理器找不到某个组件，并且设置了环境变量 `IDF_COMPONENT_LOCAL_STORAGE_URL`，先 unset 它，再重新编译。ESP-IDF 的安装程序可能把它设为一个组件不全的本地镜像。

## 查找串口

连接手表，查看它的串口名称。把以下命令里的 `PORT` 换成这个名称。

| | |
| --- | --- |
| macOS | `ls /dev/cu.usbmodem*` |
| Linux | `ls /dev/ttyACM*` |
| Windows | 设备管理器 |

**找不到串口时：** 按住电源键约 2 秒，绿灯亮起后松开。手表随即进入下载模式。

如果手表里是这个固件的旧版本，串口可能被 Talk 或 Monitor 应用占用。先退出这两个应用。

## 备份

只有用这个备份才能完全恢复手表现在的状态。以下命令读出整个闪存：

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

文件包含手表保存的全部数据，包括 Wi-Fi 密码。不要发给别人。

**WorkOS init() 大会的胸牌**是同一款手表，但闪存分区不同。烧录后其中的个人资料是否保留，尚未测试。没有备份时不要烧录。

## 烧录

```bash
idf.py -p PORT flash
```

如果使用了单独的编译目录，这里也要指定：`idf.py -B build/kimetsu -p PORT flash`。

手表启动后进入启动器。在启动器里打开 **Irisling**。目前所有包的图标都是写轮眼。

手表的设置会保留。不要使用 `erase-flash`，它会删除设置。

## 恢复

**恢复 M5Stack 的官方固件。** 按照[官方教程](https://docs.m5stack.com/zh_CN/guide/restore_factory/stopwatch)用 M5Burner 烧录，不需要备份。手表回到初始状态，原来的设置会丢失。

**写回备份。** 手表完全恢复到备份时的状态：

```bash
esptool.py --chip esp32s3 -p PORT write_flash \
  --flash_mode keep --flash_freq keep --flash_size keep 0 factory-backup.bin
```

## 手表里的其他应用

启动器和**设置**来自 M5Stack 的官方固件。本固件不包含其他官方应用。

原来包含的两个应用已移到 [m5stack-stopwatch-addons](https://github.com/yunho7687/m5stack-stopwatch-addons)。Talk 把手表用作按住说话的 USB 麦克风。Monitor 显示 Mac 的负载。
