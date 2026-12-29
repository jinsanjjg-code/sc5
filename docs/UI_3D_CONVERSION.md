# 88emuPlayer UI → 3D Conversion Plan (sc5)

**Status:** Phase 0 — inventory + architecture (not a completed 3D product).
**Source of truth for app code:** `jinsanjjg-code/55` (checked out by sc5 CI).
**Control / docs / CI hub:** `jinsanjjg-code/sc5` only (per AGENTS.md).

---

## 0. Honest scope (read first)

요청(“UI 전체를 100% 분석 → 100% 정확히 3D 전환 → 2D와 100% 동일 사용 → GeForce 8600 GS에서 원활 구동”)은 **단일 커밋/세션으로 완료할 수 있는 작업이 아니다.**

이유:

1. **현재 UI 스택**은 RmlUi(2D 문서 UI) + 기기별 대형 패널 PNG + SVG 버튼 페이스 + JUCE 호스트다. 3D “전환”은 렌더 파이프라인·히트테스트·스킨 로딩을 다시 설계하는 **엔진 수준 작업**이다.
2. UI 요소는 **기기 모델마다 다른 히트박스·LED·노브·LCD**를 가진다 (MT-32/CM/SC-55/88/880/8850/MV-30 등).
3. **GeForce 8600 GS** (2007): OpenGL 3.3 / Direct3D 10 feature level 10_0, Shader Model 4.0, 전형적으로 **256–512 MB DDR2**, 16 shader unit, ~12.8 GB/s 대역폭. 현대식 PBR·고폴리·대량 포스트프로세스는 불가능에 가깝다. 에뮬레이션 DSP 부하와 GPU를 나눠 써야 한다.

이 문서는 **100% 요소 인벤토리(현재 소스 기준)** 와 **8600 GS에서 성립 가능한 3D 아키텍처**, 그리고 **단계 계획**을 고정한다. 구현은 단계별로 sc5에서 진행하고, 빌드는 호스트 러너 + 캐시로 검증한다.

---

## 1. Current 2D architecture (from 55)

| Layer | Technology | Role |
|-------|------------|------|
| Host | JUCE standalone / plugin | Window, audio, MIDI |
| Document UI | **RmlUi** (`.rml` + `.rcss`) | Layout, hit targets, playlist, settings, part editor |
| Device face | Large **panel PNG** per model | Photoreal chassis, printed labels, recesses |
| Interactive faces | **SVG** / sprite sheets over wells | Buttons, LEDs, knobs (sprites), overlays |
| LCD | DOM regions + firmware text | `hardwareLcd`, power-off glass, second LCD (CM-64) |
| Skin reload | F5 / on-disk `skins/` | No rebuild for RML/RCSS edits |

Primary documents (55):

- `source/ronaldo/88emu/88emuplayer/assets/emu88Player.rml` + `.rcss`
- `emu88PlayerSettings.rml` + `.rcss`
- `emu88PartEditor.rml` + `.rcss`
- Panel assets: `*_panel.png`, knobs, LEDs, SC-880/8850/MV-30 specific sprites

Rendering today is **axis-aligned 2D compositing**, not a 3D scene graph.

---

## 2. Full UI element inventory (source-backed)

### 2.1 Global chrome (all devices)

| ID / class | Type | Function | 3D mapping target |
|------------|------|----------|-------------------|
| `Root` | body | Scale root (`rootScale`) | Scene root / ortho camera |
| `hardwarePanel` | img | Device face texture | Textured chassis mesh (extruded plane) |
| `playlist` / `playlistEntries` | div | Song list | 3D list panel (still orthographic hit) |
| `btPlaylistAdd` | button | Add files | Raised bezel button |
| `btPlayerToggle` | button | Play/Pause | Transport key |
| `btPlayerStop` | button | Stop | Transport key |
| `playerPlayGraphic` / `Pause` / `Stop` | svg | Icons | Decal on button |
| `hardwareLcd` | div | Primary LCD | Recessed emissive quad |
| power-off glass / `Power Off` | div | Unlit LCD state | Same mesh, material swap |
| `hardwareLcd2` / power-off 2 | div | CM-64 second window | Second LCD mesh |
| `outputVolume` | knob | Master volume | **3D rotary mesh** (highest priority) |
| `btDeviceSelect` | button | Device picker | Hit volume on chassis |

