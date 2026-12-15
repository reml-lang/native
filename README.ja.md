# Reml の共通 C ライブラリ

[English](README.md) ・ [ビルドと試験（英語）](docs/build.md) ・ [ライセンス](LICENSE)

窓と入力、文字配置、描画、音声、ファイルの保存と監視などを扱う C ライブラリです。各ライブラリを単独で使うことも、必要なものを選んで一緒にビルドすることもできます。Reml コンパイラや IDE は不要です。

## 最初のビルド

Apple Silicon の Mac に開発ツールと CMake 3.24 以降を用意し、リポジトリ直下で実行します。既定の文字配置は Core Text を使うため、追加の SDK は必要ありません。

```sh
cmake -S . -B build/text -DNATIVE_LIBRARIES=textlayout
cmake --build build/text
ctest --test-dir build/text --no-tests=error --output-on-failure
```

## ライブラリを選ぶ

`NATIVE_LIBRARIES` に次の名前を指定します。複数選ぶ場合は `-DNATIVE_LIBRARIES="draw;gpusurface"` のように区切り、構成ごとにビルド先を分けてください。

| 指定名 | 機能 | 必要なもの |
| --- | --- | --- |
| [textlayout](libraries/libtextlayout/README.md) | UTF-8 の行配置とカーソル位置 | OS の文字処理機能 |
| [gpusurface](libraries/libgpusurface/README.md) | ネイティブビューと EGL 描画面の接続 | ANGLE ヘッダー |
| [draw](libraries/libdraw/README.md) | 画素バッファやキャンバスへの描画 | Reskia と自動選択される textlayout |
| [gamehost](libraries/libgamehost/README.md) | フレーム通知、パッド入力、効果音 | OS のフレームワーク |
| [audiohost](libraries/libaudiohost/README.md) | 実機と仮想機器での PCM 入出力 | miniaudio 0.11.26 |
| [audiomix](libraries/libaudiomix/README.md) | 音声のミキシングと WAV 処理 | miniaudio 0.11.26 |
| [windowhost](libraries/libwindowhost/README.md) | 窓の作成と入力イベント | libcocoa |
| [uisurface](libraries/libuisurface/README.md) | メモリ上の描画内容の表示 | libcocoa (macOS 版) |
| [imebridge](libraries/libimebridge/README.md) | テキスト編集と入力メソッドの接続 | libcocoa (macOS 版) |
| [uicomponents](libraries/libuicomponents/README.md) | 部品の配置と描画 | C17 |
| [accessibilitybridge](libraries/libaccessibilitybridge/README.md) | 支援技術への UI 状態の通知 | AccessKit C + libcocoa (macOS 版) |
| [filedialogbridge](libraries/libfiledialogbridge/README.md) | ファイルを開く・保存するダイアログ | libcocoa |
| [atomicwrite](libraries/libatomicwrite/README.md) | ファイルの置換保存 | libcocoa::darwin_files |
| [pathwatch](libraries/libpathwatch/README.md) | 置換後も同じパスを監視 | macOS (kqueue) |

`draw` と `gpusurface` を選ぶと Ganesh 接続もビルドします。音声2件を選ぶと miniaudio の実装を共有します。入力の指定方法は[構成別の手順](docs/build.md)を参照してください。

依存欄は macOS 向けです。各ライブラリの README にある単独ビルドのコマンドは、そのディレクトリで実行します。[移行手順](docs/migration.md) ・ [開発と変更の提案](CONTRIBUTING.md) ・ [非公開報告の状況](SECURITY.md)

## 検証範囲とライセンス

組み合わせ試験は macOS arm64 で実施しました。ほかの環境での統合は未検証です。外部 SDK とビルド済みライブラリは同梱していません。

自作部分には [MIT](LICENSE-MIT) または [Apache-2.0](LICENSE-APACHE) を選べます。第三者の提供物には個別の条件が適用されます。[仮想パッド試験](tests/gamepad.m)は [Reml の試験](https://github.com/reml-lang/reml/blob/45611fef4e2987e9936b62353907e3b9b65cb287/libraries/native/tests/gamepad.m)を使用しています。
