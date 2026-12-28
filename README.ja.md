# Irisling

[English](README.md) | [简体中文](README.zh-CN.md) | **日本語**

[M5Stack StopWatch](https://docs.m5stack.com/ja/core/StopWatch) 用のファームウェアです。腕時計の丸い画面に、動く目を描画します。1 つのエンジンと、目を収めた複数のパックで構成されています。

<p align="center"><img src="docs/images/alive.gif" width="300" alt="丸い画面に映るうちはイタチの目。まばたきをし、横を見て、模様が一回転し、画面が一瞬ネガになる"></p>

- 画面は腕時計がその場で毎秒 59 コマ描画します。重すぎる場面では、一定の毎秒 30 コマになります。保存済みの画像や動画は使いません。目は、パックという 1 つのファイルに数値として入っています。
- 目はまばたきをし、視線を動かし、ボタン、タッチ、振る操作に反応します。
- 同じコードがブラウザーでも動きます：[yunho7687.github.io/irisling](https://yunho7687.github.io/irisling/?lang=ja)

## 目

標準のパックは [`uchiha`](main/apps/app_eyes/packs/uchiha/README.md) です。『NARUTO -ナルト-』と『BORUTO -ボルト-』の目を、一つ巴の写輪眼から輪廻眼まで 27 種類収録しています。ほかのパックには、同じ作品と別の作品の目があります。各パックから 1 つずつ示します。

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/gallery/uchiha.gif" width="200" alt="オビトとカカシの万華鏡写輪眼（アニメーション）"><br><a href="main/apps/app_eyes/packs/uchiha/README.md">オビトとカカシ</a><br>NARUTO -ナルト-</td>
    <td align="center"><img src="docs/images/gallery/kimetsu.gif" width="200" alt="竈門炭治郎の目（アニメーション）"><br><a href="main/apps/app_eyes/packs/kimetsu/README.md">竈門炭治郎</a><br>鬼滅の刃</td>
    <td align="center"><img src="docs/images/gallery/chainsaw.gif" width="200" alt="マキマの目（アニメーション）"><br><a href="main/apps/app_eyes/packs/chainsaw/README.md">マキマ</a><br>チェンソーマン</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/gallery/espada.gif" width="200" alt="ウルキオラの目（アニメーション）"><br><a href="main/apps/app_eyes/packs/espada/README.md">ウルキオラ・シファー</a><br>BLEACH</td>
    <td align="center"><img src="docs/images/gallery/hollow.gif" width="200" alt="一護の内なる虚の目（アニメーション）"><br><a href="main/apps/app_eyes/packs/hollow/README.md">内なる虚（黒崎一護）</a><br>BLEACH</td>
    <td align="center"><img src="docs/images/gallery/grandline.gif" width="200" alt="ミホークの目（アニメーション）"><br><a href="main/apps/app_eyes/packs/grandline/README.md">ジュラキュール・ミホーク</a><br>ONE PIECE</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/gallery/byakugan.gif" width="200" alt="白眼（アニメーション）"><br><a href="main/apps/app_eyes/packs/byakugan/README.md">日向ヒナタと日向ネジ</a><br>NARUTO -ナルト-</td>
    <td align="center"><img src="docs/images/gallery/naruto.gif" width="200" alt="ナルトの目（アニメーション）"><br><a href="main/apps/app_eyes/packs/naruto/README.md">うずまきナルト</a><br>NARUTO -ナルト-</td>
    <td align="center"><img src="docs/images/gallery/orochimaru.gif" width="200" alt="大蛇丸の目（アニメーション）"><br><a href="main/apps/app_eyes/packs/orochimaru/README.md">大蛇丸</a><br>NARUTO -ナルト-</td>
  </tr>
</table>

- **エンジン**：目を描画し、動かし、ボタン、指、モーションセンサーの入力を読み取ります。特定の目は含みません。
- **パック**：腕時計に入れる目を並べ、目の形、性格、瞳力、切り替わり方を指定します。

1 つのファームウェアに入るパックは 1 つです。ビルド時に指定します。

### 目の一覧

<!-- The list of the eyes, made by `python3 tools/readme_media/make_media.py list`: do not change it here. -->
<table>
  <tr>
    <td><b>NARUTO -ナルト-</b><br><a href="main/apps/app_eyes/packs/uchiha/README.md">uchiha</a></td>
    <td width="400"><img src="docs/images/eyes/uchiha.png" width="372" alt="パック uchiha の目"></td>
    <td>一つ巴（サスケ）、二つ巴（サスケ）、三つ巴（サスケ）、うちはイタチ、うちはサスケ、うちはサスケ（永遠の万華鏡）、うちはサラダ、うちはフガク、うちはシスイ、オビトとカカシ、うちはシン、うちはナオリ、うちはナカ、うちはライ、うちはバル、ナナシ、大筒木インドラ、うちはイズナ、うちはマダラ、うちはマダラ（永遠の万華鏡）、長門とマダラ、うちはサスケ（輪廻眼）、大筒木モモシキ、大筒木モモシキ（金色）、大筒木ウラシキ、大筒木ウラシキ（青色）、大筒木カグヤ</td>
  </tr>
  <tr>
    <td><b>NARUTO -ナルト-</b><br><a href="main/apps/app_eyes/packs/byakugan/README.md">byakugan</a></td>
    <td width="400"><img src="docs/images/eyes/byakugan.png" width="250" alt="パック byakugan の目"></td>
    <td>白眼（日向ヒナタ）、白眼・発動（日向ネジ）、転生眼（大筒木トネリ）、浄眼（うずまきボルト）</td>
  </tr>
  <tr>
    <td><b>NARUTO -ナルト-</b><br><a href="main/apps/app_eyes/packs/gaara/README.md">gaara</a></td>
    <td width="400"><img src="docs/images/eyes/gaara.png" width="58" alt="パック gaara の目"></td>
    <td>我愛羅</td>
  </tr>
  <tr>
    <td><b>NARUTO -ナルト-</b><br><a href="main/apps/app_eyes/packs/naruto/README.md">naruto</a></td>
    <td width="400"><img src="docs/images/eyes/naruto.png" width="250" alt="パック naruto の目"></td>
    <td>うずまきナルト、うずまきナルト（九尾）、うずまきナルト（仙人モード）、うずまきナルト（六道仙人モード）</td>
  </tr>
  <tr>
    <td><b>NARUTO -ナルト-</b><br><a href="main/apps/app_eyes/packs/orochimaru/README.md">orochimaru</a></td>
    <td width="400"><img src="docs/images/eyes/orochimaru.png" width="122" alt="パック orochimaru の目"></td>
    <td>大蛇丸、春野サクラ</td>
  </tr>
  <tr>
    <td><b>BLEACH</b><br><a href="main/apps/app_eyes/packs/espada/README.md">espada</a></td>
    <td width="400"><img src="docs/images/eyes/espada.png" width="122" alt="パック espada の目"></td>
    <td>ウルキオラ・シファー、ウルキオラ・シファー（刀剣解放第二階層）</td>
  </tr>
  <tr>
    <td><b>BLEACH</b><br><a href="main/apps/app_eyes/packs/hollow/README.md">hollow</a></td>
    <td width="400"><img src="docs/images/eyes/hollow.png" width="122" alt="パック hollow の目"></td>
    <td>内なる虚（黒崎一護）、グリムジョー・ジャガージャック</td>
  </tr>
  <tr>
    <td><b>チェンソーマン</b><br><a href="main/apps/app_eyes/packs/chainsaw/README.md">chainsaw</a></td>
    <td width="400"><img src="docs/images/eyes/chainsaw.png" width="58" alt="パック chainsaw の目"></td>
    <td>マキマ</td>
  </tr>
  <tr>
    <td><b>鬼滅の刃</b><br><a href="main/apps/app_eyes/packs/kimetsu/README.md">kimetsu</a></td>
    <td width="400"><img src="docs/images/eyes/kimetsu.png" width="250" alt="パック kimetsu の目"></td>
    <td>竈門炭治郎、竈門禰豆子、煉獄杏寿郎、鬼舞辻無惨</td>
  </tr>
  <tr>
    <td><b>ONE PIECE</b><br><a href="main/apps/app_eyes/packs/grandline/README.md">grandline</a></td>
    <td width="400"><img src="docs/images/eyes/grandline.png" width="186" alt="パック grandline の目"></td>
    <td>ジュラキュール・ミホーク、イムの影、イム</td>
  </tr>
  <tr>
    <td><b>オリジナル</b><br><a href="main/apps/app_eyes/packs/nova/README.md">nova</a></td>
    <td width="400"><img src="docs/images/eyes/nova.png" width="58" alt="パック nova の目"></td>
    <td>ノヴァ</td>
  </tr>
</table>
<!-- The end of the list. -->

## 操作

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/key.gif" width="170" alt="三つ巴がイタチの万華鏡写輪眼に変わり、続いてサスケのものに変わる"><br>ボタン</td>
    <td align="center"><img src="docs/images/finger.gif" width="170" alt="目の模様がだんだん速く回り、自然に減速する"><br>ドラッグ</td>
    <td align="center"><img src="docs/images/rinnegan.gif" width="170" alt="輪廻眼の輪が中心に集まり、外へ押し出される"><br>タップ</td>
    <td align="center"><img src="docs/images/fight.gif" width="170" alt="マダラの目の視線があちこちに跳び、最後に正面をにらんで光る"><br>振る</td>
  </tr>
</table>

| 操作 | 結果 |
| --- | --- |
| 右のボタンを押す | 次の目に切り替わる |
| 左のボタンを押す | 前の目に切り替わる |
| 画面の中心のまわりを指でドラッグする | 模様が回る。指を離したあとも回り続け、しだいに止まる |
| 画面をタップする | 瞳力を発動する。発光、模様の回転など |
| 腕時計を振る | 戦闘状態になり、視線がすばやく跳ぶ |
| 両方のボタンを押し続ける | ランチャーに戻る |
| 操作なし | まばたきをし、視線を動かし、ときどき瞳力を発動する。順序はランダム |

標準のパックの反応は[パックのページ](main/apps/app_eyes/packs/uchiha/README.md#what-it-does)（英語）で説明しています。

## カスタマイズ

| 内容 | ファイル（`tools/` で始まるもの以外は `main/apps/app_eyes/` の下） |
| --- | --- |
| 模様、色、瞳孔 | `tools/eyes/patterns/<name>.py` |
| まぶた、白目、影、虹彩の大きさ | `styles/<name>.h` |
| 性格：まばたき、視線、凝視、戦闘 | `characters/<name>.h` |
| 瞳力 | `effects/<name>.h` |
| 次の目への切り替わり方 | `changes/<name>.h` |
| 目の選択と順序 | `packs/<name>/pack.h` |

それぞれの手順と、現在できないことは [What you can make your own](docs/MAKE-IT-YOUR-OWN.md)（英語）にあります。変更はすべてパソコンでプレビューできます。

[ブラウザー版](https://yunho7687.github.io/irisling/?lang=ja)には、自分の目を作るエディターがあります。模様、色、瞳孔、まぶたと肌、タップしたときと振ったときの反応、まばたきと視線の動き、次の目への切り替わりを変更できます。目を選び、「コピーして編集」を押して値を変更します。「プルリクエスト用」を押すと、提出するファイルが表示されます。

同じ模様と 4 種類の目の形：

<p align="center"><img src="docs/images/shapes.png" width="640" alt="イタチの模様を 4 種類の目の形に入れたもの。細長くつり上がった目、丸い目、大きい目、白目が緑色の目"></p>

## 貢献

プルリクエストは 2 種類です。

- **パック**：目を追加または変更します。変更するのはコンテンツだけで、エンジンと標準のパックは変更しません。
- **エンジン**：パックから使える機能を追加します。その機能を使わないパックは、見た目も速度も変わりません。

目の振る舞いはそのキャラクター自身のものにし、ほかの目から流用しません。目を提出するときは[プロフィール](CONTRIBUTING.md#what-an-eye-is-reviewed-by)（英語）を付けます。内容は、誰の目か、その目だけの動き、操作への反応、出典です。

目に必要な表現をエンジンで描画できない場合は、その場面の静止画を添えて [issue](https://github.com/yunho7687/irisling/issues) を作成してください。規則と検査方法は [CONTRIBUTING.md](CONTRIBUTING.md#two-kinds-of-pull-request)（英語）にあります。

## ビルドと書き込み

必要なもの：

- M5Stack StopWatch（C152 または C152-V11）
- データ通信に対応した USB-C ケーブル
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html)（英語）

### ビルド

ESP-IDF を有効にしたシェルで、次のコマンドを実行します。フォルダーのパスに空白を含めることはできません。

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py
idf.py -DIDF_TARGET=esp32s3 build
```

これで標準のパックがビルドされます。ほかのパックをビルドするときは、パックの名前と専用のビルドフォルダーを指定します。

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
```

標準のパックは腕時計で実測済みで、遅れたコマはありませんでした。ほかに五つのパックも実測し、遅れはありませんでした（うち二つは重い場面を毎秒 30 コマで表示）。残りは未測定です。各パックの状態は[パックの表](main/apps/app_eyes/packs/README.md)（英語）にあります。

### 書き込み

`PORT` は腕時計のシリアルポートに置き換えます。macOS では `/dev/cu.usbmodem101` のような名前です。

1. 腕時計のフラッシュをバックアップします。現在の状態を完全に復元できるのは、このファイルだけです。Wi-Fi のパスワードが含まれるため、他人に渡さないでください。

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

2. ファームウェアを書き込みます。専用のビルドフォルダーを使ったパックでは `idf.py -B build/kimetsu -p PORT flash` を実行します。

```bash
idf.py -p PORT flash
```

3. ランチャーで **Irisling** を開きます。

> [!WARNING]
> - `erase-flash` は使わないでください。腕時計の設定が消えます。
> - WorkOS のカンファレンス init() のバッジは同じ腕時計ですが、フラッシュの配置が異なります。書き込み後にプロフィールが残るかどうかは確認していません。バックアップなしで書き込まないでください。
> - このファームウェアに含まれる M5Stack のアプリは、ランチャーと設定だけです。

腕時計が見つからない場合、ビルドに失敗する場合、元のファームウェアに戻す場合は、[ビルドと書き込み（詳細）](docs/FLASH.ja.md)を参照してください。

## ドキュメント

- [Irisling の仕組み](docs/ARCHITECTURE.ja.md)：構成の説明と図
- [プレビュー](docs/PREVIEW.md)（英語）：目の画像と動画をパソコンで作る方法
- [パック](main/apps/app_eyes/packs/README.md)（英語）：パックのビルド、作成、測定
- [アプリのガイド](main/apps/app_eyes/README.md)（英語）：アプリの各部分と、追加の手順
- [AGENTS.md](AGENTS.md)（英語）：AI エージェント向けの説明

## ライセンス

コードは [MIT ライセンス](LICENSE)です。© 2026 Yunho Ding、M5Stack Technology CO LTD。

**MIT の対象外：** 巴の図形と、8 つの万華鏡写輪眼の図形。Wikimedia Commons にある ShounenSuki と Ju gatsu mikka の図をもとにしており、[CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/deed.ja) で提供されます。これらの目の画像とランチャーのアイコンも同じです。すべての出典、フォント、ライブラリは [THIRD_PARTY.md](THIRD_PARTY.md)（英語）にあります。

これはファンによるプロジェクトです。M5Stack、『NARUTO -ナルト-』『BORUTO -ボルト-』、その他の作品の権利者とは関係がなく、承認も受けていません。名称とデザインの権利は、それぞれの権利者にあります。

## コントリビューター

Irisling の開発に参加した人の一覧です。元のファームウェアとその作者は[謝辞](#謝辞)に記載しています。

| 名前 | 内容 |
| --- | --- |
| <img src="https://github.com/yunho7687.png?size=64" width="32" align="middle" alt=""> [yunho7687](https://github.com/yunho7687) | 作者、メンテナー |
| <img src="https://github.com/ArcueidShiki.png?size=64" width="32" align="middle" alt=""> [ArcueidShiki](https://github.com/ArcueidShiki) | パック [`nova`](main/apps/app_eyes/packs/nova/README.md) とエフェクト [Twinkle](main/apps/app_eyes/effects/README.md#twinkle)（[#7](https://github.com/yunho7687/irisling/pull/7)） |

## 謝辞

- M5Stack：[元のファームウェアのソースコード](https://github.com/m5stack/M5StopWatch-UserDemo)
- Simon J. Stuart：元のファームウェアの、画面の点灯中に電源 LED を消す機能と PlatformIO への対応
- Rui Xu：元のファームウェアの Wi-Fi 設定
