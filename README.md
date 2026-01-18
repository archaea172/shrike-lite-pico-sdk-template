# shrike-lite-pico-sdk-template

[shrike-lite](https://github.com/vicharak-in/shrike/tree/main) を pico-sdk で動かすためのテンプレートです。

## 前提
- vscode拡張のpico sdkを使用しています
- uvを使用します

## 使い方
### 1. バイナリファイルを作成
[こちらのページ](https://github.com/vicharak-in/shrike/blob/main/docs/generating_your_first_bitstream.md) に従ってバイナリファイルを作成します。

### 2. ヘッダーファイルに変換
1. 上の手順のプロジェクトの`ffpga/build/bitstream/` にある `FPGA_bitstream_MCU.bin` を、このプロジェクトの `assets/` にコピーします。
2. 次のコマンドでヘッダーに変換します。

windows
```
uv run .\scripts\bin_to_header.py .\assets\FPGA_bitstream_MCU.bin
```

### 3. src/main.cpp を調整
生成したヘッダーを使うように `src/main.cpp` を編集し、pico-sdk でビルドします。
