# Loot ESP — ROS Hariki iOS v155

The ESP tab has one **Guns, Ammo, Scopes** switch. It labels nearby ground loot
with type, prop ID, and distance. The ESP Range slider also limits loot range.
No item IDs or native offsets are guessed.

## v155 evidence

The supplied `script.npk` has SHA-256
`ace464e41ae5f1d35cb864214aeabb1f7208c4b387477760c5a80f2983b1fe38`.
Archive entry 3610 (`entities/DtsProp.py`) exposes `propID`, `position`, and
`propData`, where `propData` calls `getBattleGroundPropData(propID)`. Archive
entry 2597 (`common/item/DtsItem.py`) names these `PROP_TYPE` classes:
`PropTypeGun`, `PropTypeWildModeGun`, `PropTypeBullet`, and
`PropTypeGunComponentAim`. The last class maps to aiming components such as
scopes. `src/LootEspScript.inc` reads those exact types and uses the existing
payload's world-to-screen resolver. Config slots 74 and 75 carry enable and
maximum distance.

## Frame cost and diagnostics

When disabled, the callback checks the config once per second and does not
scan entities. When enabled, it scans at most 512 entity references every
0.35 seconds, projects at most 80 near candidates, and publishes the 48
nearest visible labels. A scan over 8 ms backs off to 0.7 seconds. Native code checks the small snapshot file at most every
0.1 seconds and renders at most 48 labels. `loot-esp-state.json` records scan
and match counts, scan time, and errors. Bomb freeze now avoids entity and module scans
while disabled, and Gun Scale avoids component probing while disabled.

Host checks: `python -m unittest discover -s tests -p 'test_loot_esp.py' -v`
and the native config fixture in `tests/gun_scale_config_check.cpp`.
Live frame time, battery use, classification, and label placement still need
measurement on a v155 iOS device. Host checks cannot prove unchanged FPS.
