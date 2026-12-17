"""Render the C++ pin recorder's output as an animated LED matrix."""

import subprocess
import sys
from pathlib import Path

from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[1]
SIZE = 348


def panel(bits):
    assert len(bits) == 64 and set(bits) <= {"0", "1"}
    # Reserve palette entry zero for the transparent corners.
    frame = Image.new("P", (SIZE, SIZE), 0)
    colors = ["000000", "12191f", "27323c", "394751", "1b242c",
              "552f1f", "a84b17", "ff891c", "ffca57", "ffe59c"]
    frame.putpalette(bytes.fromhex("".join(colors)))
    draw = ImageDraw.Draw(frame)
    draw.rounded_rectangle((1, 1, SIZE-2, SIZE-2), 22, fill=1, outline=3, width=2)
    draw.rounded_rectangle((11, 11, SIZE-12, SIZE-12), 15, fill=4)
    for i, bit in enumerate(bits):
        x = 34 + (i % 8) * 40
        y = 34 + (i // 8) * 40
        if bit == "1":
            rings = [(19, 5), (16, 6), (14, 7), (11, 8), (7, 9)]
        else:
            rings = [(14, 2), (11, 3)]
        for radius, color in rings:
            draw.ellipse((x-radius, y-radius, x+radius, y+radius), fill=color)
    return frame


def main():
    binary = Path(sys.argv[1]).resolve()
    trace = subprocess.check_output([binary, "--trace"], text=True).splitlines()
    frames = [panel("0" * 64 if line == "reset" else line) for line in trace]
    durations = [320 if line == "reset" else 170 for line in trace]
    durations[-1] = 550
    path = ROOT / "docs" / "rally.gif"
    path.parent.mkdir(exist_ok=True)
    frames[0].save(path, save_all=True, append_images=frames[1:],
                   duration=durations, transparency=0, loop=0, disposal=2, optimize=False)
    print(f"{len(frames)} frames written to {path.name}")


if __name__ == "__main__":
    main()