### 2.2 Legacy SC / extended panel (`modelLegacy`)

Buttons (each = transparent hit + SVG face + optional LED on):

- Mode: `btAll`, `btMute`, `btSc55Map`, `btSc88Map`
- `btPreview`
- `btUserInst`, `btSelect`
- Part: `btPartL`, `btPartR`
- Instrument / Level / Pan / Reverb / Chorus / KeyShift / MidiCh pairs (`*L`/`*R`)
- Vib/EFX extended pairs: Rate, Depth, Delay

LEDs:

- `ledSelectBottom|Middle|Top` (selector)
- `ledEfx` (off / on / green / amber faces)

### 2.3 SC-8850 (`model8850`)

Exact centres from 612×187 SVG; latching LED buttons + F1–F4 + VALUE knob:

- `bt8850Edit`, `PartL/R`, `Drum`, `Variation`, `Instrument`, `Effects`, `Exit`, `Enter`
- `Shift`, `Solo`, `Mute`, `Dec`, `Inc`
- `F1`–`F4`, `InstMap`, `Preview`
- `bt8850Value` (knob: drag/scroll/push)

### 2.4 SC-880 (`model880`)

- Cursor cluster, PERFORM/PATCH/TONE/RHYTHM, M-FX/EDIT/SYSTEM/UTILITY, WRITE/INFO, ENTER/EXIT
- Lamp keys use `sc880_key.svg` / `sc880_key_lit.svg`
- `bt880Value` knob, `bt880Preview`, `lcdOverlay` (`sc880_overlay.png`)

### 2.5 CM bezel (`modelCmBezel`)

- `ledCmMidi` + `cm_led_on.png` (MIDI activity lamp)

### 2.6 MV-30 (`modelMv30Panel`)

- Faces cut from `mv30_assets.png` over `mv30_panel.png` wells (SHIFT, F1/F2, …)

### 2.7 Settings / Part editor (separate documents)

- Audio/MIDI/skin/reset settings pages (`emu88PlayerSettings.*`)
- Part editor mixer/grip/menu (`emu88PartEditor.*`)

### 2.8 Device panel textures (materials source)

| Asset | Typical use |
|-------|-------------|
| `mt32_panel.png`, `cm32l_panel.png`, `cm32p_panel.png`, `cm64_panel.png` | LA / CM chassis |
| `sc55_panel.png`, `sc55mk2_panel.png`, `sc55pc_panel.png` | SC-55 family |
| `sc88_panel.png`, `sc88pro_panel.png`, `sc88vl_panel.png`, `sc88exp_panel.png` | SC-88 family |
| `sc880_panel.png`, `sc8820_panel.png`, `sc8850_panel.png` | Later modules |
| `mv30_panel.png`, `proe_panel.png` | MV-30 / PRO-E |
| `knob.png`, `cm_volume_knob.png`, `value_knob.png` | Knob spritesheets |
| SVG set | Button faces / LEDs / transport |

**Material intent (from imagery):** painted metal/plastic chassis, silk-screen labels, recessed button wells, smoked LCD glass, red/green/amber LED plastic, brushed or matte plastic knobs. For 8600 GS these become **atlas albedo + simple specular/emissive**, not full PBR.

---

## 3. Target hardware budget (GeForce 8600 GS)

| Constraint | Budget |
|------------|--------|
| API | OpenGL 3.3 core-or-compat **or** D3D10 feature level 10_0 |
| Shaders | SM 4.0; avoid geometry/tessellation; keep PS simple |
| VRAM | Prefer **≤ 128–192 MB** UI textures total (share with OS/app); downsample panel atlases |
| Draw calls | Batch by material; ideally **&lt; 50** UI draws/frame |
| Geometry | Chassis = 1–4 quads/extrusions; knobs = low-seg cylinders (8–16); buttons = quads |
| Lighting | 1 directional + emissive LCD/LED; **no** shadow maps on UI |
| Resolution | Design for 1280×720 UI scale; scale with `rootScale` |
| CPU | UI must not steal real-time from DSP; update only dirty controls |

