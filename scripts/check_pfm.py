"""Check a .pfm from gr.render against the .png written beside it.

    python scripts/check_pfm.py renders/foo.pfm

Passes when the PFM, clamped and sRGB-encoded, is within 1/255 of the PNG.
Valid only for scenes rendered with tone map 'none' at exposure 1.
"""

import sys

import numpy as np
from PIL import Image


def read_pfm(path):
    with open(path, "rb") as f:
        data = f.read()
    tokens = data.split(maxsplit=4)[:4]  # PF, width, height, scale
    assert tokens[0] == b"PF", f"not a colour PFM: {tokens[0]!r}"
    width, height, scale = int(tokens[1]), int(tokens[2]), float(tokens[3])
    dtype = "<f4" if scale < 0 else ">f4"
    pixels = np.frombuffer(data[-width * height * 12:], dtype=dtype)
    return pixels.reshape(height, width, 3)[::-1]  # bottom-up to top-down


def encode_srgb(linear):
    x = np.clip(linear, 0.0, 1.0)
    return np.where(x <= 0.0031308, 12.92 * x, 1.055 * x ** (1 / 2.4) - 0.055)


def main(pfm_path):
    linear = read_pfm(pfm_path)
    png = np.asarray(Image.open(pfm_path[:-4] + ".png").convert("RGB"))
    diff = np.abs(encode_srgb(linear) * 255.0 - png).max()

    print(f"size {linear.shape[1]} x {linear.shape[0]}")
    print(f"max |sRGB(pfm) - png| = {diff:.3f} / 255")
    print(f"max value {linear.max():.3f}, pixels above 1.0: "
          f"{(linear.max(axis=2) > 1.0).sum()}")
    ok = diff <= 1.0
    print("PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
