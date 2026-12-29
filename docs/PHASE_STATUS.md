# UI 3D conversion — phase status

| Phase | Status | Notes |
|-------|--------|-------|
| 0–6 | **done** | inventory → chrome |
| **7** | **in progress** | 8600 GS budget: edge≤512, mesh-only caps, Windows-only CI |

## Builds

- **Windows x64 only** for ui3d (`ui3d-prototype.yml` on `windows-2022`)
- Full 55 player: `windows-x64.yml`
- Linux ui3d job removed (not required)

## Phase 7 budget (GeForce 8600 GS class)

| Limit | Value |
|-------|-------|
| Panel max edge | **512** |
| Shader | GL 3.3 NdotL + emissive (no PBR) |
| Draw | 1 batched mesh / model view |
| Knob | 16-seg cylinder |
| Mesh-only CI | all models must print `phase7_ok` / budget OK |

Hits still RmlUi 2D. Not a full product claim.