**Non-goals on this GPU:** ray tracing, SSAO, high-res environment maps, dense meshes, per-pixel parallax on entire panel.

---

## 4. Architecture that preserves 100% 2D usability

Goal is **behaviour parity**, not “looks 3D so hitboxes move.”

```
┌─────────────────────────────────────────┐
│  Existing RmlUi document + logic        │  ← keep as source of truth for layout/state
│  (IDs, events, firmware LED bindings)   │
└─────────────────┬───────────────────────┘
                  │ element bounds + state
                  ▼
┌─────────────────────────────────────────┐
│  UiScene3D (new, sc5/55 integration)    │
│  - Ortho/perspective camera (shallow)   │
│  - Mesh instances keyed by element id   │
│  - Materials from panel atlases         │
│  - Hit-test: project ray → same Rml ids │
└─────────────────┬───────────────────────┘
                  │
                  ▼
         GPU (GL 3.3 / D3D10 path)
```

**Parity rules:**

1. Every interactive control keeps the **same element id** and event path as 2D.
2. Hit testing either (a) stays in RmlUi screen space with 3D as pure visual, or (b) maps 3D picks back to the same ids — never a second conflicting layout.
3. Knob rotation angle = same normalized value as 2D sprite frame index.
4. LED on/off/colour = material/emissive swap driven by existing firmware poll.
5. Settings/playlist remain readable; depth is shallow so text stays legible.

**Recommended first visual approach (8600-safe):**

- Chassis: single subdivided plane **extruded** slightly (bevel) with **existing panel PNG** as diffuse.
- Controls: quads or simple meshes aligned to **current dp positions** from RML.
- Knobs: true 3D cylinders with atlas from `knob.png` / `value_knob.png`.
- LCD: inset quad + emissive text render target (low res).
- Optional subtle camera parallax only if frame time allows; default static view matching 2D framing.

---

## 5. Phased delivery (work only in sc5 control plane)

| Phase | Deliverable | Success criteria |
|-------|-------------|------------------|
| **0** | This inventory + plan | Merged to sc5 `docs/` |
| **1** | Machine-readable element map (JSON) extracted from RML positions | All ids from emu88Player.rml listed with box + model class |
| **2** | Offline atlas builder (downsample panels for 512 MB class GPUs) | Max atlas size capped; CI cached |
| **3** | GL 3.3 prototype: one device (e.g. SC-88Pro) chassis + volume knob 3D, Rml hit path unchanged | Visual 3D chassis; 2D logic intact; host-runner build |
| **4** | All modelLegacy buttons/LEDs as depth quads | Pixel parity of hit targets |
| **5** | SC-880 / 8850 / CM / MV-30 variants | Per-model mesh sets |
| **6** | Settings + part editor 3D chrome | Full app navigable |
| **7** | Perf pass on 8600 GS class limits (draw call, texture mem) | Stable UI frame budget while audio runs |

No phase claims “100% done” until phase 7 acceptance tests pass on target-class hardware or a software GL budget that matches it.

---

## 6. CI / cache (AGENTS.md)

- Builds remain on **GitHub-hosted runners** (`windows-2022`), not the user PC.
- Cache CMake `build/`, any generated atlases, and dependency downloads.
- Artifacts: Windows x64 player builds; later optional `ui3d-atlas` artifact.
- Do not require the user to install a GPU toolchain locally for routine work.

---

## 7. Acceptance definition (when we may say “done”)

1. Every control listed in §2 responds identically to 2D (MIDI/firmware side effects unchanged).
2. All device models that currently have panels still selectable and operable.
3. UI texture + mesh budget within §3 on GeForce 8600 GS class limits.
4. Playlist, settings, part editor usable without falling back to a broken 2D-only mode unless user opts out.
5. Evidence: host-runner build + artifact + (when available) GPU timing notes.

Until then, report **phase status only**, never a false “100% complete.”
