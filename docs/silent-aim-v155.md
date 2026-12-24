# Silent Aim / 360 / Target investigation

## Target identity and static evidence

Inspected the supplied `original_ipa/ROS-Hariki-iOS-v155-unsigned.ipa` with
Python `zipfile`/`plistlib`, `struct`, Capstone, cryptography, xdis, and the
workspace's NeoXtractor rotor implementation. Package metadata:

- Bundle: `pro.hariki.ros`, version `2.0.155`, build `1.610637.617289`.
- `client`: 63,028,880 bytes; SHA-256
  `27ebb92b0d774bef1d56c21fccf339a58be101ca835c7eb710b4ef94b5c47fce`.
- `script.npk`: 51,783,198 bytes; SHA-256
  `ace464e41ae5f1d35cb864214aeabb1f7208c4b387477760c5a80f2983b1fe38`.
- Archive index: file offset `0x314727a`, 3,983 records of 28 bytes.

Capstone identified references to `redirect.nxs` at client file offsets
`0x103cc14` and `0x103ce78`. The first loader path calls an AES block decoder
at analysis VA `0x101da6468` before reading the marshal object. These are
unslid analysis addresses, not device runtime VAs. The matching redirect
archive entry is index 3912, signature `0xfb54f059`.

Decoding this loader revealed the actual script rotor key. Using that key,
then zlib, XORing the first 128 bytes with `0x9a`, and reversing the buffer
decoded all 3,982 remaining entries. String metadata additionally uses
`byte ^ ((length - index - 1) & 255)`. This recovered Python metadata, not
complete decompilation of the customized opcodes.

Observed metadata:

- Entry 444, `weapon\MechanicalEvaluator.py`, defines
  `getRayTrajectory(self, bulletCount, rail)` with the generator flag set.
- Entry 2265, `weapon\BulletRayShot.py`, contains references to
  `mechanicalEvaluator.getRayTrajectory` in `doFireShot` and
  `rayShotToRangeShot`.
- Entry 106, `weapon\BulletDtsFlyShot.py`, also references that evaluator.
- Entry 3320, `weapon\logic_ctrls\DtsWeaponManagerV2.py`, defines a class named
  `WeaponManager` and references `_weapon` and `_curRail`.

These observations support the existing hook name and local weapon interface.
They do not prove that a hook was installed or called on the user's device.

The reproducible local extraction script and full metadata inventory are in
`D:/RosHariki/analysis_v155/silent_check/decode_inventory.py` and
`script-inventory.json`. They depend on the supplied local binary/package and
NeoXtractor tree; extracted proprietary game scripts are not added to this repo.
REA MCP was unavailable. Its CLI Ghidra analysis was stopped before completion;
no conclusions depend on that incomplete analysis.

## Confirmed rejection bugs

1. The C++ config serializer used the stream's default six significant digits.
   An input heartbeat of `1797372000.125` serialized and parsed as
   `1797370000`, making a fresh config appear `2000.125` seconds old. Python's
   production owner path, enabled by slot 54, rejects ages outside `[0, 5]`.
   The same rounding can corrupt a selected entity ID: `123456789` is not
   exactly preserved by six significant digits. The serializer now uses the
   classic locale and `max_digits10`, keeping the existing 100-value protocol.

2. `_pb_owner_ray_valid` captured `now` before `_pb_retarget_silent` refreshed
   the selection timestamp, then required `now - selection_timestamp >= 0`.
   Refreshing therefore made the selection appear to be in the future. This
   sequencing bug was introduced by the previous cache-refresh patch. Sampling
   the clock after retargeting fixes it; freshness and owner checks remain.

3. Target-only mode used Aim Range for slot 11 instead of its displayed Silent
   Aim Distance. All three silent modes now serialize that distance equally.

4. An unavailable selected entity displayed as Auto while its ID remained
   active. The picker now displays `Unavailable (ID ...)`, preserving the
   deliberate lock until the user selects Auto or another player.

## FOV, trigger, and target-bone follow-up

Normal Silent Aim now keeps its FOV restriction even if legacy preferences
contain conflicting 360/Target flags. Choosing a silent mode switches off the
other two, and loading conflicting preferences prioritizes normal Silent Aim.
Off-screen points are rejected in normal mode. 360 and Target retain their
all-direction selection.

All silent modes now obey slot 1: Always, Scoped, Firing, or Scoped or Firing.
This is checked during selection and again through retargeting when a ray is
consumed. The v155 scope check uses `Globals.operateMode` and
`const.OperateModeType.SCOPE_SHOOT`; firing includes the current local rail's
`_isFiring`. Recovered entry 841 (`weapon\DtsRail.py`) references setting this
flag in `onFire` and clearing it in `onFireEnd`.

The UI mapping is Dynamic Crosshair -> 3, Head -> 0, Chest -> 1, Pelvis -> 2.
Fixed choices use the same joint at selection and ray consumption. Dynamic
previously became a fixed Head override during retargeting. It now compares
the projected head/chest/pelvis points again at ray use. For an off-screen 360
target without a usable projected bone, Dynamic chooses Chest.

The expanded suite has 26 passing tests, including trigger truth tables,
release between selection and ray use in every mode, conflicting FOV flags,
off-screen rejection, fixed-joint mapping, and Dynamic joint changes.

## Verification and remaining gate

Run from the repository root with Python 3 and a C++17 compiler (`CXX`, `c++`,
or `g++`):

```sh
python -m unittest discover -s tests -p test_silent_runtime.py -v
python -m py_compile python/0xposeidon_hariki.py
```

All 26 tests passed locally. The tests compile the production
`src/CheatConfig.cpp`, parse its actual output in Python, and exercise all
three modes through the owner-enabled wrapper with an advancing real clock.
They also verify foreign-rail rejection, expired/future config rejection,
exact timestamp/ID round trips, and target-only distance. The earlier tests
left slot 54 disabled and therefore missed both production rejection bugs.

C++ syntax checks passed. A linked headless ImGui v1.90.9 smoke run exercised
the Target page at widths 390, 844, and 1180 with an unavailable selected ID;
the lock remained intact without ImGui assertions.

The iOS dylib has not been built or run here. This Windows host lacks the Apple
iOS build environment, and `RYOMENX_PAYLOAD_KEY` is unset. The existing macOS
workflow regenerates the encrypted Python payload and builds the updated
serializer. Install that rebuilt dylib, then verify actual hit registration
for each mode on v155. Source changes or a loose Python file do not update
the currently installed encrypted payload.
