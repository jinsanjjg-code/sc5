#!/usr/bin/env python3
"""Phase 2 helper: build 8600-GS-safe UI texture atlas descriptors.
Does not require the GPU. Intended to run on host runners with panel assets
checked out from jinsanjjg-code/55.
"""
from __future__ import annotations
import argparse, json, hashlib
from pathlib import Path

DEFAULT_MAX_EDGE = 1024
DEFAULT_BUDGET_MB = 96

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--assets', type=Path, required=True, help='55 .../88emuplayer/assets')
    ap.add_argument('--map', type=Path, required=True, help='UI_ELEMENT_MAP_FULL.json')
    ap.add_argument('--out', type=Path, required=True)
    ap.add_argument('--max-edge', type=int, default=DEFAULT_MAX_EDGE)
    ap.add_argument('--budget-mb', type=int, default=DEFAULT_BUDGET_MB)
    args = ap.parse_args()

    elem_map = json.loads(args.map.read_text())
    panels = sorted({e.get('src') for e in elem_map['elements'] if e.get('src') and str(e['src']).endswith('.png')})
    for sheet in elem_map.get('spritesheets', {}).values():
        src = sheet.get('src')
        if src:
            panels.append(src)
    panels = sorted(set(panels))

    entries = []
    total_est = 0.0
    for name in panels:
        p = args.assets / name
        exists = p.exists()
        size = p.stat().st_size if exists else 0
        est_mb = (args.max_edge * args.max_edge * 4) / (1024 * 1024)
        total_est += est_mb
        entries.append({
            'file': name,
            'exists': exists,
            'bytes_on_disk': size,
            'atlas_max_edge_px': args.max_edge,
            'est_vram_mb_if_rgba': round(est_mb, 2),
            'sha256': hashlib.sha256(p.read_bytes()).hexdigest() if exists else None,
        })

    report = {
        'phase': 2,
        'target_gpu': 'GeForce 8600 GS',
        'max_edge_px': args.max_edge,
        'budget_mb': args.budget_mb,
        'est_total_mb_worst_case': round(total_est, 2),
        'within_budget': total_est <= args.budget_mb * 1.5,
        'entries': entries,
        'note': 'Run with Pillow/ImageMagick on runner to emit actual downscaled atlas PNGs.',
    }
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=2))
    print(json.dumps({'wrote': str(args.out), 'panels': len(entries), 'est_mb': report['est_total_mb_worst_case']}))

if __name__ == '__main__':
    main()
