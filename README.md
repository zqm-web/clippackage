# clippackage

不装 Nuendo，也能把一组声音打成 Nuendo 可以直接拖进工程的剪辑包（`.clippackage`）。

Write Nuendo clip packages (`.clippackage`) without Nuendo: each sound becomes a
track at its own position, ready to drag into a Nuendo project. Unofficial.

## 为什么做这个

用 Reaper、Pro Tools 或别的工具的人，想把一组分层的声音交给用 Nuendo 的设计师，
没有一种能直接带着"哪一层在哪个位置"一起交过去的文件。剪辑包正好是 Nuendo 里装这种
内容的文件，但以前只有 Nuendo 自己能导出。

想法来自 VenusWorkstation 的 VenusContainer Pack（`.vcp`）：把一组声音连同它们的编排
装进一个文件。这个库把同样的想法落到 Nuendo 能直接认的剪辑包上。

## 能做什么

- 每个声音占一条轨，轨名就是声音的名字。
- 每个声音可以设入点（从包的第几秒开始）。
- 声音统一成 24 位立体声，采样率取所给声音里最高的那个。
- 包里带一条所有声音的混音，用作试听。默认是 Ogg Vorbis，和 Nuendo 自己导出的包
  一样；也可以选 WAV。
- 只写不读，没有界面。

## 现状和限制

- 只在 Windows 上的 Nuendo 15 里验证过。
- 包的编号、时间范围和"每段声音从源文件第几个采样点开始放"这一项的数值，取自一个
  Nuendo 导出的包，原样沿用，不做推算。所以：
  - 这个库打出的所有包共用同一个编号；
  - 每个声音都是从头播放，不能只取中间一段；
  - 包里的声音文件名后面带一段由音频内容算出的后缀（例如 `脚步-a68fca0bb1.wav`），
    拖进 Nuendo 后素材名里能看到它。没有这段后缀时，Nuendo 会把不同包里的同名文件
    当成同一份声音。
- 试听选成 WAV 时，拖进工程不受影响，但在 Nuendo 自带的媒体浏览里预听不了这种包。
- 不写音量、淡入淡出、效果器、自动化；一条轨只放一个声音；一个包最多 64 个声音。

### 验证记录

| 项目 | 状态 |
|---|---|
| 拖进 Nuendo 15，各轨有波形、从头播放 | 已验证 |
| 声音错开入点（0 秒、1.5 秒、3 秒） | 已验证 |
| 内容长于包头里固定的时间范围（约 16.6 秒）：一段约 30 秒的声音，加一段从 20 秒进的声音 | 已验证 |
| 默认的 Ogg 试听在 Nuendo 媒体浏览里预听 | 待验证 |
| 48 kHz 以外的采样率 | 未验证 |
| macOS、Linux 上编译 | 未验证 |

## 编译

需要 CMake 3.16 以上和支持 C++17 的编译器。

```
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release
```

测试需要 Python 3。

## 命令行

```
clippack -o <输出.clippackage> [--title <标题>] [--wav-preview] [--at <秒>] <声音文件> ...
```

声音文件可以是 WAV、FLAC 或 MP3。`--at` 只管紧跟在它后面的那一个声音，不写就是
从 0 秒开始。加上 `--wav-preview`，包里的试听就打成 WAV，不加是 Ogg Vorbis。

```
clippack -o 火焰.clippackage 空气逼近.wav --at 0.426 掠过冲击.wav --at 0.46 火焰拖尾.wav
```

## 在代码里用

```cpp
#include "clippackage/clippackage.h"

std::vector<clippackage::Source> sources = {
    {"whoosh.wav", "Whoosh", 0.0},
    {"impact.wav", "Impact", 0.426},
};
const auto outcome = clippackage::WriteFromFiles("hit.clippackage", "Hit", sources);
if (!outcome)
    std::cerr << clippackage::Describe(outcome.result) << ": " << outcome.detail << "\n";
```

已经有解码好的音频时用 `clippackage::Write`，传入交错的立体声浮点采样。

试听要打成 WAV 时，传入 `clippackage::Options{clippackage::Preview::Wave}`。

## 包里有什么

见 [docs/FORMAT.md](docs/FORMAT.md)。

## 许可

MIT，见 [LICENSE](LICENSE)。第三方组件见
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。

[Harken Search](https://github.com/xindong/harken-search) 里的剪辑包打包功能用的是
同一套写法。
