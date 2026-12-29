#!/usr/bin/env python3
"""Downscale a panel PNG to max_edge and write RAW3 RGB for ui3d (8600 GS budget)."""
from __future__ import annotations
import argparse
from pathlib import Path

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--in", dest="inp", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--max-edge", type=int, default=1024)
    args = ap.parse_args()
    try:
        from PIL import Image
    except ImportError:
        raise SystemExit("Pillow required: pip install Pillow")
    im = Image.open(args.inp).convert("RGB")
    w, h = im.size
    scale = min(1.0, args.max_edge / float(max(w, h)))
    if scale < 1.0:
        im = im.resize((max(1, int(w * scale)), max(1, int(h * scale))), Image.BILINEAR)
    w, h = im.size
    args.out.parent.mkdir(parents=True, exist_ok=True)
    with args.out.open("wb") as f:
        f.write(f"RAW3\n{w} {h}\n".encode("ascii"))
        f.write(im.tobytes())
    print({"wrote": str(args.out), "width": w, "height": h, "bytes": w * h * 3})

if __name__ == "__main__":
    main()
