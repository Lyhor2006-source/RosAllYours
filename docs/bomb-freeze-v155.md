# Freeze Thrown Bombs — ROS Hariki iOS v155

The Memory tab now has a session-only **Freeze Thrown Bombs** toggle. It targets
the v155 `DtsBombSummonEntity` and `DtsBombCarrierSummonEntity` classes found in
the supplied IPA. The hook is installed after the encrypted support payload is
loaded and checks config slot 72; a missing or older-than-five-second config
disables it. The hook uses Python class methods, not an invented native offset.

## Measured path

Archive entry 2239 (`entities/DtsBombSummonEntity.py`) creates the bomb model in
`enterWorld` and initializes `BombRigidMotor` in `initMotor`. Its hit,
ground-contact, and timeout methods reference `doExploedAndNotifyServer`.
Entry 2951 (`entities/iDtsExplode.py`) then references `cell.explode`, SFX,
sound, range/raycast checks, and `cell.takeDamage`. Entry 1787
(`DtsBombCarrierSummonEntity`) overrides `initMotor` and has a delayed detonation
callback. Entry 497 (`entities/iDtsMultipleExplode.py`) independently creates
explosion and sub-effect SFX and runs repeat damage callbacks. The original
v155 `script.npk` SHA-256 is
`ace464e41ae5f1d35cb864214aeabb1f7208c4b387477760c5a80f2983b1fe38`.

While enabled, the runtime places a newly spawned bomb at its `throwPos` and
does not start its motor. It stops an already active bomb motor on the next
0.3-second tick. The class wrappers suppress local impact, timeout,
detonation, damage-request, and bomb SFX callbacks. The shared v155
`iDtsExplode` and `iDtsMultipleExplode` handlers are now wrapped too, so
secondary grenade and RPG explosion SFX and repeat callbacks are suppressed
while enabled. Existing SFX objects exposed by those handlers are stopped.
The wrappers defer to the original methods when disabled. The distinct
explosive-skill effect controller is outside these hooks.
Turning the toggle off restores the original methods for future events and
new bombs; it does not restart a motor already stopped while enabled.

The server can still remove an entity or apply damage independently. A server
despawn may make a frozen bomb disappear; this implementation does not retain a
destroyed game object. Visual effect resources embedded in a model or spawned
through other controllers may be outside these callbacks. Those outcomes
require a v155 device check.
This toggle does not claim HP immunity.

## Verification

From `0xposeidon/`:

```sh
python -m unittest discover -s tests -p test_bomb_freeze.py -v
```

The host smoke check exercises spawn placement, suppressed callbacks,
carrier behavior, shared explosion callbacks, an already active explosion SFX,
an already moving bomb, disabling, and stale config. It does
not prove target behavior. `Caches/0xposeidon/bomb-freeze-state.json` reports
hooked classes and methods, visible bombs, visible explosion entities, stopped
effect entities, intercept counts, and errors on a
device. A v155 device test should throw one bomb locally and one remotely,
check that each model stops, inspect smoke and audio, then compare HP and
server despawn behavior separately.

The native dylib requires macOS with Xcode's iPhoneOS SDK and Dear ImGui under
`third_party/imgui`. The new hook is compiled as
`src/BombFreezeScript.inc` through `src/PythonBridge.mm`; it does not require
regenerating the encrypted payload. The existing payload still needs a matching
KeyAuth payload key at runtime.
