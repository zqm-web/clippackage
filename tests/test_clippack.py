"""Pack sounds with the clippack tool and check the written container."""
import math
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import wave
from xml.etree import ElementTree


def tone(path, channels, rate, seconds, frequency):
    with wave.open(str(path), "wb") as wav:
        wav.setparams((channels, 2, rate, 0, "NONE", ""))
        frames = bytearray()
        for i in range(int(rate * seconds)):
            value = int(12000 * math.sin(2 * math.pi * frequency * i / rate))
            frames += struct.pack("<h", value) * channels
        wav.writeframes(bytes(frames))


def members(data):
    """Names and bytes of the files listed in the container index, in order."""
    assert data[:25] == b"Steinberg Resource File\r\n" and data[-4:] == b"SRF3"
    assert data[-48:-16] == bytes(32)
    size, count, trailer = struct.unpack_from("<III", data, len(data) - 16)
    assert trailer == 48
    index, found, position = data[-48 - size:-48], [], 0
    for _ in range(count):
        kind, offset, length = struct.unpack_from("<IQQ", index, position)
        end = index.index(b"\0", position + 20)
        if kind == 10:
            found.append((index[position + 20:end].decode(), data[offset:offset + length]))
        position = end + 1
    return found


def named(node, name):
    return node.find(f"*[@name='{name}']")


def main(tool):
    with tempfile.TemporaryDirectory() as temp:
        temp = Path(temp)
        low, high = temp / "low.wav", temp / "高音.wav"
        tone(low, 1, 44100, 1.0, 220)
        tone(high, 2, 48000, 0.5, 880)
        packed = temp / "packed.clippackage"
        subprocess.run([tool, "-o", str(packed), "--title", "Demo", str(low), "--at", "0.25", str(high)],
                       check=True)
        listed = members(packed.read_bytes())
        names = [name for name, _ in listed]
        assert len(names) == 4 and names[2:] == ["audiopreview.ogg", "package.xml"]
        # Names outside ASCII are listed behind a byte order mark; the layout keeps the plain name.
        assert names[0].startswith("low-") and names[1].startswith("﻿高音-")
        # Every sound becomes 24-bit stereo at the highest source rate.
        for (_, audio), frames in zip(listed[:2], [48000, 24000]):
            assert struct.unpack_from("<HHIIHH", audio, 20) == (1, 2, 48000, 288000, 6, 24)
            assert struct.unpack_from("<I", audio, 40)[0] == frames * 6
        # The preview is an Ogg stream unless a WAVE mix is asked for; the mix ends with the longer sound.
        assert listed[2][1][:4] == b"OggS"
        plain = temp / "plain.clippackage"
        subprocess.run([tool, "-o", str(plain), "--wav-preview", str(low), "--at", "0.25", str(high)], check=True)
        preview = members(plain.read_bytes())[2][1]
        assert preview[:4] == b"RIFF" and struct.unpack_from("<I", preview, 40)[0] == 48000 * 6
        root = ElementTree.fromstring(listed[3][1])
        events = [e for e in root.iter("obj") if e.get("class") == "MAudioEvent"]
        assert [float(named(e, "Start").get("value")) for e in events] == [0.0, 0.25]
        assert [int(named(e, "Length").get("value")) for e in events] == [48000, 24000]
        assert [named(e, "Description").get("value") for e in events] == ["low", "高音"]
        clips = {c.get("ID"): c for c in root.iter("obj") if c.get("class") == "PAudioClip"}
        files = [named(named(clips[named(e, "AudioClip").get("ID")], "Path"), "Name").get("value") for e in events]
        assert files == [names[0], names[1][1:]]
        assert not Path(str(packed) + ".part").exists()

        # The same sounds give the same member names; changed audio gives a new one.
        subprocess.run([tool, "-o", str(packed), str(low), "--at", "0.25", str(high)], check=True)
        assert [name for name, _ in members(packed.read_bytes())] == names
        tone(low, 1, 44100, 1.0, 330)
        subprocess.run([tool, "-o", str(packed), str(low)], check=True)
        changed = members(packed.read_bytes())[0][0]
        assert changed.startswith("low-") and changed != names[0]

        # A source that cannot be read leaves no package behind.
        missing = temp / "none.clippackage"
        failed = subprocess.run([tool, "-o", str(missing), str(temp / "absent.wav")])
        assert failed.returncode == 1 and not missing.exists() and not Path(str(missing) + ".part").exists()
        assert subprocess.run([tool]).returncode == 2


if __name__ == "__main__":
    main(sys.argv[1])
