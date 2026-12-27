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


Latest follow-up: user supplied Pasted text.txt attachment
C:/Users/Lyhor/.codex/attachments/32c03f37-9feb-4b31-a213-616cc24f2356/Pasted text.txt.
The movement JSON is truncated inside diagnostic metadata; request/results are
missing. Confirmed ExportErrorLog has a single 8192-byte buffer reading 8191
bytes. Surviving metadata shows game Avatar.changePose plus runtime <string>
cell shim functions _st_cell/_CellSpy/_change_pose; shim source absent from repo.
Do not claim an exact rejection condition from this incomplete export.

Revision wall-stance-export-9 changes:
- src/DiagnosticFile.h: reusable chunked native diagnostic reader, 1 MiB limit
  and explicit truncation/read-error markers.
- src/PythonBridge.mm: ExportErrorLog uses reader instead of 8191-byte prefix.
- src/MovementScript.inc: skip own diagnostic source in profile, reserve metadata
  for pose methods during hook installation; diagnostic revision 9.
- tests/test_diagnostic_export.py: production C++ reader roundtrip >30 KB JSON,
  exact-limit output, truncation marker, missing and empty files.
- tests/test_movement.py: exclude own helpers and include checkPoseState metadata.
- .github/workflows/build.yml: add native export test to movement checks.
- docs/movement-allyours.md and this state: findings and capture instructions.

Written: export/trace correction; stance remains unresolved.
Built: native reader compiled and executed with g++; embedded Python/C++ raw
string checked; no native iOS dylib/IPA built locally.
Checked: 27 movement + 1 export tests pass.
Observed live: supplied revision 8 export proves collection ran but request tail
was cut; revision 9 is not device-verified.
Next: push/build revision 9, reproduce ON reject/OFF success, obtain complete
movement-state.json including stance_debug.requests. Alternatively the original
revision 8 device JSON already has the missing tail; old clipboard export lacks it.
