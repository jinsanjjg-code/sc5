# UI 3D conversion — phase status

| Phase | Status | Notes |
|-------|--------|-------|
| 0 Inventory + plan | **done** | `docs/UI_3D_CONVERSION.md` |
| 1 Positioned element map | **done** | extractor `tools/extract_ui_map.py`; summary `docs/UI_ELEMENT_MAP_SUMMARY.json`; full map via CI artifact |
| 2 Atlas budget tool | **done (scaffold)** | `tools/build_ui_atlas.py` + materials `docs/UI_MATERIALS_8600GS.json` |
| 3 GL3.3 prototype | **next** | SC-88Pro chassis + volume knob; RmlUi hits unchanged |
| 4–7 | pending | See `docs/UI_3D_CONVERSION.md` |

## Phase 1 results (extract against 55)

- Canvas: **612 × 187 dp**, rootScale **1.7**
- Elements: **143** (ids)
- Interactive: **127**
- Positioned: **142**
- Roles: button 123, led 9, knob 4, lcd 2, chassis 2, playlist 2
- Model groups: global, modelLegacy, model8850, model880, modelCmBezel, modelMv30Panel, modelProEPanel

**Not claimed:** full 3D product complete.
