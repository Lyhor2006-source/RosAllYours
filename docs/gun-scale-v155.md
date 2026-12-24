# Gun Scale — ROS Hariki iOS v155

The Memory tab has a session-only **Gun Scale** toggle and 0.5–4x slider.
It scales the local player's gun appearance transform and restores the original
scale when disabled, the config becomes stale, or an appearance is replaced.
It checks the appearance's owner and `DtsWeaponType.Gun`, so grenade and enemy
models are excluded. A diagnostic file is written at
`Caches/0xposeidon/gun-scale-state.json`.

## Build evidence

The supplied v155 `script.npk` SHA-256 is
`ace464e41ae5f1d35cb864214aeabb1f7208c4b387477760c5a80f2983b1fe38`.
Decoded archive entries 2270 (`weapon/appearance/WeaponFPAppear.py`), 2917
(`weapon/appearance/WeaponTPAppear.py`), and 3811
(`weapon/appearance/WeaponFPPAppear.py`) expose `Awake`, `onLoadModel`, and
`doSetRail`. The first two refer to `gameObject.transform.localScale` and
`TPS_WEAPON_SCALE`; the third owns the FPP weapon model. Entry 2917 checks
`weaponData.weaponType` against `DtsWeaponType.Gun`. These are Python class
hooks in the supplied archive, not guessed native offsets.

`src/GunScaleScript.inc` is compiled into `PythonBridge.mm` and starts after
the existing embedded support payload. It captures appearance instances on
model load and rail updates, and probes `GetComponent` for an already loaded
weapon. Config slot 73 contains the scale factor (1.0 while disabled) and slot
42 is the timestamp. A stale config restores recorded transforms. The
diagnostic `captured`, `scaled`, `hooked_methods`, and `error` values identify
which stage is working on device.

## Verification

Run `python -m unittest tests/test_gun_scale.py -v` in `0xposeidon/`.
The host check covers local gun ownership, exclusion of enemy guns and
grenades, no cumulative scaling, factor changes, disabling, and stale config.
An iOS v155 device is required to confirm component ownership and visual
behavior in a live match. The native dylib requires macOS, the iPhoneOS SDK,
and the project's Dear ImGui dependency to build.
