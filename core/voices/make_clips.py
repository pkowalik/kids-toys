"""Turn a toy's lines (voice.txt) into the sound file that is built into the toy (clips.h).

    pip install kokoro-onnx soundfile
    download kokoro-v1.0.int8.onnx and voices-v1.0.bin from
    https://github.com/thewh1teagle/kokoro-onnx/releases/tag/model-files-v1.0
    python core/voices/make_clips.py toys/08-bedtime-bear/firmware/bedtime_bear/voice.txt --models path/to/that/folder

Each line of voice.txt:   NAME | voice | speed | what it says
To use your own voice, put NAME.wav next to voice.txt: it is used in place of the computer voice.
"""
import argparse
import wave
from pathlib import Path

import numpy as np

RATE = 16000
STEP = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190,
        209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499,
        2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385,
        24623, 27086, 29794, 32767]
NUDGE = [-1, -1, -1, -1, 2, 4, 6, 8]


def adpcm(x):
    """16-bit samples to IMA ADPCM, two samples a byte. Matches Adpcm in kt_synth.cpp."""
    p = i = 0
    nib = []
    for s in x.tolist():
        d = s - p
        n = 8 if d < 0 else 0
        d = abs(d)
        st = STEP[i]
        q = st >> 3
        if d >= st:
            n |= 4; d -= st; q += st
        if d >= st >> 1:
            n |= 2; d -= st >> 1; q += st >> 1
        if d >= st >> 2:
            n |= 1; q += st >> 2
        p = max(-32768, min(32767, p - q if n & 8 else p + q))
        i = max(0, min(88, i + NUDGE[n & 7]))
        nib.append(n)
    if len(nib) % 2:
        nib.append(0)
    a = np.array(nib, np.uint8)
    return a[0::2] | (a[1::2] << 4)


def to16k(x, rate):
    if rate != RATE:
        from scipy.signal import resample_poly
        g = np.gcd(rate, RATE)
        x = resample_poly(x, RATE // g, rate // g)
    loud = np.flatnonzero(np.abs(x) > 0.01)
    if len(loud):
        x = x[max(0, loud[0] - 400): loud[-1] + 1200]
    x = x / max(1e-6, np.abs(x).max()) * 0.62
    return (x * 32767).astype(np.int16)


def main():
    a = argparse.ArgumentParser()
    a.add_argument("voice", type=Path)
    a.add_argument("--models", type=Path, default=Path("."))
    o = a.parse_args()
    speaker = None
    names, rows, body, total = [], [], [], 0
    for line in o.voice.read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        name, who, speed, text = [s.strip() for s in line.split("|", 3)]
        own = o.voice.parent / f"{name}.wav"
        if own.exists():
            with wave.open(str(own)) as w:
                x = np.frombuffer(w.readframes(w.getnframes()), np.int16).reshape(-1, w.getnchannels())[:, 0] / 32768
                rate = w.getframerate()
        else:
            if speaker is None:
                from kokoro_onnx import Kokoro
                speaker = Kokoro(str(o.models / "kokoro-v1.0.int8.onnx"), str(o.models / "voices-v1.0.bin"))
            x, rate = speaker.create(text, voice=who, speed=float(speed), lang="en-us")
        b = adpcm(to16k(np.asarray(x, float), rate))
        total += len(b)
        names.append(name)
        said = text.replace('"', "'")
        rows.append(f'  {{{name}_data, {len(b)}, "{said}"}},')
        body.append(f"static const uint8_t {name}_data[] = {{\n" + "\n".join(",".join(map(str, b[k:k + 40])) + "," for k in range(0, len(b), 40)) + "\n};")
        print(f"{name:14s} {len(b) * 2 / RATE:5.1f} s  {text}")
    out = ["// Made by core/voices/make_clips.py from voice.txt. Don't edit.", "#pragma once", '#include "kt_core.h"', "",
           "enum ClipId : int {" + ", ".join(names) + "};", *body, "static const kt::Clip CLIPS[] = {", *rows, "};", ""]
    (o.voice.parent / "clips.h").write_text("\n".join(out))
    print(f"{total / 1024:.0f} KB")


if __name__ == "__main__":
    main()
