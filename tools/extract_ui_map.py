#!/usr/bin/env python3
"""Phase 1: extract positioned UI element map from 88emuPlayer RML+RCSS."""
from __future__ import annotations
import argparse, json, re
from pathlib import Path

def parse_dp(v):
    if v is None: return None
    m = re.match(r"(-?[0-9.]+)dp", str(v).strip())
    return float(m.group(1)) if m else None

def parse_class_rules(rcss: str) -> dict:
    rules = {}
    for m in re.finditer(r"\.([A-Za-z0-9_-]+)\s*\{([^}]+)\}", rcss):
        props = {}
        for part in m.group(2).split(";"):
            part = part.strip()
            if ":" in part:
                k, v = part.split(":", 1)
                props[k.strip()] = v.strip()
        rules.setdefault(m.group(1), {}).update(props)
    return rules

def body_props(rcss: str) -> dict:
    m = re.search(r"\bbody\s*\{([^}]+)\}", rcss)
    props = {}
    if not m:
        return props
    for part in m.group(1).split(";"):
        part = part.strip()
        if ":" in part:
            k, v = part.split(":", 1)
            props[k.strip()] = v.strip()
    return props

def resolve_box(class_rules, classes, inline):
    props = {}
    for c in classes:
        props.update(class_rules.get(c, {}))
    props.update(inline)
    return {
        "left_dp": parse_dp(props.get("left")),
        "top_dp": parse_dp(props.get("top")),
        "width_dp": parse_dp(props.get("width")),
        "height_dp": parse_dp(props.get("height")),
        "border_radius_dp": parse_dp(props.get("border-radius")),
    }

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--assets", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args()
    rml = (args.assets / "emu88Player.rml").read_text(encoding="utf-8", errors="replace")
    rcss = (args.assets / "emu88Player.rcss").read_text(encoding="utf-8", errors="replace")
    class_rules = parse_class_rules(rcss)
    bp = body_props(rcss)
    model = None
    elements = []
    for m in re.finditer(r"<(button|knob|div|img)\b([^>]*)/?>", rml):
        tag, attrs = m.group(1), m.group(2)
        idm = re.search(r'\bid="([^"]+)"', attrs)
        cm = re.search(r'\bclass="([^"]+)"', attrs)
        sm = re.search(r'\bstyle="([^"]+)"', attrs)
        srcm = re.search(r'\bsrc="([^"]+)"', attrs)
        classes = cm.group(1).split() if cm else []
        for key in ("modelLegacy", "model8850", "model880", "modelCmBezel", "modelMv30Panel", "modelProEPanel"):
            if key in classes:
                model = key
        inline = {}
        if sm:
            for part in sm.group(1).split(";"):
                part = part.strip()
                if ":" in part:
                    k, v = part.split(":", 1)
                    inline[k.strip()] = v.strip()
        box = resolve_box(class_rules, classes, inline)
        eid = idm.group(1) if idm else None
        if not eid:
            continue
        role = "unknown"
        if tag == "knob" or "volumeKnob" in classes or "Value" in eid:
            role = "knob"
        elif "Led" in eid or "led" in eid or "panelLed" in classes:
            role = "led"
        elif tag == "button" or "hit" in classes:
            role = "button"
        elif "lcd" in classes or "Lcd" in eid:
            role = "lcd"
        elif "playlist" in classes or eid.startswith("playlist"):
            role = "playlist"
        elif tag == "img" or "panel" in classes:
            role = "chassis"
        mg = "global"
        for key in ("modelLegacy", "model8850", "model880", "modelCmBezel", "modelMv30Panel", "modelProEPanel"):
            if key in classes:
                mg = key
                break
        else:
            if model and role in ("button", "knob", "led"):
                mg = model
        elements.append({
            "id": eid,
            "tag": tag,
            "classes": classes,
            "model_group": mg,
            "role": role,
            **box,
            "src": srcm.group(1) if srcm else None,
            "interactive": ("hit" in classes) or tag in ("button", "knob"),
            "mesh_hint": "cylinder" if role == "knob" else (
                "emissive_quad" if role in ("lcd", "led") else (
                    "extruded_plane" if role == "chassis" else "raised_quad")),
        })
    out = {
        "phase": 1,
        "canvas_dp": {
            "width_dp": parse_dp(bp.get("width")) or 612.0,
            "height_dp": parse_dp(bp.get("height")) or 187.0,
            "rootScale": 1.7,
        },
        "target_gpu": "GeForce 8600 GS",
        "element_count": len(elements),
        "elements": elements,
        "spritesheets": {
            "knob": {"frames": 31, "frame_px": 128, "src": "knob.png"},
            "cmVolumeKnob": {"frames": 31, "frame_px": 128, "src": "cm_volume_knob.png"},
            "sc8850ValueKnob": {"frames": 33, "frame_px": 128, "src": "value_knob.png"},
            "sc8850Assets": {"src": "sc8850_assets.png", "scale": "3x_to_dp"},
            "mv30Assets": {"src": "mv30_assets.png", "scale": "3x_to_dp"},
        },
    }
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(out, indent=2) + "\n", encoding="utf-8")
    interactive = sum(1 for e in elements if e["interactive"])
    positioned = sum(1 for e in elements if e["left_dp"] is not None)
    print(json.dumps({"wrote": str(args.out), "elements": len(elements), "interactive": interactive, "positioned": positioned}))

if __name__ == "__main__":
    main()
