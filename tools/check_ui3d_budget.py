#!/usr/bin/env python3
"""GeForce 8600 GS class UI texture budget check."""
from __future__ import annotations
import argparse
from pathlib import Path

# Soft caps for UI-only VRAM share on ~256–512 MB cards
MAX_EDGE = 512
MAX_RAW_BYTES = 512 * 512 * 3  # one panel albedo
MAX_UI_TEXTURE_MB = 24

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--raw", type=Path, required=True)
    args = ap.parse_args()
    data = args.raw.read_bytes()
    lines = data.split(b"\n", 2)
    if len(lines) < 3 or not lines[0].startswith(b"RAW3"):
        raise SystemExit("not RAW3")
    w, h = map(int, lines[1].split())
    body = lines[2]
    bytes_rgb = w * h * 3
    if w > MAX_EDGE or h > MAX_EDGE:
        raise SystemExit(f"edge {w}x{h} exceeds {MAX_EDGE}")
    if bytes_rgb > MAX_RAW_BYTES:
        raise SystemExit(f"raw {bytes_rgb} exceeds {MAX_RAW_BYTES}")
    mb = bytes_rgb / (1024 * 1024)
    # RGBA upload ~4/3 of RGB
    gpu_mb = bytes_rgb * 4 / 3 / (1024 * 1024)
    print({
        "panel": str(args.raw),
        "width": w,
        "height": h,
        "rgb_mb": round(mb, 3),
        "approx_rgba_mb": round(gpu_mb, 3),
        "cap_edge": MAX_EDGE,
        "ok": gpu_mb <= MAX_UI_TEXTURE_MB,
    })
    if gpu_mb > MAX_UI_TEXTURE_MB:
        raise SystemExit("texture over UI budget")

if __name__ == "__main__":
    main()
