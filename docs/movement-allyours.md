# All-Yours movement correction (1.2026.1219.1)

Target: NeoX, iOS arm64. Source correction in MovementScript.inc; no new native binary patches or offsets are applied at runtime.

## Static evidence

Inspected with Python 3 and Capstone 5.0.7 on Windows. Addresses below are file offsets in Payload/client.app/client (preferred image base 0x100000000).

Original IPA member SHA-256: f7f0ffc32c3aa104a5431bf32ea5ef00bfb9b5f391e89c1a9424c66f01be865e.
Workspace extracted/patched client SHA-256: b3d0d766c7d7224fb1b2a297af67643d4bc2298fa96e410272e91797fcc9e002.
The ranges cited below match byte for byte between these two files.

- At 0x384A840..0x384A9B0, embedded Chinese documentation describes set_global_speed_rate/get_global_speed_rate as global animation/effect playback speed. This is not evidence of player movement scaling.
- Character method table at 0x3839500 references setWalkDirection binding 0xDB4294, which passes implementation 0xDAFF0C to its dispatcher. The implementation loads 0x42700000 (60.0f), multiplies each input component, and stores at Character + 0xFC.
- getWalkDirection at 0xDB44B8 reads that stored vector through 0xDBD684; the latter directly loads three floats. Conversion helper 0xDBD148 copies three floats. Getter and setter are not symmetric.
- Character getset table at 0x3839120..0x38394B8 includes writable position, filter, group, verticalVelocity. groundGroup is read-only. Character's listed methods do not include setGravity/getGravity.
- position setter 0xDB6610..0xDB66EC copies the supplied position, updates internal state, and calls 0xDB06B0. Actual gameplay/server acceptance remains unverified.

To reproduce: read the original member using Python zipfile.ZipFile.read, hash with hashlib.sha256, and disassemble the code ranges with capstone.Cs(CS_ARCH_ARM64, CS_MODE_ARM). Use preferred VA = file offset + 0x100000000 for these ranges. The UTF-8 C strings and pointer tables can be inspected directly in the same member. No REA decompilation was performed; its MCP registration was unavailable in this session.

## Implementation and limits

Speed adds horizontal velocity * elapsed time * (scale - 1) through Character.position, leaving the existing movement input unchanged. Wall traversal instead integrates horizontal velocity from a retained position and holds its activation altitude, including over water. It does not climb slopes automatically. Controller lookup follows only the local player's reachable attributes, including slots/native descriptors. Removal of the player, controller replacement, disabled or missing/stale config restores collision settings. Elapsed time is capped after suspension.

A running game's input may differ from these native interfaces, swimming may change or zero the movement vector, and authoritative updates may correct position. These require device verification; host mocks cannot establish wall/water traversal or server acceptance. movement-state.json reports controller selection, successful position assignments and exceptions, not proven traversal.

## Checks and build

From the repository root:

```sh
python -m unittest discover -s tests -p test_movement.py -v
python -m unittest discover -s tests -p test_no_fall_damage.py -v
```

Observed: 11 movement regressions pass, including native raw-string compilation with g++; 3 existing No Fall Damage regressions pass, including native config serialization. No Fall Damage behavior was not changed by this correction. Tests use mocked engine objects.

The movement include compiles directly into PythonBridge.mm, so it requires a new dylib. The macOS build workflow pins ImGui v1.90.9 and builds iOS arm64 with Xcode. Windows lacks the Apple SDK; no new dylib or IPA was produced here. Existing dylib/IPA output files still contain the previous code.

On macOS, use the existing .github/workflows/build.yml configure/build sequence. After obtaining the rebuilt dylib, place it in ../dylib/0xposeidon.dylib and run:

```sh
python ../scripts/build_patched_ipa.py
```

Device check: enable each feature separately while moving, then together; test a wall and water boundary, disable and respawn. Inspect Caches/0xposeidon/movement-state.json and verify actual displacement/held altitude. Test No Fall Damage separately with wall traversal disabled and compare health before/after a fall.

## Training recheck

The installed-output dylib inspected after commit 55f758f contains both movement and Fly code. Presence of those scripts does not establish their execution. Both resolvers previously missed native properties with component-style names and controllers nested in dict/list/tuple component containers. Both now inspect those paths within bounded local-player searches. This reproduces and corrects a lookup limitation; training's actual component path remains unknown without runtime evidence.

The revised diagnostics include revision training-probe-2, player type, lookup member inventory, config freshness/read errors, callback tick count, velocity, requested position and immediate readback. Readback does not establish persistence through the next physics/server update. No new game offsets were introduced.

Observed after the recheck: 14 movement tests and 2 Fly tests pass, including native-property/container discovery for both resolvers and diagnostic contents. iOS build and device execution remain unavailable here. This recheck did not replace the dylib or IPA output. Obtain Caches/0xposeidon/movement-state.json and fly-state.json while toggled on and moving in training. If those files are absent, obtain bootstrap-state.json and .py_err_full.txt instead to diagnose script startup before further movement changes.


## Stance filter correction: wall-pose-filter-7

The supplied device diagnostic identifies PlayerBattleGroundAvatar and controller
player.gameObject.____components__.3.character, original filter 49021, terrain
filter 1, group 16, and repeated pose requests returning None. It does not include
an executable hash or the implementation of the native/gameplay clearance checks;
None alone does not establish that a pose request succeeded or failed.

The previous wall-pose-grace-6 wrappers restored the solid filter for 0.35 seconds
on every stance callback. This reintroduced wall/prop collisions while overlapping
geometry. The correction keeps the dynamically resolved terrain-only filter
before and after native pose callbacks, including exceptions. Native pose
arguments, return values, and exceptions are preserved. No pose IDs, heights,
clearance results, or gameplay state fields are forced.

