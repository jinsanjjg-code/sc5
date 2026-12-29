# GL path integration design (55 / 88emuPlayer)

**Control plane:** `jinsanjjg-code/sc5` only (AGENTS.md).  
**App source of truth:** `jinsanjjg-code/55`.  
**Prototype reference:** `sc5/ui3d/` (Phase 0–7).  
**Status:** design only — not implemented in 55 yet.

---

## 1. Goal

Keep **100% behavioural parity** with today’s 2D UI while optionally drawing a **3D chassis/controls** under (or instead of) the painted panel face.

| Must stay | Must not break |
|-----------|----------------|
| RmlUi element IDs & events | MIDI / firmware button path |
| `wirePanel` / LED / knob logic | Playlist, settings, part editor |
| Skin reload (F5 / on-disk skins) | Standalone + CLI `--video` offline editor |
| Windows x64 host-runner builds | 8600 GS class budget (`docs/UI_BUDGET_8600GS.md`) |

**Default integration strategy (recommended):**  
**Visual-only 3D** — RmlUi remains the hit-test and state owner; GL draws chassis/knobs aligned to the same dp boxes.

---

## 2. Current 2D stack (55)

```
juce::AudioProcessorEditor  →  emu88Player::Editor
        │
        ├── juceRmlUi::RmlComponent  (m_rml)   ← layout, hits, SVG faces
        ├── HardwareLcd / m_lcd2              ← LCD text from device
        ├── Emu88EditorPanel / Skin / Bindings
        └── assets/*.rml + *_panel.png + SVG
```

Key files:

| Path | Role |
|------|------|
| `source/ronaldo/88emu/88emuplayer/ui/Emu88Editor.h/.cpp` | Editor host, timer, `createRmlUi`, `wirePanel` |
| `ui/Emu88EditorPanel.cpp` | Device panel wiring, model classes |
| `ui/Emu88EditorSkin.cpp` | Skin load |
| `ui/Emu88EditorBindings.h` | Control ↔ firmware bindings |
| `ui/Emu88EditorLcd.h` | LCD |
| `assets/emu88Player.rml` + `.rcss` | Main document |
| `juceRmlUi` | Rml render + input into JUCE component |

Paint/order today: **JUCE paints `RmlComponent` as a child** (2D OpenGL or software path inside juceRmlUi — implementation detail of that module). There is **no** app-owned GL 3.3 scene for the panel.

---

## 3. Target architecture

```
                    ┌─────────────────────────────┐
                    │  emu88Player::Editor          │
                    │  (logic, timer, wirePanel)    │
                    └─────────────┬─────────────────┘
                                  │
          ┌───────────────────────┼───────────────────────┐
          ▼                       ▼                       ▼
 ┌─────────────────┐   ┌─────────────────────┐   ┌──────────────────┐
 │ UiScene3D       │   │ juceRmlUi::RmlComponent│   │ HardwareLcd     │
 │ (new, optional) │   │ hits + state + text   │   │ (or LCD RT in 3D)│
 │ GL 3.3 batch    │   │ transparent faces     │   └──────────────────┘
 └────────┬────────┘   └──────────┬──────────┘
          │ paint under/over      │ input unchanged
          ▼                       ▼
     OpenGL context shared or sibling (see §5)
```

### 3.1 Module boundary (`UiScene3D`)

New code should live as a **thin library**, not spread across Editor:

| Proposed location | Notes |
|-------------------|--------|
| Design / maps / CI | **sc5** (`ui3d/`, `docs/`, `tools/`) |
| Runtime sources (when implemented) | Prefer `55/.../88emuplayer/ui3d/` **or** sc5 submodule consumed by 55 CMake |

Public API (sketch):

```cpp
namespace emu88Ui3d {
  struct ControlPose { const char* id; float x,y,w,h; float z; int kind; };
  class Scene {
  public:
    bool init(void* glContextOrShare);      // fail → 2D-only fallback
    void setModel(const char* modelTag);    // legacy|8850|880|cm|mv30|...
    void setPanelAlbedo(const void* rgba, int w, int h); // or path/RAW3
    void setControlState(const char* id, float value01, bool ledOn, int ledColor);
    void resize(int fbW, int fbH, float rootScale);
    void render();                          // one draw batch, NdotL
    void shutdown();
    bool available() const;                 // GL 3.3 + budget OK
  };
}
```

- **No** MIDI/firmware calls inside `Scene`.
- **No** Rml document mutation inside `Scene`.
- Editor pushes poses/state; Scene only draws.

