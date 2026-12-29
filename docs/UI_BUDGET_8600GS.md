# UI GPU budget — GeForce 8600 GS class

| Resource | Cap |
|----------|-----|
| API | OpenGL 3.3 / SM 4.0 |
| Panel albedo | max edge **512**, RAW3 RGB |
| UI textures total | target **≤ 24 MB** GPU |
| Draw calls | **1** for device face + controls batch |
| Lighting | 1 directional + emissive |
| No | shadows, SSAO, tessellation, PBR |

Enforced in CI: `tools/check_ui3d_budget.py`, `ui3d_phase3 --mesh-only --budget`.