Hooks apply only to the current local player with fresh wall configuration.
Disabling, replacing the player/controller, or restoring movement removes the
class wrappers; payload re-execution unwraps the previous revision first.
Existing local onEnterLockArea suppression remains scoped to active wall mode.

Written: src/MovementScript.inc and tests/test_movement.py.
Built: embedded Python compiles and the C++ raw-string syntax check passes.
No iOS dylib/IPA was rebuilt on this Windows host; Apple SDK/Xcode is absent.
Checked: 22 movement, 3 Fly and 3 No Fall Damage host regressions pass.
Observed live: not tested with this revision. Host stance tests model an overlap
whose clearance depends on the controller filter. Independent scene queries in
the actual game could still reject a stance change and require device evidence.

Run from the 0xposeidon directory:

```sh
python -m unittest discover -s tests -p test_movement.py -v
python -m unittest discover -s tests -p test_fly.py -v
python -m unittest discover -s tests -p test_no_fall_damage.py -v
```

Build with the existing .github/workflows/build.yml on macOS. Its exact native
configure/build commands, after the workflow prepares the payload and ImGui, are:

```sh
cmake -S . -B build -G Ninja -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT="$(xcrun --sdk iphoneos --show-sdk-path)" -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=14.0 -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY -DCMAKE_BUILD_TYPE=Release -DIMGUI_DIR="$PWD/third_party/imgui"
cmake --build build --config Release -j
```

Device verification after installing the rebuilt artifact: confirm revision
wall-pose-filter-7, enable wall traversal, overlap a wall and a prop, and perform
stand/crouch/prone/stand transitions. Confirm actual animation and capsule height
change, filter remaining terrain-only during transitions, and full filter
restoration after disabling outside geometry. Obtain fresh diagnostics if the
pose still locks; host tests cannot establish native clearance-query behavior.


## Device rejection follow-up: wall-stance-trace-8

Revision 7 is confirmed running by the supplied new device log. The screenshot
shows Stand locked; pose/clientPose remain 1 and inSquating remains True while
filter is 1. The user confirms normal stand/crouch/prone transitions with wall
disabled, while jumping remains possible with wall enabled. Therefore revision 7
has not fixed the device issue. The previous overlap-only host test did not
model the actual rejection condition. The exact condition remains unknown.

The revision 8 diagnostic retains the collision behavior but captures up to 24
requests per method (changePose/checkStand) and wall ON/OFF combination, keeps
the last six requests, and stores up to 32 Python code descriptions. Each request
includes collision filter, wall flag, before/after pose fields, nested Python
calls/returns, primitive arguments, and primitive return-frame locals. Method
metadata includes interpreter version, bytecode, constants and referenced names.
This allows Python 2 game code to be inspected without interpreting it as host
Python 3 code. An existing profiler is preserved. The profiler is removed in
finally, including on engine exceptions. Other players are not sampled.

Read-only stance wrappers remain installed for the current player when wall is
disabled so successful OFF requests can be compared. Collision mutation and
lock-area suppression still require active local wall mode. Restore/reload
removes class hooks before installing the current wrappers.

The new stance_debug object is embedded in movement-state.json, using the same
debug export as before. Revision 8 is diagnostic instrumentation, not a proven
stance fix. Capture sequence: enable wall, crouch/prone, attempt standing; disable
wall and stand successfully; export debug immediately so both requests remain
in the six-request history. Confirm revision wall-stance-trace-8 and include the
whole stance_debug object.

Checked: 26 movement + 3 Fly + 3 No Fall Damage regressions pass, including a
mock of rejection ON and success OFF, profiler preservation, bounded history and
exception cleanup. Native iOS build/device execution is not available locally.
Local static inspection: patched arm64 Mach-O client SHA-256
b3d0d766c7d7224fb1b2a297af67643d4bc2298fa96e410272e91797fcc9e002;
no Stand locked string or changePose/checkPoseState implementation found in that
executable. The checkStand substring hit belongs to an unrelated barcode symbol.
REA MCP is absent from this session; installed CLI doctor reports missing Codex
registration. No configuration was changed. These static checks used ordinary
Python file/package inspection, not REA decompilation.


## Export correction: wall-stance-export-9

The supplied revision 8 export ends inside the bytecode field of the diagnostic
helper _pb_move_read_cfg. PythonBridge::ExportErrorLog read at most 8191 bytes
per file, so movement-state.json lost its request history/results and JSON closing
braces. This is a confirmed exporter defect, not evidence of the rejecting
stance condition. The surviving metadata includes Avatar.changePose and runtime
cell shim functions _st_cell, _CellSpy and _change_pose. No shim source was found
in this repository; no behavior or attribution is inferred beyond those names.

The bridge now uses src/DiagnosticFile.h to read in chunks up to 1 MiB per file.
Files above that limit get an explicit truncation notice instead of silently
appearing complete. The profiler excludes its own source file to avoid spending
the code/event budget on diagnostic helpers. Hook installation reserves metadata
for the pose methods before nested calls fill the registry. Revision is now
wall-stance-export-9. This changes diagnostic collection/export, not stance rules.

Checked: 27 movement tests and 1 native export regression pass. The export test
compiles and runs the production reader against 30 KB JSON, verifies results at
the end survive, checks exact-limit output, explicit truncation and absent/empty
files. The GitHub build workflow also runs this check. No local iOS build/live
execution occurred; existing output files are unchanged.

Next capture: after installing revision 9, reproduce ON failure then OFF success
and export the complete debug. Verify movement-state.json closes before the next
section and includes stance_debug.requests. If available, the original device
Caches/0xposeidon/movement-state.json from revision 8 also contains the missing
information without requiring a new reproduction; only the old exporter cut it.
