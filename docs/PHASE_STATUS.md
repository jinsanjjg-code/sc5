# UI 3D conversion — phase status

| Phase | Status | Notes |
|-------|--------|-------|
| 0–6 | **done** | inventory → chrome |
| **7** | **done** | 8600 GS budget + Windows-only CI |

## Builds

- **ui3d:** Windows x64 only (`ui3d-prototype.yml` → artifact `ui3d-phase7-windows-x64`)
- **Full 55 player:** `windows-x64.yml`
- Linux ui3d CI: removed (not required)

## Phase 7 budget

- Panel max edge **512**
- Mesh verts ≤ 8000, indices ≤ 24000
- Knob 12-seg, single draw batch
- NdotL + emissive only
- CI: `--mesh-only --budget` all models + `tools/check_ui3d_budget.py`

**Not claimed:** full app integrated 3D product; hits still RmlUi 2D; no real 8600 GS hardware timing in CI.
