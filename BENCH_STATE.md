# Bench state

Ask: fix wall traversal stance lock when standing from crouch/sit/prone inside walls or props.

Project: iOS arm64 / NeoX Python payload embedded via src/PythonBridge.mm.
Repository base: 409bc63. Expected game version in project docs: 1.2026.1219.1;
no fresh executable/hash supplied, so installed build identity is unconfirmed.
Supplied live log: revision wall-pose-grace-6; PlayerBattleGroundAvatar;
controller player.gameObject.____components__.3.character; filter 1;
original filter 49021; GROUP_TERRAIN 1; group 16. These are observations from
the supplied log, not new hardcoded constants. No offsets were introduced.

Changed:
- src/MovementScript.inc: remove solid-filter stance grace; preserve terrain-only
  filter before/after callbacks; scope to current player/fresh configuration;
  unwrap hooks on restore/reload; revision wall-pose-filter-7.
- tests/test_movement.py: overlap stance regression, nested callbacks, exceptions,
  config loss/staleness, player scope, existing lock-area behavior and hook reload.
- docs/movement-allyours.md: evidence, limitations, checks and native build command.

Written: complete source correction.
Built: Python source compiled by test harness; C++ raw-string syntax passes.
Native dylib/IPA: not rebuilt; Windows host has no Xcode/iOS SDK. Existing
binary outputs do not contain this correction.
Checked: 22 movement + 3 Fly + 3 No Fall Damage tests pass.
Observed live: this correction has not run on the device. Original gameplay
clearance code is unavailable; independent scene checks remain unverified.

Next: build using existing macOS workflow; install output; verify diagnostic
revision wall-pose-filter-7 and actual stand/crouch/prone changes while overlapping
geometry. Check controller height and filter, then disable outside geometry and
confirm the original filter returns.
