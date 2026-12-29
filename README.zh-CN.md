# Sesh 塞什 · 中古埃及语 ↔ 简体中文

[English](README.md) · **简体中文** · [下载 Sesh](https://github.com/Jeanorochka/AncientEgyptianHieroglyph-ZH/releases/latest)

Sesh 是一款离线词典，支持按语法规则双向翻译短语和简单句。你可以查询象形文字、比较不同释义，也可以查看汉语短语在中古埃及语中的语序。界面可在简体中文和英语之间切换，词义和语法说明均使用简体中文。

![Sesh 展示“我的名字”的象形文字写法及语法分析](docs/sesh.png)

## 安装

在[最新版本](https://github.com/Jeanorochka/AncientEgyptianHieroglyph-ZH/releases/latest)中选择对应系统的文件。安装包已包含 Qt、字体和词典数据，无需安装 Python 或申请 API 密钥。

| 系统 | 格式 | 首次运行 |
| --- | --- | --- |
| Windows x64 | ZIP | 完整解压文件夹，运行其中的 `Sesh.exe`。 |
| macOS 13 及以上 · Apple 芯片和 Intel 处理器 | DMG | 打开磁盘映像，将 Sesh 拖入“应用程序”文件夹。 |
| Linux x86-64 | AppImage | 先执行 `chmod +x Sesh-*-Linux-x86_64.AppImage`，再执行 `./Sesh-*-Linux-x86_64.AppImage`。 |

Windows 版本未签名。macOS 版本仅使用临时签名，未经 Apple 公证。系统可能会显示安全提示。可将下载文件的 SHA-256 摘要与同一版本的 `SHA256SUMS` 核对。Linux 版本面向 Ubuntu 24.04 及兼容系统。若系统没有 FUSE，可在启动命令后加上 `--appimage-extract-and-run`。

## 试译一个短语

在“翻译”中输入**我的名字**，就会看到 **𓂋𓈖𓀀**，转写为 **rn=i**。其中，名词 `rn` 表示“名字”，后缀代词 `=i` 表示所属者是“我”。汉语把“我的”放在“名字”前，中古埃及语把代词接在名词后，因此这里的“的”无需另写一个符号。

| 输入 | 可以观察到的现象 |
| --- | --- |
| 他的房子 | 所属者变为“他”时，名词后的代词也随之变化 |
| 这座房子 | 指示词放在名词后 |
| 你叫什么名字？ | 询问姓名的句式 |
| 我在房子里 | 用介词表示所在的位置 |
| 𓋴𓈖 | 在“词义与语法”中比较“兄弟”和“他们”两种释义 |
| 𓂋𓈖𓀀 | 从象形文字反向译成中文 |

点击双向箭头可交换语言，也可以手动选择原文语言。点击转写即可复制。在“词典”中，可按中文、象形文字、转写、加德纳编号（如 `A1`）或 Unicode 码位（如 `U+13000`）检索。输入的繁体中文会通过本地 OpenCC 数据转换为简体。程序会记住界面语言。

## 如何理解译文

- **词义与语法**列出识别出的结构、词语、说明及其他可能的读法。部分短语会作为一个完整的语法单位显示。
- **〔…〕** 表示仅识别出字形，括号内为符号编号。**⟦…⟧** 表示未识别的内容。
- 目前支持部分所属结构、直接属格、指示词、形容词和简单句式。其余内容会按词典分词匹配。每次翻译最多输入 4096 个 UTF-16 编码单元。

本工具供学习参考。部分词条采用近似写法，收词涉及不同历史时期，同一组符号也可能有多种读法。研究铭文或引用译文时，请结合原文语境核对资料。

[语法规则与适用范围](docs/grammar.md) · [词条来源](data/sources.md) · [第三方声明](THIRD_PARTY.md)

## 编译与测试

需要 CMake 3.21 及以上版本、支持 C++17 的编译器和 Qt 6.8 及以上版本。请安装 Core、Gui、Qml、Quick 和 Quick Controls 2 模块。在仓库根目录执行以下命令。若 CMake 找不到 Qt，请在第一条命令后加上 `-DCMAKE_PREFIX_PATH=/path/to/your/Qt/kit`，并替换为本机的 Qt 路径。

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

CTest 会检查词典和语法规则，并在离屏模式下启动 QML 窗口。[GitHub Actions 工作流](.github/workflows/release.yml)分别构建并检查三个平台的安装包。`main` 分支上的新版本在三项构建均通过后发布。
