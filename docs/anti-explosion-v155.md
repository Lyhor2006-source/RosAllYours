# Anti-Explosion investigation: ROS Hariki iOS v155

## Build and evidence

Inspected `original_ipa/ROS-Hariki-iOS-v155-unsigned.ipa` using Python
`zipfile`, the repository's `analysis_v155/silent_check/decode_inventory.py`,
and `xdis`. The IPA contains `Payload/client.app/client` (63,028,880 bytes,
SHA-256 `27ebb92b0d774bef1d56c21fccf339a58be101ca835c7eb710b4ef94b5c47fce`)
and `Payload/client.app/script.npk` (51,783,198 bytes,
SHA-256 `ace464e41ae5f1d35cb864214aeabb1f7208c4b387477760c5a80f2983b1fe38`).
Both hashes match the files under `analysis_v155/silent_check/`.
The package version is `2.0.155`, build `1.610637.617289` (see
`docs/silent-aim-v155.md`).

The script archive index and the repository decoder locate these Python 2.7
code objects. The names and positional parameters below are decoded metadata
from the exact v155 archive, not inferred native addresses:

| Archive entry | Script / method | Observed metadata |
| --- | --- | --- |
| 2951 | `entities/iDtsExplode.py`, `damageCheck(self)` | References `BigWorld.player`, explosion position and range, `raycastCheck`, and `cell.takeDamage`. |
| 497 | `entities/iDtsMultipleExplode.py`, `damageCheck(self, explodeID)` | References the same player/range/raycast/damage path for multiple explosions. |
| 3471 | `entities/iCombatUnit.py`, `damage(self, srcAvtID, srcPos, weapon, hpDamage, hpCur, hitPart, hitType)` | General combat damage callback and message construction. |
| 2869 | `entities/Avatar.py`, `onDamage(self, srcPos, srcAvtID, damage, curhp, hitType, hitPart, weapon)` | Vibration, UI, and animation references. `set_hp(self, oldVal)` updates HP presentation. |
| 3926 | `common/shared/skill/skill_state.py`, `SkillStateInvincible._raw_activate/release` | References `host.setInvincible(True/False, const.INV_FLAG_SKILL)`. |

## Projectile and explosion paths in this IPA

These are method-level reference chains. The focused call sequences in the
next section have also been recovered from bytecode; the other branch
conditions and runtime authority remain unverified.

| Route | Exact v155 metadata | Boundary / effect |
| --- | --- | --- |
| Thrown bomb | Entry 2187, `weapon/BulletSkillShot.py` `_processBombFireShot` references `getDtsBombData`, `BOMB_ID`, and `BigWorld.player().cell.onDtsWeaponBombThrow`. Entry 2239, `entities/DtsBombSummonEntity.py`, uses `BombRigidMotor`; `onMotorHit`, `onMotorTouchGround`, and `onMotorTimeOut` reference `doExploedAndNotifyServer`. | Entry 2951, `iDtsExplode.doExploedAndNotifyServer` references local `doExplode` and `cell.explode`. Its `doExplode` references explosion and sub-effect SFX, sound, and an `IS_CLIENT` branch; `damageCheck` references range, raycast, and `cell.takeDamage`. |
| RPG / range gun | Entry 1840, `entities/DtsRangeGunSummonEntity.py`, defines `getRPGFlyType` with `FLY_TO_TARGET`, `FLY_TO_AIM`, and `FLY_NORMAL` names. `onMotorHit`, `onTrackMotorHit`, and `onMotorArrive` reference `doExploedAndNotifyServer`. Its module references `iDtsMultipleExplode`. | Entry 497, `iDtsMultipleExplode` has `explodeIDs`; `doExplode` references explosion/sub-effect SFX and sound, while `damageCheck(self, explodeID)` references the range/raycast/`cell.takeDamage` route. |
| Bomb carrier | Entry 245, `weapon/BombCarrierObject.py` `createBomb` references `cell.onDtsBombCarrierCreateBomb`. Entry 1787, `DtsBombCarrierSummonEntity._delayExplode` references `doExploedAndNotifyServer`. | This is another creation and delayed detonation route; shared explosion behavior is suggested by the names, but inheritance and the precise network sequence still need decoded instructions or a trace. |
| Explosive skill | Entry 718, `SkillSummonRPGLikeBomb.init` references `BOMB_ID`, `DAMAGE_CHECK_TYPE`, target conditions, and `createEntity`. Entry 3584, `SkillClientExplosiveSummonEntity.doExplode` references `EXPLOSION_RANGE`, `BigWorld.entitiesInCircle`, `canBeExploded`, and `cell.explode`. | Entry 671, `SummonExplosiveCtrl.applyBomb` references `CLIENT_EFFECT`, `BOMB_EFFECT`, `BOMB_SOUND`, `castNormalSfxInPool`, and `playAudioAtPos`. This path is distinct from both `iDtsExplode.damageCheck` methods. |
| Ordinary gun bullet | Entry 106, `BulletDtsFlyShot.py` `doFireShot` references `mechanicalEvaluator.getRayTrajectory` and `BigWorld.addDtsFlyBullet`. `DtsFlyBulletAppear_FP.onHitCallback` references `cell.dtsFlyBulletHit`, `broadcastShootHitEntity`, and separate hit-scene SFX. | This is a direct bullet-hit route. A hook limited to explosive entities would not cover ordinary gun damage or its impact effects. |

