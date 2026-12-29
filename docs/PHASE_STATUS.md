# UI 3D conversion — phase status

| Phase | Status | Notes |
|-------|--------|-------|
| 0–5 | **done** | inventory → multi-model panels |
| **6** | **in progress** | chrome: playlist, transport, LCD, device select |
| 7 | pending | 8600 GS perf pass |

## Builds (AGENTS.md)

- **Linux** host runner: Mesa + xvfb headless (`ui3d-phase6-linux`)
- **Windows x64** host runner: `windows-2022` (`ui3d-phase6-windows-x64`)
- Full 55 player: still `windows-x64.yml`

## Phase 6 chrome (global)

- playlist, btPlaylistAdd, btPlayerToggle, btPlayerStop
- hardwareLcd (recessed z)
- btDeviceSelect, outputVolume well + cylinder knob
- Plus model-specific controls from Phase 5

Hits still RmlUi 2D. Not a full product claim.
