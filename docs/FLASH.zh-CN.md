# 编译和烧录（详细版）

[English](FLASH.md) | **简体中文** | [日本語](FLASH.ja.md)

简短的步骤在 [README](../README.zh-CN.md#编译和烧录) 里。这一页把可能遇到的问题也写上了，还有两种恢复原样的办法。

## 需要什么

- 一块 M5Stack StopWatch Dev Kit，C152 或 C152-V11 都行。
- 一根能传数据的 USB-C 线。有些线只能充电。
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html)、Python 3.8 或更新版本、Git。想自己画眼睛，要用 Python 3.12。

平时在 macOS 上编译，每次改动也会在 Linux 上自动编译一遍。Windows 还没人试过；你要是试了，不管成没成，都欢迎开个 issue 说一声。

## 编译

在已经激活 ESP-IDF 的终端里：

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py                 # 把依赖组件下载到 components/，要几分钟
idf.py -DIDF_TARGET=esp32s3 build
```

这样编出来的是写轮眼。想要别的包，写上它的名字，再给它一个单独的编译目录：

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
```

包的名字都在[这一页](../main/apps/app_eyes/packs/README.md#build-a-pack)（英文），换眼形、换性格的办法也在那里。

**编译不过？**

- 目录的路径里不能有空格，否则 M5GFX 编译不了。
- 组件管理器说找不到某个组件，而环境变量 `IDF_COMPONENT_LOCAL_STORAGE_URL` 又有值：先 unset 它，再编译一次。ESP-IDF 的安装程序可能把它指向了一个组件不全的本地镜像。

## 找到手表

连上手表，看看它的串口叫什么。下面命令里的 `PORT` 都换成它。

| | |
| --- | --- |
| macOS | `ls /dev/cu.usbmodem*` |
| Linux | `ls /dev/ttyACM*` |
| Windows | 设备管理器 |

**找不到？** 按住电源键约 2 秒，绿灯一亮就松手，手表就进了下载模式。

如果手表里还是这个固件的旧版本，串口可能正被它自己占着：先退出 Talk 和 Monitor 这两个应用。

## 先备份

想让手表一点不差地回到现在的样子，只能靠这个备份。下面的命令把整个闪存读出来：

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

手表存过的东西全在这个文件里，包括 Wi-Fi 密码，别发给别人。

**WorkOS init() 大会的胸牌**也是这款手表，但闪存分区不一样。里面的个人资料能不能保住，我们没试过。没有备份，就先别刷。

## 烧录

```bash
idf.py -p PORT flash
```

用了单独的编译目录，这里也要写上：`idf.py -B build/kimetsu -p PORT flash`。

手表开机后先到启动器，在那里打开 **Irisling**。不管装的是哪个包，图标目前都是写轮眼。

原来的设置会留着。别用 `erase-flash`，它会把设置删掉。

## 恢复原样

**省事的办法：刷回 M5Stack 的官方固件。** 照[官方教程](https://docs.m5stack.com/zh_CN/guide/restore_factory/stopwatch)用 M5Burner 刷就行，随时都可以，也用不着备份。刷完手表像新的一样，原来的设置就没有了。

**一点不差的办法：写回自己的备份。**

```bash
esptool.py --chip esp32s3 -p PORT write_flash \
  --flash_mode keep --flash_freq keep --flash_size keep 0 factory-backup.bin
```

## 手表里还有什么

启动器和**设置**来自 M5Stack 的官方固件，官方的其他应用这里没有。

以前这里还有两个应用，现在搬到了 [m5stack-stopwatch-addons](https://github.com/yunho7687/m5stack-stopwatch-addons)：Talk 把手表变成按住说话的 USB 麦克风，Monitor 显示 Mac 的负载。