The normal explosion entity's `raycastCheck` references player, vehicle,
`canBlockExposive`, and scene raycasts; both explosion entities reference
`EXPLODE_RANGE_STATE_LIST` and `RAYCAST_CHECK`. This shows range and occlusion
data are involved, but their exact acceptance rules remain unknown.

## Measured v155 call sites

The `co_code` bytes have an additional encoding: each byte is XORed with its
distance from the end of that code object, modulo 256. After removing it, all
55 code objects examined from entries 497, 2951, and 3471 parse exactly with
the Python 2.7 instruction-width rule (`opcode >= 90` has two argument bytes).
The opcodes are still customized, including a combined local-variable/attribute
load (`0xA0`), so standard `xdis` mnemonics cannot simply be trusted. The
following local sequence is cross-checked by decoded variable and name indices,
call arity, and repeated patterns in small methods:

| Archive entry | `script.npk` encrypted entry file offset | Decoded marshal `co_code` offset | Method-relative call start | Recovered call sequence |
| --- | --- | --- | --- | --- |
| 2951 | `0x26bdda5` | `0xe6f` | `0xaf` | `self.cell.takeDamage(rangeStateIndex, self.raycastCheck())` |
| 497 | `0x849988` | `0x102d` | `0xa3` | `self.cell.takeDamage(rangeStateIndex, self.raycastCheck())` |
| 3584 | `0x2ed7249` | `0x17f` | `0x62` | `self.cell.explode(position, entIDs)` |

The file offsets select **encrypted, compressed archive entries**. The call
starts are offsets in **decoded Python method bytecode**. None is a native RVA,
runtime virtual address, HP field offset, or safe on-disk patch location.
`analysis_v155/silent_check/inspect_explosion_bytecode.py` checks the original
archive SHA-256 and independently verifies all three call sequences.

## Damage feedback and packaged audio

Entry 2869, `PlayerAvatar.onDamage(self, srcPos, srcAvtID, damage, curhp,
hitType, hitPart, weapon)` references `HitTypeEnum` values `SHOOT`, `SKILL`,
`VEHICLE_HIT`, and `BOMB`, plus `GRENADE_DAMAGE` and `BOMB_DAMAGE` SDK messages,
hurt vibration, UI messages, and damage animation checks. Entry 51,
`PlayerFPAppear.onDamage`, references appearance damage handling. Entry 1869,
`PlayerFPSound.onDamage`, references light and heavy hurt audio. These are
feedback paths; their suppression would not by itself establish that HP or
server damage is prevented. Entry 3471 `iCombatUnit.damage` is a separate
general damage callback. Entry 2869 `set_hp` references HP UI updates.

The IPA also contains `res/sound/exp_grenade.fsb`, `wp_rpg.fsb`, and
`wpn_super_rpg.fsb` (all `FSB5`). Their embedded sample names include
`grenade_01`, `grenade_hit`, `wep_rpg_exp`, `wp_rpg_fire`, and
`wp_superRPG_fire`. These prove the audio banks are packaged; they do not
identify a specific sound event at runtime or the visual effect resource path.

The two explosion methods inspect `BigWorld.player()` and issue damage requests
from this client's explosion entities. That does not establish who fired the
projectile or whether the server accepts the request as authoritative. The
other paths include received damage and presentation.
Metadata does not establish which paths the server accepts as authoritative,
whether all weapons use these paths, or whether suppressing a client callback
prevents an HP change. A client callback that merely hides effects would not
prove immunity.

## Why no native HP offset or working hook is supplied yet

The measured calls issue client-side explosion requests. The IPA does not
show that preventing these calls would stop damage from another player's shot,
or that changing received `onDamage`/`set_hp` callbacks would change the
server's HP state. There are at least three explosive routes plus ordinary
gun hits and distinct sound/visual effects. No single native RVA or HP field
offset has been measured that controls all of them. The remaining branch
conditions in the customized bytecode, received-damage authority, and
runtime outcome require further decoding or a v155 device trace.

A scan of the 63 MB `client` for 256-byte permutations found 71 candidate
windows, but none validated as a complete opcode map. The first test was
performed before the position-dependent `co_code` XOR was discovered; after
decoding that layer, no candidate yielded a coherent standard opcode stream
either. The interpreter appears to use customized opcodes, not only a simple
permutation.

The existing dylib embeds `python/0xposeidon_hariki.py` as encrypted
`src/RosPayloadData.cpp`, and regeneration requires the existing
`RYOMENX_PAYLOAD_KEY`. That key is absent from the current environment.
Consequently a source-only Python hook would not run in a rebuilt dylib here.

## Reproduce and finish the check

From `D:/RosHariki`, run
`python analysis_v155/silent_check/inspect_explosion_bytecode.py` to verify
the three measured call sites directly from the original `script.npk`.
`python analysis_v155/silent_check/decode_inventory.py` regenerates the full
archive inventory. Both require `xdis`, `cryptography`, and the workspace
`NeoXtractor` module.

Finish the v155 opcode semantics or trace these methods on a v155 device,
then verify: (1) an explosion request can be filtered only when its
victim is the local player, (2) the received HP value remains unchanged after
an explosion initiated by another player, and (3) explosion effects and other
damage routes are separately checked. Only after those checks can the Memory
toggle truthfully represent the requested all-source immunity.
