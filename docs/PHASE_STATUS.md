# UI 3D conversion — phase status

| Phase | Status | Notes |
|-------|--------|-------|
| 0 Inventory + plan | **done** | `docs/UI_3D_CONVERSION.md` |
| 1 Positioned element map | **done** | extractor + CI |
| 2 Atlas budget tool | **done** | `tools/build_ui_atlas.py`, `tools/panel_to_raw.py` |
| 3 GL3.3 chassis + knob | **done** | `ui3d/` + CI |
| 4 Legacy buttons/LEDs + panel albedo | **in progress** | 29 buttons + 4 LEDs; `sc88pro_panel.png` → RAW3 ≤1024 |
| 5–7 | pending | other models, settings, 8600 GS perf |

## Phase 4

- Legacy control quads raised in Z from RML coordinates
- LEDs slightly higher + emissive bias in shader uniforms
- Panel albedo from 55 `sc88pro_panel.png` via `tools/panel_to_raw.py` (VRAM budget)
- Hits still RmlUi 2D

**Not claimed:** full 3D product complete.
