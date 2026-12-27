# 眼灵 Irisling

[English](README.md) | **简体中文**

把 [M5Stack StopWatch](https://docs.m5stack.com/en/core/StopWatch) 的圆屏变成一只活的眼睛。

<p align="center"><img src="docs/images/alive.gif" width="300" alt="圆屏上鼬的眼睛：眨眼，瞥向一旁，睁大，花纹转了一圈"></p>

它会眨眼、走神、盯着你看。手指一拨，花纹像转盘一样转起来；点一下，它发动瞳力；摇一摇手表，它就进入战斗。

这不是在放视频：每一帧都是手表现场画出来的，一秒 59 帧。

没有手表？**[在浏览器里玩](https://yunho7687.github.io/irisling/)**，跑的是和手表上同一份代码。

## 不只是写轮眼

默认是写轮眼，[27 只](main/apps/app_eyes/packs/uchiha/README.md)，从一勾玉到轮回眼。另外还有这些，都是照着动画画的：

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/gallery/uchiha.gif" width="200" alt="带土和卡卡西的万花筒，会动"><br><a href="main/apps/app_eyes/packs/uchiha/README.md">带土和卡卡西</a><br>火影忍者</td>
    <td align="center"><img src="docs/images/gallery/kimetsu.gif" width="200" alt="炭治郎的眼睛，会动"><br><a href="main/apps/app_eyes/packs/kimetsu/README.md">炭治郎</a><br>鬼灭之刃</td>
    <td align="center"><img src="docs/images/gallery/chainsaw.gif" width="200" alt="玛奇玛的眼睛，会动"><br><a href="main/apps/app_eyes/packs/chainsaw/README.md">玛奇玛</a><br>电锯人</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/gallery/espada.gif" width="200" alt="乌尔奇奥拉的眼睛，会动"><br><a href="main/apps/app_eyes/packs/espada/README.md">乌尔奇奥拉</a><br>死神</td>
    <td align="center"><img src="docs/images/gallery/hollow.gif" width="200" alt="虚化一护的眼睛，会动"><br><a href="main/apps/app_eyes/packs/hollow/README.md">虚化一护</a><br>死神</td>
    <td align="center"><img src="docs/images/gallery/grandline.gif" width="200" alt="鹰眼米霍克的眼睛，会动"><br><a href="main/apps/app_eyes/packs/grandline/README.md">鹰眼米霍克</a><br>海贼王</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/gallery/byakugan.gif" width="200" alt="白眼，会动"><br><a href="main/apps/app_eyes/packs/byakugan/README.md">雏田和宁次</a><br>火影忍者</td>
    <td align="center"><img src="docs/images/gallery/naruto.gif" width="200" alt="鸣人自己的眼睛，会动"><br><a href="main/apps/app_eyes/packs/naruto/README.md">鸣人</a><br>火影忍者</td>
    <td align="center"><img src="docs/images/gallery/orochimaru.gif" width="200" alt="大蛇丸的眼睛，会动"><br><a href="main/apps/app_eyes/packs/orochimaru/README.md">大蛇丸</a><br>火影忍者</td>
  </tr>
</table>

眼灵是“引擎 + 包”。引擎负责画，负责让眼睛活起来，可它连鼬是谁都不知道。眼睛长什么样、什么性格、有什么瞳力，都写在包里。换个包，手表就换了一双眼睛。

### 现在有哪些眼睛

到现在为止，画好的眼睛都在这里，一个包一行。以后来了新的，也会排进来。

<!-- The list of the eyes, made by `python3 tools/readme_media/make_media.py list`: do not change it here. -->
<table>
  <tr>
    <td><b>火影忍者</b><br><a href="main/apps/app_eyes/packs/uchiha/README.md">uchiha</a></td>
    <td width="400"><img src="docs/images/eyes/uchiha.png" width="372" alt="uchiha 包里的眼睛"></td>
    <td>一勾玉、二勾玉、三勾玉、鼬、佐助、佐助（永恒）、佐良娜、富岳、止水、带土和卡卡西、信、治里、南贺、雷、巴鲁、无名、因陀罗、泉奈、斑、斑（永恒）、长门和斑、佐助（轮回眼）、桃式、桃式（金色）、浦式、浦式（蓝色）、辉夜</td>
  </tr>
  <tr>
    <td><b>火影忍者</b><br><a href="main/apps/app_eyes/packs/byakugan/README.md">byakugan</a></td>
    <td width="400"><img src="docs/images/eyes/byakugan.png" width="250" alt="byakugan 包里的眼睛"></td>
    <td>白眼、白眼（发动）、转生眼、净眼</td>
  </tr>
  <tr>
    <td><b>火影忍者</b><br><a href="main/apps/app_eyes/packs/naruto/README.md">naruto</a></td>
    <td width="400"><img src="docs/images/eyes/naruto.png" width="250" alt="naruto 包里的眼睛"></td>
    <td>鸣人、鸣人（九尾）、鸣人（仙人模式）、鸣人（九尾加仙人模式）</td>
  </tr>
  <tr>
    <td><b>火影忍者</b><br><a href="main/apps/app_eyes/packs/orochimaru/README.md">orochimaru</a></td>
    <td width="400"><img src="docs/images/eyes/orochimaru.png" width="58" alt="orochimaru 包里的眼睛"></td>
    <td>大蛇丸</td>
  </tr>
  <tr>
    <td><b>死神</b><br><a href="main/apps/app_eyes/packs/espada/README.md">espada</a></td>
    <td width="400"><img src="docs/images/eyes/espada.png" width="122" alt="espada 包里的眼睛"></td>
    <td>乌尔奇奥拉、葛力姆乔</td>
  </tr>
  <tr>
    <td><b>死神</b><br><a href="main/apps/app_eyes/packs/hollow/README.md">hollow</a></td>
    <td width="400"><img src="docs/images/eyes/hollow.png" width="122" alt="hollow 包里的眼睛"></td>
    <td>虚化一护、乌尔奇奥拉（第二阶段）</td>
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
    <td width="400"><img src="docs/images/eyes/grandline.png" width="58" alt="grandline 包里的眼睛"></td>
    <td>鹰眼米霍克</td>
  </tr>
  <tr>
    <td><b>原创设计</b><br><a href="main/apps/app_eyes/packs/nova/README.md">nova</a></td>
    <td width="400"><img src="docs/images/eyes/nova.png" width="58" alt="nova 包里的眼睛"></td>
    <td>新星</td>
  </tr>
</table>
<!-- The end of the list. -->

## 怎么玩

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/key.gif" width="170" alt="三勾玉变成鼬的万花筒，再变成佐助的"><br><b>按键</b><br>变成下一只眼睛</td>
    <td align="center"><img src="docs/images/finger.gif" width="170" alt="花纹越转越快，然后自己慢慢停下"><br><b>用手指转</b><br>松手还会接着转</td>
    <td align="center"><img src="docs/images/rinnegan.gif" width="170" alt="轮回眼的圆环先收拢，再向外推开"><br><b>点一下</b><br>发动瞳力</td>
    <td align="center"><img src="docs/images/fight.gif" width="170" alt="斑的眼睛四处跳动，然后怒视前方并发光"><br><b>摇一摇</b><br>开打</td>
  </tr>
</table>

不理它也行。它会自己东张西望，看腻了就发呆，偶尔还会自己发动一下瞳力。接下来做什么全看随机数，不是循环播放。

两个键一起按住，就回到启动器。写轮眼还有不少花样，比如有几只会流血，都在[它自己的页面](main/apps/app_eyes/packs/uchiha/README.md#what-it-does)上（英文）。

## 做一只自己的眼睛

先在浏览器里试。打开[网页](https://yunho7687.github.io/irisling/)（界面是英文），挑一只眼睛，按 *Make it yours*，就可以改颜色、花纹和瞳孔，改到哪里，眼睛马上变到哪里。想分享的话，*For a pull request* 会把要交的文件写好。

花纹外面的那只“眼睛”也能换。下面四只用的是同一个花纹，不同的只有外面那些数字：

<p align="center"><img src="docs/images/shapes.png" width="640" alt="鼬的花纹放在四种眼形里：细长上挑的、圆的、大的、眼白是绿色的"></p>

想改得更多，就自己动手写，大多只是在小文件里填数字和名字：画新的花纹，改眼皮和眼白，让它爱犯困或者坐不住，换一种瞳力，换一种变成下一只眼睛的方式。最后用一个包说清楚，这块手表里放哪几只眼睛。这些都能先在电脑上看到效果。

每一样怎么做、哪些现在还做不到，都写在 **[What you can make your own](docs/MAKE-IT-YOUR-OWN.md)**（英文）里。

## 一起来做

pull request 有两种：

- **加一个新的包。** 你喜欢的那只眼睛这里没有？把它画进来。只加内容，别人的眼睛一只都不会变。
- **改进引擎，** 让包能做到更多。没用到新功能的包，样子和以前一样，也不会变慢。

想要的效果现在画不出来，就开个 [issue](https://github.com/yunho7687/irisling/issues)，附上那一幕的截图。它可能就是引擎的下一个新功能。中文英文都可以。细节见 [CONTRIBUTING.md](CONTRIBUTING.md#two-kinds-of-pull-request)（英文）。

## 装到手表上

要准备一块 M5Stack StopWatch（C152 或 C152-V11）、一根能传数据的 USB-C 线，还有 [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html)。

### 编译

在已经激活 ESP-IDF 的终端里运行，目录的路径里不要有空格：

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py
idf.py -DIDF_TARGET=esp32s3 build
```

这样编出来的是写轮眼。想换一个包，就把最后一行改成这样，写上包的名字，再给它一个单独的目录：

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
```

写轮眼在手表上实测过，没有一帧迟到。其他包大多还没测，哪些测过看[这张表](main/apps/app_eyes/packs/README.md)（英文）。

### 烧录

`PORT` 是手表的串口，在 Mac 上类似 `/dev/cu.usbmodem101`。

**先给手表做个备份。** 想一点不差地回到现在的样子，只能靠它。文件里有你的 Wi-Fi 密码，别发给别人。

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

然后烧录，再到启动器里打开 **Irisling**：

```bash
idf.py -p PORT flash
```

如果给包用了单独的目录，就写 `idf.py -B build/kimetsu -p PORT flash`。

> [!WARNING]
> - 千万别用 `erase-flash`，它会把你的设置删掉。
> - WorkOS init() 大会的胸牌也是这款手表，但闪存分区不一样。里面的个人资料能不能保住，我们没试过。没有备份，就先别刷。
> - M5Stack 官方的应用只留下了启动器和设置，别的都不在这个固件里。

找不到手表、编译不过、想换回原来的固件，都看[详细版](docs/FLASH.zh-CN.md)。

## 想看里面

- [它是怎么工作的](docs/ARCHITECTURE.zh-CN.md)：从手指点下去，到屏幕亮起来，有图。
- [在电脑上看眼睛](docs/PREVIEW.md)（英文）：不用手表，也能画成图片、录成动画。
- [给 AI 助手看的](AGENTS.md)（英文）：让你的 AI 先读这一页。

## 许可和感谢

代码用 [MIT 许可证](LICENSE)，© 2026 Yunho Ding 和 M5Stack Technology CO LTD。

**不属于 MIT 的部分：** 勾玉和八只万花筒的图形。它们是照着 ShounenSuki 和 Ju gatsu mikka 在 Wikimedia Commons 上的图做的，用 [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/deed.zh-hans)；这些眼睛的图片和启动器图标也一样。全部来源，连同字体和库，都列在 [THIRD_PARTY.md](THIRD_PARTY.md) 里。

这是粉丝做着玩的小项目，与 M5Stack、《火影忍者》《博人传》和其他作品的权利人都没有关系，也没有得到他们的认可。名称和设计都归他们所有。

感谢 M5Stack 开放[原版固件的源码](https://github.com/m5stack/M5StopWatch-UserDemo)，也感谢给它做过贡献的 Simon J. Stuart（亮屏时关掉电源灯、支持 PlatformIO）和 Rui Xu（Wi-Fi 设置）。
