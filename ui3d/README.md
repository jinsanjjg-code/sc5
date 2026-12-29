# ui3d Phase 4 prototype

OpenGL **3.3** visual prototype for 88emuPlayer:

- Chassis extruded plane 612×187 dp
- Volume knob cylinder (map position)
- **modelLegacy** buttons (29) + LEDs (4) as raised quads
- Panel albedo from `sc88pro_panel.png` (RAW3, max edge 1024)
- NdotL + small emissive (8600 GS safe)
- **Hit testing stays in 2D RmlUi**

```bash
python3 -m pip install glad Pillow
python3 -m glad --profile=core --api=gl=3.3 --generator=c --out-path=ui3d/third_party/glad
python3 tools/panel_to_raw.py --in path/to/sc88pro_panel.png --out artifacts/panel.raw --max-edge 1024
cmake -S ui3d -B build-ui3d -DCMAKE_BUILD_TYPE=Release && cmake --build build-ui3d -j
xvfb-run -a ./build-ui3d/ui3d_phase3 --headless --panel artifacts/panel.raw
```
