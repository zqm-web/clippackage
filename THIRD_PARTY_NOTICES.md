# Third-Party Notices

## Bundled source

| Component | Path | Version | License | Use |
|---|---|---|---|---|
| miniaudio | `thirdparty/miniaudio.h` | 0.11.24 | Public Domain or MIT No Attribution, see `LICENSES/miniaudio-LICENSE.txt` | Decodes WAV, FLAC and MP3 sources and converts their sample rate. Used only by `WriteFromFiles` and the `clippack` tool; `Write` needs no third-party code. Source: https://github.com/mackron/miniaudio |

## Public algorithms

| Algorithm | Where | Source |
|---|---|---|
| FNV-1a 64-bit hash | `src/writer.cpp`, member name suffix | Fowler, Noll and Vo, public domain: http://www.isthe.com/chongo/tech/comp/fnv/ |
| RIFF WAVE, 24-bit PCM | `src/writer.cpp`, package members and mix preview | Microsoft/IBM Multimedia Programming Interface and Data Specifications 1.0 |