### 3.2 Data flow

| Source | → Scene |
|--------|---------|
| Element map / model tables (`sc5` Phase 5–6) | `setModel` + static poses |
| `updateDeviceSkin` / panel PNG | downsampled albedo ≤ 512 edge |
| `updateButtonVisuals` / `updateLeds` | `setControlState` |
| Volume / VALUE knob normalized value | cylinder rotation |
| `rootScale` / editor bounds | ortho MVP |

| RmlUi keeps |
|-------------|
| All mouse/keyboard routing |
| Playlist, settings, menus |
| Element visibility per model class |
| Offline `Editor(..., offline=true)` still works if Scene is no-op |

---

## 4. Hit testing (parity rule)

**Phase A (ship first):** RmlUi screen-space hits only.  
3D is decorative alignment to the same boxes as `emu88Player.rml`.

**Phase B (optional later):** ray-pick mesh → map to same element id → inject into existing handlers.  
Must not invent a second layout coordinate system.

Never: 3D hit box disagrees with Rml box for the same id.

---

## 5. GL context options (Windows x64)

JUCE + juceRmlUi already may use GL. Three options:

| Option | Pros | Cons |
|--------|------|------|
| **A. Share Rml/JUCE GL context** | One context, less VRAM | Depends on juceRmlUi internals; careful with state |
| **B. Sibling `juce::OpenGLContext` on Editor** | Clear ownership | Context switch cost; must not fight Rml |
| **C. Render Scene to FBO, blit as JUCE Image/component** | Isolates GL | Extra copy; still need GL 3.3 |

**Recommendation for 8600 GS:** **A or C**. Prefer **C** if sharing is fragile: Scene renders to texture ≤ panel size; Editor draws that texture as background under transparent Rml panel faces.

Disable path: if `Scene::init` fails (no GL 3.3), keep pure 2D — feature flag `EMU88_UI3D=0`.

---

## 6. Rml visual changes (minimal)

When 3D background is active:

1. Hide or alpha-out `hardwarePanel` img (panel albedo moves to Scene).
2. Keep interactive elements (buttons, knobs, LEDs) as **transparent hit targets**; optional: hide SVG faces if 3D mesh shows the control.
3. LCD: either leave `hardwareLcd` DOM on top, or feed LCD bitmap into Scene emissive quad (Phase B).

Skin reload: rebuild Scene albedo + poses after `loadSkin` / `updateDeviceSkin`.

---

## 7. CMake / product wiring (when coding starts)

In `source/ronaldo/88emu/88emuplayer/CMakeLists.txt`:

- Optional target `88emuplayer_ui3d` (sources from agreed tree).
- `target_link_libraries(88emuplayer PRIVATE ...)` only if `EMU88_UI3D`.
- Do **not** pull GLFW into the plugin; use JUCE OpenGL or existing context.
- Windows CI: extend sc5 `windows-x64.yml` with cache; keep ui3d prototype job for mesh/budget only.

---

## 8. Implementation phases (post-design)

| Step | Work | Done when |
|------|------|-----------|
| **I0** | This document in sc5 | Merged |
| **I1** | `UiScene3D` stub + feature flag in 55, no visual change | Builds Windows x64 |
| **I2** | FBO/path C: SC-88Pro chassis albedo under Rml | Visual 3D panel, 2D hits |
| **I3** | Knob + legacy buttons depth; LED emissive from `updateLeds` | Matches prototype poses |
| **I4** | All models from Phase 5 tags | Device switch OK |
| **I5** | Budget asserts in Debug; fallback 2D | 512 edge, 1 batch |

sc5 continues to own maps, RAW3 tool, budget scripts; 55 owns runtime Editor hooks.

---

## 9. Explicit non-goals (this design)

- Replacing juceRmlUi entirely
- PBR / shadows / high-poly chassis
- Linux CI for ui3d (user: Windows only)
- Claiming “100% 3D product complete” before I5 + real device testing

---

## 10. Traceability

| Artifact | Location |
|----------|----------|
| Element inventory | `docs/UI_3D_CONVERSION.md` |
| Phase status | `docs/PHASE_STATUS.md` |
| GPU budget | `docs/UI_BUDGET_8600GS.md` |
| Prototype | `ui3d/` |
| Panel RAW tool | `tools/panel_to_raw.py` |
| This design | `docs/GL_PATH_INTEGRATION.md` |
