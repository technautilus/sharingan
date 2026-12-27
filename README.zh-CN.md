# 眼灵 Irisling

[English](README.md) | **简体中文**

眼灵是为 [M5Stack StopWatch](https://docs.m5stack.com/en/core/StopWatch) 写的眼睛引擎：这个固件把手表的圆屏变成一只活的眼睛。手指可以转动它，点一下它会发动瞳力，没人碰的时候它会自己看来看去。

手表里有哪些眼睛，由**组合包**决定。默认的组合包是写轮眼，有《火影忍者》和《博人传》里的 27 只眼睛。[其他组合包](main/apps/app_eyes/packs/README.md)（英文）里有《鬼灭之刃》《电锯人》《死神》《海贼王》里的名眼，以及《火影忍者》里的更多眼睛。你也可以[做一只自己的眼睛](#做一只自己的眼睛)。引擎本身不涉及任何一只具体的眼睛。

**[在浏览器里看活的眼睛](https://yunho7687.github.io/irisling/)：** 运行的就是手表的代码，有全部组合包，还有一个编辑器可以做自己的眼睛。不需要手表。

<p align="center"><img src="docs/images/alive.gif" width="300" alt="圆屏上鼬的眼睛：第一次眨眼、瞥向一旁、睁大、图案转一圈、出现一瞬间的重影，然后平静下来"></p>

眼睛没有任何一部分是预先存好的图片或动画。屏幕每刷新一次，手表就重新画一次眼睛，每秒约 59 次。默认组合包在手表上实测，没有一帧迟到，也没有画面撕裂。本页的动画不是拍摄的，而是预览工具在电脑上用固件的绘图代码渲染的，速度与手表上一致。

## 眼睛

这里介绍的是默认组合包。按键、手指和摇晃在每个组合包里作用相同；眼睛、瞳力和变化则各有各的。

<p align="center">
  <img src="docs/images/changes.gif" width="260" alt="十只眼睛依次变化，从一勾玉到带土和卡卡西的万花筒"><br>
  连按九次右键：一只眼睛变成下一只
</p>

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/rest.gif" width="240" alt="静止的三勾玉：第一次眨眼后眼白亮起，然后看来看去"><br>没人碰的时候</td>
    <td align="center"><img src="docs/images/fight.gif" width="240" alt="摇晃手表时，斑的永恒万花筒在各点之间跳动，最后怒视前方并发光"><br>摇晃手表</td>
    <td align="center"><img src="docs/images/rinnegan.gif" width="240" alt="佐助的轮回眼发动瞳力：圆环先收拢，再向外推开，勾玉同时转动"><br>点一下：轮回眼发动瞳力</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/glow.gif" width="240" alt="斑的眼睛睁大并发光，虹膜周围有一圈柔和的红光"><br>点一下：眼睛发光</td>
    <td align="center"><img src="docs/images/negative.gif" width="240" alt="止水的眼睛从瞳孔向外变成负片，然后恢复"><br>瞳力之后，有时出现负片</td>
    <td align="center"><img src="docs/images/blood.gif" width="240" alt="佐助的永恒万花筒流血，两道血从下眼皮流到屏幕边缘"><br>其中三只眼睛有时会流血</td>
  </tr>
</table>

![全部 27 只眼睛和名字](docs/images/eyes.png)

| 操作 | 效果 |
| --- | --- |
| 按**右键** | 下一只眼睛。最后一只之后回到第一只。 |
| 按**左键** | 上一只眼睛。 |
| 绕着中心**滑动** | 眼睛像沉重的转盘一样转动。手指还在动时松开，它会继续转，再慢慢停下。碰一下就停。 |
| **点一下** | 眼睛看向你，发动瞳力。 |
| **摇晃**手表 | 眼睛进入战斗：目光在各点之间跳动，摇得越用力跳得越快。停下后，它会找到你，怒视并发光。 |
| **同时按住两个键** | 回到启动器。 |

**变化。** 两只眼睛之间怎么变，取决于是哪两只。新的勾玉从旧的勾玉里分出来；三勾玉先收拢，再甩开成万花筒；兄弟的图案从边缘转进来，与自己的图案合成永恒万花筒；轮回眼用波纹把旧的颜色推出去。往回变时，过程正好相反。

**活的眼睛。** 没人碰时，图案先静止 2 到 5 秒，然后眨一下眼，从这时起就是一只带眼皮的完整眼睛。它会眨眼，有时快，有时慢，有时只眨一半；也会瞥向一旁、走神、盯着你看，偶尔自己发光。这不是循环播放：接下来做什么由随机数决定。

**瞳力。** 点一下时（它偶尔也会自己发动），眼睛直视着你，眼皮大致保持原样，或者眯起来，偶尔会睁大。接着瞳力显现：图案转一圈，或者出现一瞬间的重影，或者眼睛发光；轮回眼的圆环则先收拢，再向外推开。有时后面还会再接一种。

结束后，整个画面有时会从瞳孔向外变成负片，片刻后恢复。鼬的万花筒和佐助的两只万花筒有时还会流血，因为它们拥有天照，而天照的代价就是眼睛流血。每次都不完全一样。

一分钟不用，屏幕变暗；用电池时，两分钟后关屏。关屏后的第一次按键只负责唤醒。

## 更多选择

<p align="center"><img src="docs/images/patterns/tanjiro.gif" width="233" alt="一只大眼睛：深红色的虹膜，上半部分近乎黑色，下缘呈锯齿状，瞳孔是白色的，它看来看去，不时眨眼"></p>

一块手表编译时用一个组合包。[组合包的页面](main/apps/app_eyes/packs/README.md)列出了全部组合包、编译方法，以及哪些已经在手表上实测过。

组合包由现成的部分拼成：[眼形](main/apps/app_eyes/styles/README.md)、[性格](main/apps/app_eyes/characters/README.md)、[瞳力效果](main/apps/app_eyes/effects/README.md)、[变化](main/apps/app_eyes/changes/README.md)和[眼睛](tools/eyes/patterns/README.md)。其中许多眼睛与写轮眼无关：它们是其他作品里的名眼，照着动画的画面画成。上面这只是《鬼灭之刃》里灶门炭治郎的眼睛。每个页面都展示了有哪些内容，并说明怎样选用（目前只有英文）。

## 做一只自己的眼睛

**做一只眼睛最快的办法**是用[活眼睛网页](https://yunho7687.github.io/irisling/)里的编辑器（界面是英文）。选一只眼睛，按 *Make it yours*，再改颜色、形状和瞳孔。*For a pull request* 会写出仓库需要的两个文件：眼睛的图案，和只含这一只眼睛的组合包。能选的形状都是仓库里已经画好的；新的形状要自己画。

想加自己的东西，只要新建一个文件；效果和变化还要在同类的旁边加一行。不用改别人的代码。没有手表也能在电脑上看到结果。

| 可以加什么 | 你的文件 | 步骤 |
| --- | --- | --- |
| **一只眼睛：** 图案和颜色。只画一个形状就够了，手表会把它绕着中心重复。 | `tools/eyes/patterns/<name>.py` | [Add an eye](main/apps/app_eyes/README.md#add-an-eye) |
| **一种瞳力效果：** 瞳力的另一种表现。 | `main/apps/app_eyes/effects/<name>.h` | [Add an effect](main/apps/app_eyes/README.md#add-an-effect) |
| **一种变化：** 一只眼睛怎样变成另一只。 | `main/apps/app_eyes/changes/<name>.h` | [Add a change](main/apps/app_eyes/README.md#add-a-change) |
| **一种眼形：** 轮廓、眼皮、眼白和阴影，还可以加上眼线和眼睛周围的肤色。只有数字，没有代码。 | `main/apps/app_eyes/styles/<name>.h` | [Make a style](main/apps/app_eyes/README.md#make-a-style) |
| **一种性格：** 多久眨眼、瞥视、凝视、发光，动作多快。只有数字，没有代码。 | `main/apps/app_eyes/characters/<name>.h` | [Make a character](main/apps/app_eyes/README.md#make-a-character) |
| **一个组合包：** 手表里有哪些眼睛，用哪种眼形、性格和瞳力；单只眼睛也可以有自己的眼形和性格。只写几个名字，没有代码。 | `main/apps/app_eyes/packs/<name>/pack.h` | [Make a pack](main/apps/app_eyes/packs/README.md#make-a-pack) |

编译和刷进手表的就是一个组合包：手表原本的样子是其中一个，其余的见[组合包列表](main/apps/app_eyes/packs/README.md)（英文）。所以，只想从已有的内容里挑选、配出自己的手表，写一个文件就够了，不用画图。

最小的一只眼睛全部写在 [`example.py`](tools/eyes/patterns/example.py) 里：一片刀刃，绕着瞳孔重复三次。具体步骤的说明目前只有英文。想分享你做的东西，请看 [CONTRIBUTING.md](CONTRIBUTING.md)（英文）。

## 其他应用

固件以 M5Stack 的官方固件为基础，启动器和**设置**来自那里，其他官方应用没有保留。

以前这里还有两个应用，现在搬到了 [m5stack-stopwatch-addons](https://github.com/yunho7687/m5stack-stopwatch-addons)：Talk 把手表变成按住说话的 USB 麦克风，Monitor 显示 Mac 的负载。

## 需要什么

- M5Stack StopWatch Dev Kit（C152 或 C152-V11）：ESP32-S3、16 MB 闪存、8 MB PSRAM、466 x 466 像素的圆形 AMOLED 屏。
- 一根能传数据的 USB-C 线。
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html)、Python 3.8 或更新版本、Git。要自己画眼睛，需要 Python 3.12。

在 macOS 上编译，每次改动也会在 Linux 上[自动检查](CONTRIBUTING.md#the-check-of-a-pull-request)。Windows 还没有试过。

## 编译

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py                 # 把依赖组件下载到 components/，需要几分钟
idf.py -DIDF_TARGET=esp32s3 build      # 在已激活 ESP-IDF 的终端里运行
```

目录的路径里不能有空格，否则 M5GFX 无法编译。

如果组件管理器说找不到某个组件，而环境变量 `IDF_COMPONENT_LOCAL_STORAGE_URL` 又有值，请先 unset 它，再重新编译。ESP-IDF 的安装程序可能把它指向一个组件不全的本地镜像。

## 烧录

连接手表，找到它的串口：macOS 用 `ls /dev/cu.usbmodem*`，Linux 用 `ls /dev/ttyACM*`，Windows 看设备管理器。用它替换下面的 `PORT`。

**先备份手表里现有的内容。** 只有这样才能完全恢复到现在的状态。下面的命令读出整个闪存：

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

这个文件包含手表保存的一切，也包括 Wi-Fi 密码。不要分享给别人。

然后烧录：

```bash
idf.py -p PORT flash
```

手表开机后先进入启动器，在那里打开 **Irisling**（眼灵）。无论编译的是哪个组合包，应用目前都用默认组合包的图标。

原来的设置会保留。不要用 `erase-flash`，它会删掉这些设置。

**WorkOS init() 大会发的胸牌是例外。** 它是同一款手表，但闪存的分区不同。我们没有试过胸牌里的个人资料能不能保留下来：请先按上面的方法做好备份。

如果找不到手表，按住电源键约 2 秒，直到绿灯亮起再松开，手表就进入下载模式。如果手表里还是旧版固件，请先退出 Talk 和 Monitor：它们自己占用 USB 口。

最简单的退路是 M5Stack 的官方固件：[他们的教程](https://docs.m5stack.com/zh_CN/guide/restore_factory/stopwatch)用 M5Burner 把它重新写进手表，随时都可以，也不需要备份。之后手表就像新的一样，原来的设置不会保留。

如果要恢复自己的备份：

```bash
esptool.py --chip esp32s3 -p PORT write_flash \
  --flash_mode keep --flash_freq keep --flash_size keep 0 factory-backup.bin
```

## 代码结构

| 目录 | 内容 |
| --- | --- |
| [`main/apps/app_eyes/`](main/apps/app_eyes) | 眼睛本身，在启动器里叫 Irisling。`engine/` 是引擎，负责画眼睛、让它活起来，不涉及任何一只具体的眼睛。`packs/`、`styles/`、`characters/`、`effects/` 和 `changes/` 是内容，也就是手表显示什么。旁边的文件是手表上的前端。[它的说明](main/apps/app_eyes/README.md)介绍各个组件，以及怎样添加眼睛、效果、变化、眼形、性格和组合包。 |
| `main/apps/app_launcher/`、`app_setup/`、`common/` | 启动器、设置，以及各应用共用的部分。 |
| `main/hal/` | 硬件：显示、触摸、按键、声音、运动传感器、电源。`direct_display.h` 直接快速写屏，画面不撕裂。 |
| [`main/assets/`](main/assets/README.md) | 字体、图标和开机声音。 |
| `tests/` | 在电脑上运行的测试。 |
| `tools/` | 眼睛的图案（`eyes/`）、用手表自己的代码在电脑上画出屏幕的预览工具、活眼睛的网页（`eyes_web/`），以及生成字体和图标的脚本。 |
| `web/` | 将来用浏览器直接安装现成固件的网页，由 `tools/make_site.py` 生成。还没有在手表上试过，也没有公开。 |

没有手表也能看到活的眼睛，也可以修改它。在任何浏览器里打开[活眼睛网页](https://yunho7687.github.io/irisling/)，就能看到手表上的眼睛：点它、拖它、摇它。它的源码在 [`tools/eyes_web`](tools/eyes_web/README.md)。下面的命令把默认组合包的眼睛和它们之间的变化画成 PNG 文件。一起编译出来的 `gaze_preview` 可以把活的眼睛录成动画：

```bash
python3 fetch_repos.py mooncake-ui      # 只需一次
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja
cmake --build build/eyes_preview --target eyes_preview gaze_preview
build/eyes_preview/eyes_preview build/eyes_preview/out
```

需要 CMake、Ninja、zlib 和支持 C++20 的编译器，不需要 ESP-IDF。去掉 `--target` 会把眼睛的测试也一起编译，时间长得多。

`python3 tools/readme_media/make_media.py` 可以重新生成本页的动画，需要 numpy 和 Pillow，要运行几分钟。

## 参与

欢迎报告问题、提想法、提交 pull request，中文或英文都可以。做法和测试方法见 [CONTRIBUTING.md](CONTRIBUTING.md)（英文）。

## 许可

代码使用 [MIT 许可证](LICENSE)，© 2026 Yunho Ding 和 M5Stack Technology CO LTD。

**不属于 MIT 的部分：** 勾玉和八只万花筒的图形，是根据 ShounenSuki 和 Ju gatsu mikka 在 Wikimedia Commons 上的图画制作的，使用 [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/deed.zh-hans)。本页上这些眼睛的图片和启动器图标也一样。[THIRD_PARTY.md](THIRD_PARTY.md) 列出了这些图画，以及用到的字体和库各自的许可证。

这是一个粉丝出于兴趣做的个人小项目，与 M5Stack 以及《火影忍者》《博人传》和其他作品的权利人都没有关系，也没有得到他们的认可；名称和设计归权利人所有。

## 致谢

感谢 M5Stack 开放[原版固件的源码](https://github.com/m5stack/M5StopWatch-UserDemo)，也感谢为它做过贡献的人：Simon J. Stuart（亮屏时关闭电源灯、PlatformIO 支持）和 Rui Xu（Wi-Fi 设置）。
