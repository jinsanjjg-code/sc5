# ui3d Phase 3 prototype

OpenGL **3.3** visual prototype for 88emuPlayer chassis + volume knob.

- Canvas: 612×187 dp (matches RmlUi body)
- Chassis: extruded plane (depth 12) with procedural panel albedo
- Volume knob: 16-seg cylinder at map position (112+14, 24+14), r=14
- Shading: single-pass NdotL (8600 GS / SM4.0 safe)
- **Hit testing stays in 2D RmlUi** — this binary is visual geometry only

## Build (host runner)

```bash
python3 -m pip install glad
python3 -m glad --profile=core --api=gl=3.3 --generator=c --out-path=ui3d/third_party/glad
cmake -S ui3d -B build-ui3d -DCMAKE_BUILD_TYPE=Release
cmake --build build-ui3d --parallel
xvfb-run -a ./build-ui3d/ui3d_phase3 --headless
```
