# UI 3D conversion — phase status

| Phase | Status | Notes |
|-------|--------|-------|
| 0 Inventory + plan | **done** | `docs/UI_3D_CONVERSION.md` |
| 1 Positioned element map | **done** | `tools/extract_ui_map.py` + CI |
| 2 Atlas budget tool | **done (scaffold)** | `tools/build_ui_atlas.py` |
| 3 GL3.3 prototype | **in progress / code landed** | `ui3d/` chassis + volume knob; CI `ui3d-prototype.yml` |
| 4–7 | pending | full controls, device variants, perf on 8600 GS |

## Phase 3 scope

- OpenGL 3.3 core, NdotL only (8600 GS class)
- Chassis extruded plane 612×187 dp
- Volume knob cylinder at (112+14, 24+14) r=14 from element map
- Hit path: still RmlUi 2D (visual prototype only)
- Headless CI on ubuntu + Mesa + xvfb

**Not claimed:** full app 3D UI complete.
