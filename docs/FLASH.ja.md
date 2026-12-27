# ビルドと書き込み（詳細）

[English](FLASH.md) | [简体中文](FLASH.zh-CN.md) | **日本語**

短い手順は [README](../README.ja.md#ビルドと書き込み) にあります。このページでは、起こりうる問題への対処と、元に戻す 2 つの方法も説明します。

## 必要なもの

- M5Stack StopWatch Dev Kit（C152 または C152-V11）
- データ通信に対応した USB-C ケーブル。充電専用のケーブルは使えません。
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html)（英語）、Python 3.8 以降、Git。目を自分で描く場合は Python 3.12 が必要です。

ビルドは macOS で行い、変更のたびに Linux でも自動で検査しています。Windows では未確認です。Windows で試した場合は、結果を issue で知らせてください。

## ビルド

ESP-IDF を有効にしたシェルで実行します。

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py                 # コンポーネントを components/ に取得する。数分かかる
idf.py -DIDF_TARGET=esp32s3 build
```

これで標準のパック（写輪眼）がビルドされます。ほかのパックをビルドするときは、パックの名前と専用のビルドフォルダーを指定します。

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
```

パックの名前と、目の形や性格を変えてビルドする方法は[パックのページ](../main/apps/app_eyes/packs/README.md#build-a-pack)（英語）にあります。

**ビルドに失敗する場合**

- フォルダーのパスに空白が含まれていると、M5GFX をビルドできません。空白のないパスに移します。
- コンポーネントマネージャーがコンポーネントを見つけられず、環境変数 `IDF_COMPONENT_LOCAL_STORAGE_URL` が設定されている場合は、unset してからもう一度ビルドします。ESP-IDF のインストーラーが、一部のコンポーネントしかないローカルミラーを設定していることがあります。

## 腕時計のシリアルポートを調べる

腕時計を接続し、シリアルポートの名前を調べます。以下のコマンドの `PORT` をその名前に置き換えます。

| | |
| --- | --- |
| macOS | `ls /dev/cu.usbmodem*` |
| Linux | `ls /dev/ttyACM*` |
| Windows | デバイスマネージャー |

**見つからない場合**：電源ボタンを約 2 秒押し続け、緑の LED が点灯したら離します。腕時計がダウンロードモードになります。

このファームウェアの古い版が入った腕時計では、アプリ Talk または Monitor がポートを使用していることがあります。先にこれらのアプリを終了します。

## バックアップ

現在の状態を完全に復元できるのは、このバックアップだけです。次のコマンドでフラッシュ全体を読み出します。

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

ファイルには、Wi-Fi のパスワードを含め、腕時計に保存されたすべてのデータが入っています。他人に渡さないでください。

**WorkOS のカンファレンス init() のバッジ**は同じ腕時計ですが、フラッシュの配置が異なります。書き込み後にプロフィールが残るかどうかは確認していません。バックアップなしで書き込まないでください。

## 書き込み

```bash
idf.py -p PORT flash
```

専用のビルドフォルダーを使った場合は、ここでも指定します：`idf.py -B build/kimetsu -p PORT flash`

腕時計はランチャーから起動します。ランチャーで **Irisling** を開きます。アイコンは現在、どのパックでも写輪眼です。

腕時計の設定は残ります。`erase-flash` は設定を消すため、使わないでください。

## 元に戻す

**M5Stack の公式ファームウェアに戻す方法。** [公式の手順](https://docs.m5stack.com/ja/guide/restore_factory/stopwatch)に従い、M5Burner で書き込みます。バックアップは不要です。腕時計は初期状態になり、以前の設定は残りません。

**バックアップを書き戻す方法。** バックアップしたときの状態に完全に戻ります。

```bash
esptool.py --chip esp32s3 -p PORT write_flash \
  --flash_mode keep --flash_freq keep --flash_size keep 0 factory-backup.bin
```

## 腕時計に入るほかのアプリ

ランチャーと**設定**は M5Stack のものです。M5Stack のほかのアプリは、このファームウェアに含まれません。

以前含まれていた 2 つのアプリは [m5stack-stopwatch-addons](https://github.com/yunho7687/m5stack-stopwatch-addons) に移りました。Talk は腕時計をプッシュツートーク式の USB マイクにします。Monitor は Mac の負荷を表示します。
