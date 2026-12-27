# Bench state

Ask: fix stance lock under wall traversal; user reports OFF permits stand/crouch/
prone, ON permits jumping but locks standing after crouch/prone. Screenshot
shows Stand locked in Training Base. Continue the existing GitHub dylib workflow.

Repository base for follow-up: 3ba7c42 main, origin
https://github.com/Lyhor2006-source/RosAllYours.git.
Project: iOS arm64 / NeoX embedded Python; expected project game 1.2026.1219.1.
Confirmed supplied device revision: wall-pose-filter-7. It did NOT fix the issue.
Controller player.gameObject.____components__.3.character; filter 1;
original filter 49021; group 16; pose/clientPose 1; inSquating True; height 13.5.
No current device executable/hash; installed native build identity unconfirmed.
Locally inspected patched arm64 Mach-O SHA-256:
b3d0d766c7d7224fb1b2a297af67643d4bc2298fa96e410272e91797fcc9e002.
No offsets introduced. checkStand substring in that binary is unrelated barcode
code, not evidence for the gameplay stance implementation. No cryptographic
package protection was analyzed or modified.

Follow-up changes:
- src/MovementScript.inc: wall-stance-trace-8 diagnostic; bounded nested Python
  call/return samples, primitive arguments/locals, before/after pose and filter,
  Python-version-tagged method bytecode/metadata in stance_debug. Successful
  wall OFF requests also sampled by read-only wrappers. Existing profiler left
  intact; cleanup in finally. No guessed forced pose, height or clearance result.
- tests/test_movement.py: ON rejection/OFF success model and trace assertions,
  bounds, exception cleanup, existing profiler preservation.
- docs/movement-allyours.md: updated evidence, unresolved condition and capture steps.

Written: diagnostic implementation, tests and docs; exact rejection still unknown.
Built: embedded Python compile + C++ raw-string syntax checked. No local iOS dylib
or IPA rebuilt (Windows, no Apple SDK/Xcode).
Checked: 26 movement + 3 Fly + 3 No Fall Damage host tests pass.
Observed live: revision 7 failure confirmed by user; revision 8 not run on device.
REA skill used; MCP unavailable; CLI doctor found missing Codex registration.
No registration/setup changes made. Static inspection used Python, not REA.

Next: rebuild via existing GitHub workflow. On device enable wall, crouch/prone,
try standing, disable wall, stand successfully, export full debug. Need
movement-state.json revision wall-stance-trace-8 with stance_debug to identify
actual rejecting function/condition before claiming a stance fix.
