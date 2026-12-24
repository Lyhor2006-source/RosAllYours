# 0xposeidon Extracted Source & UI Build

Extracted from `Payload/client.app/Frameworks/0xposeidon.dylib` (ROS Hariki iOS v155).

## Directory Layout

- `python/0xposeidon_hariki.py` — **Original 1,994-line Python source** decrypted directly from the embedded `0xposeidon_hariki.py.rsc` (AES-256-CBC + HMAC-SHA256 + zlib):
  - BigWorld entity loop, W2S projection, bone/skeleton mapping
  - Camera Aimbot (`_pb_aim`, `_pb_rotate_camera`)
  - Silent Aim & bullet ray redirection (`_pb_silent`, `_pb_wray`, `_pb_silgen`)
  - X-Ray / Chams (`_PbXRayController`, `_pb_xray_sync`)
  - Visibility, team/squad, knocked, bot, and weapon detection
  - IPC output to `Caches/0xposeidon/.surface_data.bin` & `.surface_stat.bin`, config input from `aim_cfg.txt`
- `python/manifest.json` — Original embedded support manifest (`schema: 3`, `build_id: 20261213T163337665429Z`)
- `src/` — Clean, license-free Objective-C++ / C++ reconstruction of the native dylib & Dear ImGui/Metal UI:
  - `CheatConfig.h` — All 4 tabs' settings + `aim_cfg.txt` 100-float serializer + `EspSnapshot` structs
  - `PythonBridge.h/.mm` — Python 2.7 C-API resolver (exact v155 `client` offsets + `dlsym` fallback), `poseidon_runtime_mod` bootstrap, `aim_cfg.txt` writer, `.surface_data.bin` reader
  - `ESPRenderer.h/.mm` — ImGui DrawList renderer (2D/Corner Box, ESP Lines with 4 origins + Floating Bar height, Health Bar, Player Name, Distance, Edge Arrows, Enemy Count, Crosshair, FOV Circle)
  - `MenuUI.h/.mm` — `ROS HARIKI | 0xposeidon PRO` 4-tab ImGui UI (`ESP`, `Aim`, `Memory`, `Settings`) with glass card layout, pill toggles, dropdowns, and sliders
  - `MetalOverlay.h/.mm` — `MTKSurfaceCompositorView` (`MTKView` + `UIVisualEffectView` blur + capture protection + touch passthrough + 3-finger tap toggle + `__attribute__((constructor))` bootstrap)
- `Makefile` — iOS `arm64` dylib build file (Xcode iPhoneOS SDK / Theos)
- `reference_decompiled/` — Raw Ghidra pseudocode of the original binary's core functions (for cross-referencing exact VM scan signatures in `FUN_00046318.c` and native Python C-API bindings in `FUN_00062154.c`)

## Building

The Memory tab's v155 thrown-bomb freeze is implemented in
[`src/BombFreezeScript.inc`](src/BombFreezeScript.inc); see
[bomb freeze behavior and verification](docs/bomb-freeze-v155.md).
Gun Scale uses [`src/GunScaleScript.inc`](src/GunScaleScript.inc) and
config slot 73 for the local player's gun appearance (0.5–4x), with
per-transform rollback. See [Gun Scale evidence and checks](docs/gun-scale-v155.md).
The ESP tab's **Guns, Ammo, Scopes** switch uses the v155 `DtsProp` item types;
see [Loot ESP evidence and frame budget](docs/loot-esp-v155.md).

1. Download Dear ImGui (v1.90+) into `third_party/imgui/`.
2. Run `make` on macOS (Xcode iPhoneOS SDK) or with Theos to produce `0xposeidon.dylib`.
3. The current `PythonBridge` executes the encrypted embedded payload. After changing `python/0xposeidon_hariki.py`, regenerate it with `python tools/embed_payload.py` using the existing `RYOMENX_PAYLOAD_KEY` environment variable, then rebuild the dylib. The `src/*Script.inc` features compile directly into the bridge and need only a dylib rebuild. The macOS workflow in `.github/workflows/build.yml` performs payload generation and the CMake iOS build.

## Silent Aim checks (iOS v155)

For X-Ray and Hide in Recordings behavior and device validation, see
[X-Ray capture routing](docs/xray-capture.md).

Run the host regressions from the repository root:

The native config integration tests require a C++17 compiler (`CXX`, `c++`, or `g++`).

```sh
python -m unittest discover -s tests -p test_silent_runtime.py -v
python -m py_compile python/0xposeidon_hariki.py
```

These exercise class discovery, tuple/generator ray results, normal FOV and 360 selection, changed filters/player selection, camera movement, expired frames, and entity replacement with mocked game objects. They do not verify the v155 engine's runtime ray API or hits on a device.

The tests also compile the production serializer and pass its output through Python's owner-enabled shot validation. See [the v155 investigation](docs/silent-aim-v155.md) for the reproduced timestamp rejection bugs, package hashes, static firing-path observations, and remaining device check.

After installing a rebuilt dylib, enable one silent mode and fire at an eligible target. Inspect `Caches/0xposeidon/feature-runtime-state.json`: `silent_hook_classes` should be positive, `silent_target_id` should identify the target, and `silent_ray_calls` and `silent_redirects` should increase while firing. Zero hook classes means the loaded classes do not expose the expected `getRayTrajectory` API; hooks with no ray calls mean the active weapon does not use those methods. `silent_error` records selection exceptions or missing hook classes. Verify normal mode respects its FOV and 360 mode can select a target behind the camera. Observe actual hits separately; redirect counters alone do not establish hit registration.
