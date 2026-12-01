# Third-Party Notices

## Bundled source

| Component | Path | Version | License | Use |
|---|---|---|---|---|
| miniaudio | `thirdparty/miniaudio.h` | 0.11.24 | Public Domain or MIT No Attribution, see `LICENSES/miniaudio-LICENSE.txt` | Decodes WAV, FLAC and MP3 sources and converts their sample rate. Used only by `WriteFromFiles` and the `clippack` tool. Source: https://github.com/mackron/miniaudio |
| libogg | `thirdparty/libogg/` | 1.3.5 | BSD-3-Clause, see `LICENSES/libogg-BSD-3-Clause.txt` | Ogg container of the mix preview. Encoder sources only, from the release archive `libogg-1.3.5.tar.gz` (SHA-256 `0eb4b4b9420a0f51db142ba3f9c64b333f826532dc0f48c6410ae51f4799b664`). Source: https://github.com/xiph/ogg/releases/tag/v1.3.5 |
| libvorbis | `thirdparty/libvorbis/` | 1.3.7 | BSD-3-Clause, see `LICENSES/libvorbis-BSD-3-Clause.txt` | Vorbis encoder of the mix preview. Encoder sources only, from the release archive `libvorbis-1.3.7.tar.gz` (SHA-256 `0e982409a9c3fc82ee06e08205b1355e5c6aa4c36bca58146ef399621b0ce5ab`). Source: https://github.com/xiph/vorbis/releases/tag/v1.3.7 |

## Public algorithms

| Algorithm | Where | Source |
|---|---|---|
| FNV-1a 64-bit hash | `src/writer.cpp`, member name suffix | Fowler, Noll and Vo, public domain: http://www.isthe.com/chongo/tech/comp/fnv/ |
| RIFF WAVE, 24-bit PCM | `src/writer.cpp`, package members and the optional WAVE mix preview | Microsoft/IBM Multimedia Programming Interface and Data Specifications 1.0 |
