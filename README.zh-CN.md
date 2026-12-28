# 眼灵 Irisling

[English](README.md) | **简体中文** | [日本語](README.ja.md)

眼灵是 [M5Stack StopWatch](https://docs.m5stack.com/en/core/StopWatch) 的固件，在手表的圆屏上绘制一只会动的眼睛，由一个引擎和多个眼睛包组成。

<p align="center"><img src="docs/images/alive.gif" width="300" alt="圆屏上鼬的眼睛：眨眼，瞥向一旁，花纹转了一圈，画面短暂变成负片"></p>

- 画面由手表实时绘制，每秒 59 帧；场景太重时，稳定在每秒 30 帧。不使用预存的图片或视频。眼睛以数字的形式存在一个文件里，即包。
- 眼睛会眨眼、移动目光，并对按键、触摸和摇晃作出反应。
- 同一份代码也在浏览器里运行：[yunho7687.github.io/irisling](https://yunho7687.github.io/irisling/?lang=zh)。

## 眼睛

默认的包是 [`uchiha`](main/apps/app_eyes/packs/uchiha/README.md)，包含《火影忍者》的 27 只眼睛，从一勾玉到轮回眼。其他包收录《火影忍者》和其他作品的眼睛。每个包各举一只：

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/gallery/uchiha.gif" width="200" alt="带土和卡卡西的万花筒（动图）"><br><a href="main/apps/app_eyes/packs/uchiha/README.md">带土和卡卡西</a><br>火影忍者</td>
    <td align="center"><img src="docs/images/gallery/kimetsu.gif" width="200" alt="炭治郎的眼睛（动图）"><br><a href="main/apps/app_eyes/packs/kimetsu/README.md">炭治郎</a><br>鬼灭之刃</td>
    <td align="center"><img src="docs/images/gallery/chainsaw.gif" width="200" alt="玛奇玛的眼睛（动图）"><br><a href="main/apps/app_eyes/packs/chainsaw/README.md">玛奇玛</a><br>电锯人</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/gallery/espada.gif" width="200" alt="乌尔奇奥拉的眼睛（动图）"><br><a href="main/apps/app_eyes/packs/espada/README.md">乌尔奇奥拉</a><br>死神</td>
    <td align="center"><img src="docs/images/gallery/hollow.gif" width="200" alt="虚化一护的眼睛（动图）"><br><a href="main/apps/app_eyes/packs/hollow/README.md">虚化一护</a><br>死神</td>
    <td align="center"><img src="docs/images/gallery/grandline.gif" width="200" alt="鹰眼米霍克的眼睛（动图）"><br><a href="main/apps/app_eyes/packs/grandline/README.md">鹰眼米霍克</a><br>海贼王</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/gallery/byakugan.gif" width="200" alt="白眼（动图）"><br><a href="main/apps/app_eyes/packs/byakugan/README.md">雏田和宁次</a><br>火影忍者</td>
    <td align="center"><img src="docs/images/gallery/naruto.gif" width="200" alt="鸣人自己的眼睛（动图）"><br><a href="main/apps/app_eyes/packs/naruto/README.md">鸣人</a><br>火影忍者</td>
    <td align="center"><img src="docs/images/gallery/orochimaru.gif" width="200" alt="大蛇丸的眼睛（动图）"><br><a href="main/apps/app_eyes/packs/orochimaru/README.md">大蛇丸</a><br>火影忍者</td>
  </tr>
</table>

- **引擎**：绘制眼睛，控制眼睛的动作，读取按键、手指和运动传感器。引擎里不包含任何具体的眼睛。
- **包**：列出一块手表有哪些眼睛，并设定它们的眼形、性格、瞳力和切换方式。

一个固件包含一个包，在编译时指定。

### 眼睛列表

<!-- The list of the eyes, made by `python3 tools/readme_media/make_media.py list`: do not change it here. -->
<table>
  <tr>
    <td><b>火影忍者</b><br><a href="main/apps/app_eyes/packs/uchiha/README.md">uchiha</a></td>
    <td width="400"><img src="docs/images/eyes/uchiha.png" width="372" alt="uchiha 包里的眼睛"></td>
    <td>一勾玉（佐助）、二勾玉（佐助）、三勾玉（佐助）、鼬、佐助、佐助（永恒）、佐良娜、富岳、止水、带土和卡卡西、信、治里、南贺、雷、巴鲁、无名、因陀罗、泉奈、斑、斑（永恒）、长门和斑、佐助（轮回眼）、桃式、桃式（金色）、浦式、浦式（蓝色）、辉夜</td>
  </tr>
  <tr>
    <td><b>火影忍者</b><br><a href="main/apps/app_eyes/packs/byakugan/README.md">byakugan</a></td>
    <td width="400"><img src="docs/images/eyes/byakugan.png" width="250" alt="byakugan 包里的眼睛"></td>
    <td>白眼（日向雏田）、白眼·开（日向宁次）、转生眼（大筒木舍人）、净眼（漩涡博人）</td>
  </tr>
  <tr>
    <td><b>火影忍者</b><br><a href="main/apps/app_eyes/packs/gaara/README.md">gaara</a></td>
    <td width="400"><img src="docs/images/eyes/gaara.png" width="58" alt="gaara 包里的眼睛"></td>
    <td>我爱罗</td>
  </tr>
  <tr>
    <td><b>火影忍者</b><br><a href="main/apps/app_eyes/packs/naruto/README.md">naruto</a></td>
    <td width="400"><img src="docs/images/eyes/naruto.png" width="250" alt="naruto 包里的眼睛"></td>
    <td>鸣人、鸣人（九尾）、鸣人（仙人模式）、鸣人（六道仙人模式）</td>
  </tr>
  <tr>
    <td><b>火影忍者</b><br><a href="main/apps/app_eyes/packs/orochimaru/README.md">orochimaru</a></td>
    <td width="400"><img src="docs/images/eyes/orochimaru.png" width="122" alt="orochimaru 包里的眼睛"></td>
    <td>大蛇丸、春野樱</td>
  </tr>
  <tr>
    <td><b>死神</b><br><a href="main/apps/app_eyes/packs/espada/README.md">espada</a></td>
    <td width="400"><img src="docs/images/eyes/espada.png" width="122" alt="espada 包里的眼睛"></td>
    <td>乌尔奇奥拉、乌尔奇奥拉（第二阶段）</td>
  </tr>
  <tr>
    <td><b>死神</b><br><a href="main/apps/app_eyes/packs/hollow/README.md">hollow</a></td>
    <td width="400"><img src="docs/images/eyes/hollow.png" width="122" alt="hollow 包里的眼睛"></td>
    <td>虚化一护、葛力姆乔</td>
  </tr>
  <tr>
    <td><b>电锯人</b><br><a href="main/apps/app_eyes/packs/chainsaw/README.md">chainsaw</a></td>
    <td width="400"><img src="docs/images/eyes/chainsaw.png" width="58" alt="chainsaw 包里的眼睛"></td>
    <td>玛奇玛</td>
  </tr>
  <tr>
    <td><b>鬼灭之刃</b><br><a href="main/apps/app_eyes/packs/kimetsu/README.md">kimetsu</a></td>
    <td width="400"><img src="docs/images/eyes/kimetsu.png" width="250" alt="kimetsu 包里的眼睛"></td>
    <td>炭治郎、祢豆子、炼狱、无惨</td>
  </tr>
  <tr>
    <td><b>海贼王</b><br><a href="main/apps/app_eyes/packs/grandline/README.md">grandline</a></td>
    <td width="400"><img src="docs/images/eyes/grandline.png" width="186" alt="grandline 包里的眼睛"></td>
    <td>鹰眼米霍克、伊姆的影子、伊姆</td>
  </tr>
  <tr>
    <td><b>原创设计</b><br><a href="main/apps/app_eyes/packs/nova/README.md">nova</a></td>
    <td width="400"><img src="docs/images/eyes/nova.png" width="58" alt="nova 包里的眼睛"></td>
    <td>新星</td>
  </tr>
</table>
<!-- The end of the list. -->

## 操作

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/key.gif" width="170" alt="三勾玉变成鼬的万花筒，再变成佐助的"><br>按键</td>
    <td align="center"><img src="docs/images/finger.gif" width="170" alt="花纹越转越快，然后自己慢慢停下"><br>拖动</td>
    <td align="center"><img src="docs/images/rinnegan.gif" width="170" alt="轮回眼的圆环先收拢，再向外推开"><br>点击</td>
    <td align="center"><img src="docs/images/fight.gif" width="170" alt="斑的眼睛四处跳动，然后怒视前方并发光"><br>摇晃</td>
  </tr>
</table>

| 操作 | 结果 |
| --- | --- |
| 按右侧按键 | 切换到下一只眼睛 |
| 按左侧按键 | 切换到上一只眼睛 |
| 手指绕屏幕中心拖动 | 转动花纹，松手后继续转动并逐渐停下 |
| 点击屏幕 | 发动瞳力，例如发光、花纹旋转 |
| 摇晃手表 | 进入战斗状态，目光快速跳动 |
| 同时按住两个按键 | 返回启动器 |
| 无操作 | 眨眼、移动目光，偶尔发动瞳力，顺序随机 |

默认包的各种反应见[它的说明页](main/apps/app_eyes/packs/uchiha/README.md#what-it-does)（英文）。

<a name="做一只自己的眼睛"></a>

## 自定义

| 内容 | 文件（除 `tools/` 开头的以外，都在 `main/apps/app_eyes/` 下） |
| --- | --- |
| 花纹、颜色、瞳孔 | `tools/eyes/patterns/<name>.py` |
| 眼皮、眼白、阴影、虹膜大小 | `styles/<name>.h` |
| 性格：眨眼、瞥视、凝视、战斗 | `characters/<name>.h` |
| 瞳力 | `effects/<name>.h` |
| 切换到下一只眼睛的方式 | `changes/<name>.h` |
| 眼睛的选择和顺序 | `packs/<name>/pack.h` |

每一项的步骤和目前不支持的内容见 [What you can make your own](docs/MAKE-IT-YOUR-OWN.md)（英文）。所有修改都可以在电脑上预览。

[网页](https://yunho7687.github.io/irisling/?lang=zh)带有编辑器，可以做一只自己的眼睛：花纹、颜色、瞳孔、眼皮和肤色，点击和摇晃时的反应，怎样眨眼和看向四周，以及怎样变成下一只眼睛。选择一只眼睛，点击“复制并编辑”，修改数值。点击“用来提 pull request”，显示需要提交的文件。

同一个花纹配四种眼形：

<p align="center"><img src="docs/images/shapes.png" width="640" alt="鼬的花纹放在四种眼形里：细长上挑的、圆的、大的、眼白是绿色的"></p>

## 贡献

pull request 分两种：

- **包**：添加或修改眼睛。只包含内容，不改动引擎和默认包。
- **引擎**：添加供包使用的新功能。没有使用新功能的包，外观和速度保持不变。

每只眼睛的行为来自它自己的角色，不照搬别的眼睛。提交眼睛时需要附上[角色档案](CONTRIBUTING.md#what-an-eye-is-reviewed-by)（英文）：角色是谁、只有这只眼睛才有的动作、对操作的反应，以及资料来源。

如果引擎画不出某只眼睛需要的效果，请提交 [issue](https://github.com/yunho7687/irisling/issues) 并附上对应画面的截图，中文或英文均可。规则和检查方法见 [CONTRIBUTING.md](CONTRIBUTING.md#two-kinds-of-pull-request)（英文）。

## 编译和烧录

需要准备：

- M5Stack StopWatch，型号 C152 或 C152-V11
- 支持数据传输的 USB-C 线
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html)

### 编译

在已激活 ESP-IDF 的终端里运行以下命令。目录的路径不能包含空格。

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py
idf.py -DIDF_TARGET=esp32s3 build
```

以上命令编译默认包。编译其他包时，指定包的名字和单独的编译目录：

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
```

默认包已在手表上实测，没有迟到的帧。另有五个包也已实测，同样没有迟到的帧，其中两个的重场景以每秒 30 帧显示；其余的包尚未实测。各包的状态见[包的列表](main/apps/app_eyes/packs/README.md)（英文）。

### 烧录

把 `PORT` 换成手表的串口，例如 macOS 上的 `/dev/cu.usbmodem101`。

1. 备份手表的闪存。只有用这个文件才能完全恢复手表现在的状态。文件里包含 Wi-Fi 密码，不要发给别人。

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

2. 烧录固件。如果包使用了单独的编译目录，命令是 `idf.py -B build/kimetsu -p PORT flash`。

```bash
idf.py -p PORT flash
```

3. 在启动器里打开 **Irisling**。

> [!WARNING]
> - 不要使用 `erase-flash`，它会删除手表的设置。
> - WorkOS init() 大会的胸牌是同一款手表，但闪存分区不同。烧录后其中的个人资料是否保留，尚未测试。没有备份时不要烧录。
> - 本固件只包含 M5Stack 官方固件中的启动器和设置，不包含其他官方应用。

找不到手表、编译出错、恢复原来的固件，见[编译和烧录（详细版）](docs/FLASH.zh-CN.md)。

## 文档

- [工作原理](docs/ARCHITECTURE.zh-CN.md)：架构说明，附图
- [预览](docs/PREVIEW.md)（英文）：在电脑上生成眼睛的图片和影片
- [包](main/apps/app_eyes/packs/README.md)（英文）：编译、制作和测量一个包
- [应用说明](main/apps/app_eyes/README.md)（英文）：应用的各个部分，以及如何添加
- [AGENTS.md](AGENTS.md)（英文）：给 AI 助手的说明

## 许可

代码使用 [MIT 许可证](LICENSE)，© 2026 Yunho Ding 和 M5Stack Technology CO LTD。

**不属于 MIT 的部分：** 勾玉和八只万花筒的图形。它们根据 ShounenSuki 和 Ju gatsu mikka 在 Wikimedia Commons 上的图制作，使用 [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/deed.zh-hans) 许可。这些眼睛的图片和启动器图标使用同样的许可。全部来源、字体和库见 [THIRD_PARTY.md](THIRD_PARTY.md)。

本项目是粉丝作品，与 M5Stack、《火影忍者》《博人传》及其他作品的权利人没有关系，也未获得他们的认可。名称和设计归各自的权利人所有。

## 贡献者

此处列出参与眼灵开发的人。原版固件及其作者列在[致谢](#致谢)里。

| 名字 | 贡献 |
| --- | --- |
| <img src="https://github.com/yunho7687.png?size=64" width="32" align="middle" alt=""> [yunho7687](https://github.com/yunho7687) | 作者和维护者 |
| <img src="https://github.com/ArcueidShiki.png?size=64" width="32" align="middle" alt=""> [ArcueidShiki](https://github.com/ArcueidShiki) | 包 [`nova`](main/apps/app_eyes/packs/nova/README.md) 和效果 [Twinkle](main/apps/app_eyes/effects/README.md#twinkle)（[#7](https://github.com/yunho7687/irisling/pull/7)） |

## 致谢

- M5Stack：[原版固件的源码](https://github.com/m5stack/M5StopWatch-UserDemo)
- Simon J. Stuart：原版固件中亮屏时关闭电源灯的功能，以及对 PlatformIO 的支持
- Rui Xu：原版固件的 Wi-Fi 设置
