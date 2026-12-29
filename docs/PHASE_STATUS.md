# UI 3D conversion — phase status

| Phase | Status | Notes |
|-------|--------|-------|
| 0–7 | **done** | inventory → 8600 GS budget prototype |
| **GL integration design** | **done** | `docs/GL_PATH_INTEGRATION.md` |
| I1–I5 (55 runtime) | **pending** | not started in 55 |

## Builds

- **ui3d prototype:** Windows x64 only (`ui3d-prototype.yml`)
- **Full 55 player:** `windows-x64.yml`
- Linux ui3d CI: removed

## Next coding step (when requested)

**I1:** `UiScene3D` stub + `EMU88_UI3D` flag in 55 — still pure 2D if flag off.

Hits remain RmlUi 2D under the recommended design.
