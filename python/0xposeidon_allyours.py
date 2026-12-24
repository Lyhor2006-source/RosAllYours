
# -*- coding: utf-8 -*-
import BigWorld
import os
import json
import time
try:
    unicode
except NameError:
    unicode = str
_PB_PATH = _POSEIDON_DIR + '/.surface_data.bin'
_PB_STAT = _POSEIDON_DIR + '/.surface_stat.bin'
globals().setdefault('_POSEIDON_SUPPORT_BUILD', '20261216-v155')
globals().setdefault('_POSEIDON_ESP_OFFSETS_READY', False)
globals().setdefault('_POSEIDON_ESP_XRAY_READY', False)
class _PBNotBattle(Exception):
    pass
_PB_ACTION_TS = 0.0
_PB_DIAG_TS = 0.0
_PB_EMPTY = False
def _pb_health_read(entity, field):
    import math
    try:
        value = getattr(entity, field, None)
        value = value() if callable(value) else value
        if value is None or isinstance(value, bool):
            return None
        value = float(value)
        if not math.isnan(value) and not math.isinf(value) and value >= 0:
            return value
    except Exception:
        pass
    return None


def _pb_health_sample(entity, inspect_all=False):
    import math
    # An explicit current value/getter takes precedence over a generic hp field.
    current_fields = ('curHp', 'curHP', 'currentHp', 'currentHP', 'curHealth', 'currentHealth',
                      'getHp', 'getHP', 'getHealth', 'hp', 'HP', 'health')
    current, maxima = {}, {}
    hp, hp_source = None, None
    for field in current_fields:
        value = _pb_health_read(entity, field)
        if value is not None:
            current[field] = value
            if hp is None:
                hp, hp_source = value, field
                if not inspect_all and field not in ('hp', 'HP', 'health'):
                    break
    result = {'hp': -1, 'max_hp': 100, 'current_source': hp_source, 'maximum_source': None,
              'current_values': current, 'maximum_values': maxima, 'reason': 'Current HP unavailable'}
    if hp is None:
        return result
    if hp_source in ('hp', 'HP', 'health') and len(set(current.values())) > 1:
        result['reason'] = 'Generic HP fields disagree; current HP source is unverified'
        return result
    hp_maxima = ('getMaxHp', 'getMaxHP', 'maxHp', 'maxHP', 'hpMax')
    health_maxima = ('getMaxHealth', 'maxHealth')
    fields = health_maxima + hp_maxima if 'health' in hp_source.lower() else hp_maxima + health_maxima
    maximum, maximum_source = None, None
    for field in fields:
        value = _pb_health_read(entity, field)
        if value is not None:
            maxima[field] = value
            # 50 absolute HP paired with a normalized maximum of 1 used to
            # become 1/1 and draw full. Try a compatible maximum first.
            if maximum is None and value > 0 and not (hp > 1.0 and value <= 1.0):
                maximum, maximum_source = value, field
                if not inspect_all:
                    break
    if maximum is None:
        if any(value > 0 for value in maxima.values()):
            result['reason'] = 'HP and maximum use incompatible units'
            return result
        maximum, maximum_source = 100.0, 'default_100'
    if maximum <= 1.0 and hp <= 1.0:
        hp *= 100.0
        maximum *= 100.0
    result.update(hp=int(math.ceil(min(hp, maximum))), max_hp=max(1, int(math.ceil(maximum))),
                  maximum_source=maximum_source, reason='OK')
    return result


def _pb_health(entity):
    sample = _pb_health_sample(entity)
    return sample['hp'], sample['max_hp']

def _pb_world_position(entity):
    import math
    try:
        point = getattr(entity, 'position', None)
        if point is None:
            return False
        return all(not math.isnan(v) and not math.isinf(v) for v in (point.x, point.y, point.z))
    except Exception:
        return False

def _pb_is_training_dummy(entity):
    if entity is None:
        return False
    try:
        if getattr(entity, 'isTrainingTarget', False):
            return True
    except Exception:
        pass
    try:
        name = ' '.join(cls.__name__.lower() for cls in type(entity).__mro__)
        return any(w in name for w in ('dummy', 'trainingtarget', 'practicetarget', 'targetdummy', 'shoottarget'))
    except Exception:
        return False

def _pb_gameplay_player(entity):
    if entity is None or not _pb_world_position(entity):
        return False
    name = type(entity).__name__.lower()
    if any(word in name for word in ('account', 'login', 'lobby', 'preview', 'selection')):
        return False
    if 'battleground' in name:
        return True
    view = callable(getattr(entity, 'getViewPos', None))
    camera = getattr(entity, 'camCtrlComp', None) is not None
    weapons = (hasattr(entity, 'dtsCurWeapon') and hasattr(entity, 'dtsWeaponMagazineBullets')) or any(
        getattr(entity, key, None) is not None for key in ('weapon_mgr', 'weapon_bag', 'weaponManager'))
    space = getattr(entity, 'space', None)
    space_id = getattr(entity, 'spaceID', None)
    world = space is not None or space_id not in (None, 0)
    mode_name = name + ' ' + type(space).__name__.lower()
    training = any(word in mode_name for word in ('rostopia', 'rostopt', 'training', 'freeparadise', 'paradise', 'sandbox', 'ugc', 'playground'))
    return bool(world and ((weapons and camera) or (training and (camera or weapons or view))))

def _pb_combat_entity(entity):
    if entity is None or not _pb_world_position(entity):
        return False
    classes = [cls.__name__.lower() for cls in type(entity).__mro__]
    name = ' '.join(classes)
    if 'battleground' in name and not any(w in name for w in ('car', 'vehicle', 'boat', 'bike', 'plane', 'drop', 'item', 'box')):
        return True
    if any(word in name for word in ('space', 'projectile', 'vehicle', 'bicycle', 'bike', 'motorcycle',
                                     'boat', 'helicopter', 'aircraft', 'truck', 'jeep', 'buggy', 'sedan',
                                     'dropitem', 'pickup', 'trigger', 'camera', 'account')):
        return False
    if any(cls.endswith(('car', 'bus', 'suv', 'van', 'kart', 'plane')) or
           cls.startswith(('car', 'battlegroundcar', 'dtscar')) for cls in classes):
        return False
    if _pb_flag((entity,), ('isVehicle', 'isCar', 'isBike', 'isBoat')):
        return False
    if _pb_is_training_dummy(entity):
        return True
    health = any(hasattr(entity, key) for key in ('hp', 'health', 'isAlive', 'isWounded', 'maxHp'))
    body = getattr(entity, 'model', None) is not None or any(callable(getattr(entity, key, None)) for key in ('getModelCenter', 'getViewPos'))
    avatar = any(word in name for word in ('player', 'avatar', 'character', 'robot', 'dummy', 'freeparadise', 'paradise', 'rostopia'))
    return bool((health or _pb_flag((entity,), ('isPlayer', 'isTrainingTarget'))) and body and (avatar or _pb_flag((entity,), ('isPlayer', 'isTrainingTarget'))))

def _pb_target_alive(entity):
    try:
        dead = getattr(entity, 'deadInGame', False)
        dead = dead() if callable(dead) else dead
        alive = getattr(entity, 'isAlive', None)
        alive = alive() if callable(alive) else alive
        if dead or alive is False or alive == 0:
            return False
        hp, mhp = _pb_health(entity)
        if hp > 0:
            return True
        if _pb_is_training_dummy(entity) and mhp == 0:
            return True
        return False
    except Exception:
        return False

def _pb_clear_silent():
    _PB_SIL.update(t=None, ts=0.0, cam=None, tv=0, dist=0.0, entity=None, local=None, owner_id=None)

def _pb_silent_target_valid(me, entity):
    try:
        if me is None or entity is None or not _pb_target_alive(entity):
            return False
        if BigWorld.entities.get(entity.id) is not entity or _pb_enemy(me, entity) != 1:
            return False
        local_space = getattr(me, 'spaceID', None)
        target_space = getattr(entity, 'spaceID', None)
        return local_space is None or target_space is None or local_space == target_space
    except Exception:
        return False

def _pb_retarget_silent(bone_override=None):
    import math
    import time
    now = time.time()
    if not _PB_NRS['sil']:
        _pb_clear_silent()
        _PB_SIL_FRAME.clear()
        return False
    config = _pb_aimcfg()
    if not _pb_silent_enabled(config):
        _pb_clear_silent()
        return False
    _pb_clear_silent()
    try:
        frame = _PB_SIL_FRAME
        me = frame.get('local')
        if (me is None or BigWorld.player() is not me or not _pb_target_alive(me) or
                not 0.0 <= now - frame.get('ts', 0.0) <= .20):
            return False
        origin = me.position

        def refresh(row, projected):
            if projected:
                entity, feet, head, knocked, visible, position, distance = row
            else:
                entity, knocked, visible, position, distance = row
            if not _pb_silent_target_valid(me, entity):
                return None
            position = entity.position
            distance = math.sqrt(sum((getattr(position, axis) - getattr(origin, axis)) ** 2
                                     for axis in ('x', 'y', 'z')))
            if math.isnan(distance) or math.isinf(distance):
                return None
            if config[5] >= .5:
                visible = _pb_vis(me, entity, me.getViewPos())
            if config[6] >= .5:
                knocked = _pb_knocked(entity, config)
            return ((entity, feet, head, knocked, visible, position, distance) if projected else
                    (entity, knocked, visible, position, distance))

        cands = [refresh(row, True) for row in frame.get('cands', ())]
        allc = [refresh(row, False) for row in frame.get('allc', ())]
        _pb_silent(me, [row for row in cands if row is not None],
                   [row for row in allc if row is not None], cache_frame=False, bone_override=bone_override)
        return _PB_SIL['t'] is not None
    except Exception:
        _pb_clear_silent()
        return False


_PB_XOR_TABLE = ''.join(chr(i ^ 0x5A) for i in range(256))

def _pb_publish(path, text):
    import os
    pending = path + '.tmp'
    try:
        if isinstance(text, str):
            scrambled = text.translate(_PB_XOR_TABLE)
        else:
            scrambled = str(text.encode('utf-8', 'ignore')).translate(_PB_XOR_TABLE)
        with open(pending, 'wb') as output:
            output.write(scrambled)
        try:
            os.replace(pending, path)
        except AttributeError:
            # iOS/POSIX rename atomically replaces the old snapshot on Python 2.
            os.rename(pending, path)
    except Exception:
        pass

def _pb_empty():
    global _PB_EMPTY
    _PB_SPEC_REPORT[0] = None
    if not _PB_EMPTY:
        _pb_publish(_PB_PATH, '0')
        _PB_EMPTY = True

# each START bumps the generation; older loops see it and stop (no stacked loops)
_PB_GEN = globals().get('_PB_GEN', 0) + 1
def _pb_wrap(f, conv):
    def w2s(v):
        r = f(conv(v))
        if r is None:
            return None
        z = getattr(r, 'z', 1.0)
        if z is not None and float(z) <= 0:
            return None
        try:
            return float(r[0]), float(r[1])
        except Exception:
            return float(r.x), float(r.y)
    return w2s
def _pb_space():
    try:
        sp = BigWorld.player().space
        if sp is not None:
            return sp
    except Exception:
        pass
    for k in list(BigWorld.entities.keys()):
        e = BigWorld.entities[k]
        if 'Space' in type(e).__name__:
            return e
    return None
def _pb_w2s_get():
    me = BigWorld.player()
    test = me.position
    tries = []
    sp = _pb_space()
    if sp is not None:
        for cn in ['camera', '_camera', 'cam']:
            c = getattr(sp, cn, None)
            if c is None:
                continue
            for ec in [getattr(c, 'engine_camera', None), c]:
                if ec is None:
                    continue
                for fn in ['GetScreenPointFromWorldPoint', 'world_to_screen', 'WorldToScreenPoint']:
                    f = getattr(ec, fn, None)
                    if f is not None and callable(f):
                        tries.append((2, f, lambda v: v))
    try:
        import world, math3d
        c = world.get_active_scene().active_camera
        tries.append((3, c.world_to_screen, lambda v: math3d.vector(v.x, v.y, v.z)))
        tries.append((4, c.world_to_screen, lambda v: v))
    except Exception:
        pass
    for mode, f, conv in tries:
        try:
            w = _pb_wrap(f, conv)
            w(test)
            return mode, w
        except Exception:
            pass
    return 0, None
def _pb_feet(e):
    try:
        v = e.model.position
        if v is not None:
            return v
    except Exception:
        pass
    return e.position
def _pb_veh_pos(e):
    for an in ['vehicle', 'curVehicle', 'driveVehicle', 'ridingVehicle', 'carrier']:
        try:
            v = getattr(e, an, None)
            if v is not None and hasattr(v, 'position'):
                return v.position
        except Exception:
            pass
    for an in ['vehicleID', 'vehicleId', 'curVehicleID', 'driveVehicleId', 'rideVehicleId']:
        try:
            vid = getattr(e, an, None)
            if vid:
                ve = BigWorld.entities.get(vid)
                if ve is not None:
                    return ve.position
        except Exception:
            pass
    return None
def _pb_feet_s(e, w2s):
    for get in (lambda: e.model.position, lambda: e.position, lambda: _pb_veh_pos(e)):
        try:
            v = get()
            if v is None:
                continue
            r = w2s(v)
            if r is not None:
                return r
        except Exception:
            pass
    return None
def _pb_head(e):
    for b in ['biped Head', 'Bip001 Head', 'head', 'Head']:
        try:
            v = e.model.GetBoneWorldPosition(b)
            if v is not None:
                return v
        except Exception:
            pass
    return None
def _pb_head_pos(e, y_off=1.0):
    for get in (lambda: _pb_head(e), lambda: _pb_boneworld(e, 'head')):
        try:
            v = get()
            if v is not None:
                try:
                    import math3d
                    return math3d.vector(v.x, v.y + y_off, v.z)
                except Exception:
                    pass
                try:
                    v.y += y_off
                    return v
                except Exception:
                    pass
                return v
        except Exception:
            pass
    return None
_PB_CFG = _POSEIDON_DIR + '/aim_cfg.txt'
_PB_AC = {'t': 0, 'c': None}
def _pb_aimcfg():
    _PB_AC['t'] += 1
    if _PB_AC['c'] is None or _PB_AC['t'] % 15 == 0:
        try:
            _PB_AC['c'] = [float(x) for x in open(_PB_CFG).read().split()]
        except Exception:
            pass
    return _PB_AC['c']
_PB_TRG = {'aim': 0, 'selected': 0, 'rotated': 0}
def _pb_flag(objects, names):
    for obj in objects:
        if obj is None:
            continue
        for name in names:
            try:
                v = getattr(obj, name, False)
                if callable(v):
                    v = v()
                if bool(v):
                    return True
            except Exception:
                pass
    return False
def _pb_knocked(entity, config):
    # The legacy isWounded method reads BigWorld.player().pose. Owner target
    # selection must read the remote entity instead of the local player's pose.
    if config and len(config) >= 55 and config[54] >= 0.5:
        try:
            import const
            pose = getattr(entity, 'pose', None)
            wounded = getattr(const.PlayerPose, 'WOUNDED', None)
            if pose is not None and wounded is not None:
                return int(pose == wounded)
        except Exception:
            pass
    try:
        wounded = getattr(entity, 'isWounded', None)
        return int(bool(wounded())) if callable(wounded) else 0
    except Exception:
        return 0

def _pb_aim_screen(pt, W, H, metrics):
    x, y = float(pt[0]), float(pt[1])
    if abs(x) <= 2.0 and abs(y) <= 2.0:
        return x * W, y * H
    if len(metrics) >= 6:
        fbw, fbh, vpx, vpy, vpw, vph = metrics[:6]
        if fbw > 0.0 and fbh > 0.0:
            vp_top = fbh - (vpy + vph)
            return (vpx + x) * W / fbw, (vp_top + y) * H / fbh
    return x, y
def _pb_clear_aim():
    globals()['_PB_AIM_TARGET'] = None
    globals()['_PB_AIM_V'] = [0.0, 0.0]

def _pb_xyz(value):
    try:
        return float(value.x), float(value.y), float(value.z)
    except AttributeError:
        return float(value[0]), float(value[1]), float(value[2])

def _pb_rotate_camera(controller, ux, uy):
    method = getattr(controller, 'onRotateCameraFromUser', None)
    if not callable(method):
        return False, 'Camera input method unavailable'
    vectors = []
    try:
        import math3d
        for name in ('vector2', 'Vector2'):
            constructor = getattr(math3d, name, None)
            if callable(constructor):
                try:
                    vectors.append(constructor(ux, uy))
                except Exception:
                    pass
    except ImportError:
        pass
    vectors.append((ux, uy))
    error = 'Camera input rejected'
    for value in vectors:
        for args in ((value,), (value, 0)):
            try:
                if method(*args) is not False:
                    return True, 'Camera input accepted'
                error = 'Camera input returned False'
            except Exception as exc:
                error = '%s: %s' % (type(exc).__name__, str(exc)[:140])
    try:
        if method(ux, uy) is not False:
            return True, 'Camera input accepted'
    except Exception as exc:
        error = '%s: %s' % (type(exc).__name__, str(exc)[:140])
    return False, error

def _pb_nearest_bone(fx, fy, hx, hy, cx, cy):
    best_bone = 1
    best_d = 1e18
    for b_idx, fr in ((0, 0.0), (1, 0.30), (2, 0.55)):
        ax = hx + fr * (fx - hx)
        ay = hy + fr * (fy - hy)
        d = ((ax - cx) ** 2 + (ay - cy) ** 2) ** 0.5
        if d < best_d:
            best_d = d
            best_bone = b_idx
    return best_bone, best_d

def _pb_obj_has_healer_id(obj):
    if obj is None:
        return False
    if isinstance(obj, (int, float)):
        v = int(obj)
        return v == 90050 or v == 90051
    for attr in ('propID', 'propId', 'gunId', 'gunID', 'weaponId', 'weaponID',
                 'bulletId', 'bulletID', 'ammoId', 'itemId', 'itemID',
                 'ID', 'id', '_propId', '_gunId', '_weaponId'):
        try:
            val = getattr(obj, attr, None)
            if isinstance(val, (int, float)):
                v = int(val)
                if v == 90050 or v == 90051:
                    return True
        except Exception:
            pass
    try:
        nm = getattr(obj, 'NAME', None) or getattr(obj, 'name', None)
        if isinstance(nm, str) and 'healer' in nm.lower():
            return True
    except Exception:
        pass
    return False


def _pb_is_healer_gun(me):
    if me is None:
        return False
    import sys as _sys
    # 1. Check Avatar attributes directly
    for attr in ('dtsCurWeapon', 'curWeaponId', 'curGunId', 'curWeapon'):
        try:
            if _pb_obj_has_healer_id(getattr(me, attr, None)):
                return True
        except Exception:
            pass
    # 2. Check WeaponManager and Weapon*Appear on Globals.player, me.gameObject, and me
    g_mod = _sys.modules.get('Globals')
    owners = (getattr(g_mod, 'player', None) if g_mod is not None else None,
              getattr(me, 'gameObject', None),
              me)
    for owner in owners:
        if owner is None:
            continue
        get_comp = getattr(owner, 'GetComponent', None)
        if not callable(get_comp):
            continue
        try:
            mgr = get_comp('WeaponManager')
            if mgr is not None:
                w = getattr(mgr, '_weapon', None) or getattr(mgr, 'weapon', None)
                rail = getattr(w, '_curRail', None) if w is not None else None
                for cand in (
                    w, rail,
                    getattr(w, 'weaponData', None) if w is not None else None,
                    getattr(w, '_gunData', None) if w is not None else None,
                    getattr(w, 'propData', None) if w is not None else None,
                    getattr(rail, 'weaponData', None) if rail is not None else None,
                    getattr(rail, '_gunData', None) if rail is not None else None,
                    getattr(rail, 'propData', None) if rail is not None else None,
                ):
                    if _pb_obj_has_healer_id(cand):
                        return True
        except Exception:
            pass
        for cname in ('WeaponFPAppear', 'WeaponTPAppear', 'WeaponFPPAppear'):
            try:
                app = get_comp(cname)
                if app is None:
                    continue
                rail = getattr(app, '_railInst', None)
                for cand in (
                    getattr(app, '_gunData', None),
                    getattr(app, 'weaponData', None),
                    getattr(rail, 'weaponData', None) if rail is not None else None,
                ):
                    if _pb_obj_has_healer_id(cand):
                        return True
            except Exception:
                pass
    return False


def _pb_aim(me, cands, allc=None):
    import math
    _PB_TRG['aim'] = 0; _PB_TRG['selected'] = 0; _PB_TRG['rotated'] = 0
    _PB_TRG['message'] = 'OFF'
    if _pb_is_healer_gun(me):
        _PB_TRG['message'] = 'Healer gun equipped'
        _pb_clear_aim()
        return
    c = _pb_aimcfg()
    if not c or len(c) < 11 or c[0] < 0.5:
        _pb_clear_aim()
        return
    en, mode, fov, smooth, power, vischk, ignkn, bone, W, H, maxd = c[:11]
    aim_lock = (float(smooth) <= 0.5)
    silent_on = (len(c) >= 14 and c[13] >= 0.5) or (len(c) >= 15 and c[14] >= 0.5) or (len(c) >= 48 and c[47] >= 0.5)
    if silent_on and not aim_lock:
        _PB_TRG['message'] = 'Silent Aim active'
        _pb_clear_aim()
        return
    if (any(math.isnan(v) or math.isinf(v) for v in c[:11]) or
            W <= 0 or H <= 0 or fov <= 0 or maxd <= 0):
        _PB_TRG['message'] = 'Waiting for valid aim settings and viewport'
        _pb_clear_aim()
        return
    metrics = c[16:22] if len(c) >= 22 else []
    cc = getattr(me, 'camCtrlComp', None)
    if callable(cc):
        cc = cc()
    if cc is None:
        _PB_TRG['message'] = 'Camera controller unavailable'
        _pb_clear_aim()
        return
    scoped = _pb_flag((cc, me), ('_gunSightOpened', 'isGunSightOpened', 'gunSightOpened', 'isScoped'))
    firing = _pb_flag((me, cc), ('isShooting', 'fireBtnPressed', 'isFiring', 'isAttacking', '_isFiring'))
    m = int(mode)
    if m == 1 and not scoped:
        _PB_TRG['message'] = 'Waiting for scope'
        _pb_clear_aim()
        return
    if m == 2 and not firing:
        _PB_TRG['message'] = 'Waiting for firing'
        _pb_clear_aim()
        return
    if m >= 3 and not (scoped or firing):
        _PB_TRG['message'] = 'Waiting for scope or firing'
        _pb_clear_aim()
        return

    prev_pair = globals().get('_PB_AIM_TARGET')
    locked_ent = prev_pair[1] if (aim_lock and isinstance(prev_pair, tuple) and len(prev_pair) == 2 and prev_pair[0] is me) else None

    cx = W * 0.5; cy = H * 0.5
    bone_mode = min(3, max(0, int(bone)))
    dynamic_bone = (bone_mode == 3)
    fixed_bone = _pb_current_bone(bone_mode)
    fixed_fr = 0.0 if fixed_bone == 0 else (0.30 if fixed_bone == 1 else 0.55)
    best = None; bd = fov
    try:
        cam = _pb_cam_pos(me)
    except Exception:
        cam = me.position

    # Select in overlay pixels after mapping from the current game viewport.
    for (e, fs, hs, kn, vis, p, dist) in cands:
        if not _pb_silent_target_valid(me, e):
            continue
        if ignkn >= 0.5 and kn:
            continue
        if vischk >= 0.5 and not vis:
            continue
        if dist / 10.0 > maxd:
            continue
        fx, fy = _pb_aim_screen(fs, W, H, metrics)
        hx, hy = _pb_aim_screen(hs, W, H, metrics)
        if dynamic_bone:
            cbone, d = _pb_nearest_bone(fx, fy, hx, hy, cx, cy)
        else:
            cbone = fixed_bone
            ax = hx + fixed_fr * (fx - hx)
            ay = hy + fixed_fr * (fy - hy)
            d = ((ax - cx) ** 2 + (ay - cy) ** 2) ** 0.5
        if locked_ent is not None and e is locked_ent:
            best = (e, p, cbone)
            break
        if d < bd:
            bd = d; best = (e, p, cbone)
    if best is None and locked_ent is not None and allc:
        for (e2, kn2, vis2, p2, dist2) in allc:
            if e2 is not locked_ent:
                continue
            if not _pb_silent_target_valid(me, e2):
                break
            if ignkn >= 0.5 and kn2:
                break
            if vischk >= 0.5 and not vis2:
                break
            if dist2 / 10.0 > maxd:
                break
            lb = globals().get('_PB_AIM_BONE', 0 if not dynamic_bone else 1)
            best = (e2, p2, min(2, max(0, int(lb))))
            break
    if best is None:
        _PB_TRG['message'] = 'No eligible target inside FOV and distance'
        _pb_clear_aim()
        return
    e, p, bone = best
    fr = 0.0 if bone == 0 else (0.30 if bone == 1 else 0.55)
    previous = globals().get('_PB_AIM_TARGET')
    target_changed = (previous is None or previous[0] is not me or previous[1] is not e or
                      globals().get('_PB_AIM_BONE') != bone)
    globals()['_PB_AIM_TARGET'] = (me, e)
    globals()['_PB_AIM_BONE'] = bone
    _PB_TRG['selected'] = 1
    _PB_TRG['message'] = 'Target selected'
    try:
        _PB_TRG['aim'] = _pb_vis(me, e, cam)
    except Exception:
        _PB_TRG['aim'] = 1

    # Resolve the chosen live joint, then calculate angular camera error. This
    # is independent of render resolution and remains valid across presets.
    key = ['head', 'chest', 'pelvis'][min(2, max(0, int(bone)))]
    target = _pb_boneworld(e, key)
    if target is not None:
        tx, ty, tz = _pb_xyz(target)
    else:
        try:
            center = e.getModelCenter()
            top = p.y + 2.0 * (center.y - p.y)
            tx, tz = center.x, center.z
            ty = top - fr * (top - p.y)
        except Exception:
            tx, ty, tz = p.x, p.y + (17.5 * (1.0 - fr)), p.z

    # Short velocity lead when Aim Lock is active so fast-moving/strafing targets stay glued
    if aim_lock:
        import time as _t
        now_t = _t.time()
        raw_tx, raw_ty, raw_tz = tx, ty, tz
        prev_pos = globals().get('_PB_AIM_LEAD')
        if prev_pos is not None and prev_pos[0] is e:
            dt = now_t - prev_pos[1]
            if 0.004 <= dt <= 0.12:
                vx = (raw_tx - prev_pos[2]) / dt
                vy = (raw_ty - prev_pos[3]) / dt
                vz = (raw_tz - prev_pos[4]) / dt
                spd = (vx * vx + vy * vy + vz * vz) ** 0.5
                if 1.0 < spd < 350.0:
                    lead_t = 0.028
                    tx = raw_tx + vx * lead_t
                    ty = raw_ty + vy * lead_t * 0.5
                    tz = raw_tz + vz * lead_t
        globals()['_PB_AIM_LEAD'] = (e, now_t, raw_tx, raw_ty, raw_tz)
    else:
        globals()['_PB_AIM_LEAD'] = None
    cam_x, cam_y, cam_z = _pb_xyz(cam)
    dx = tx - cam_x; dy = ty - cam_y; dz = tz - cam_z
    length = (dx * dx + dy * dy + dz * dz) ** 0.5
    if math.isnan(length) or math.isinf(length) or length < 0.001:
        _PB_TRG['message'] = 'Target position unavailable'
        return
    try:
        view_x, view_y, view_z = _pb_xyz(me.getViewDirection())
        view_length = (view_x * view_x + view_y * view_y + view_z * view_z) ** .5
        if math.isnan(view_length) or math.isinf(view_length) or view_length < .001:
            raise ValueError('Invalid view direction')
        cur_yaw = math.atan2(view_x, view_z)
        cur_pitch = math.asin(max(-1.0, min(1.0, view_y / view_length)))
    except Exception:
        _PB_TRG['message'] = 'View direction unavailable'
        return
    want_yaw = math.atan2(dx, dz)
    want_pitch = math.asin(max(-1.0, min(1.0, dy / length)))
    yaw_error = want_yaw - cur_yaw
    pitch_error = want_pitch - cur_pitch
    while yaw_error > math.pi: yaw_error -= 2.0 * math.pi
    while yaw_error < -math.pi: yaw_error += 2.0 * math.pi
    while pitch_error > math.pi: pitch_error -= 2.0 * math.pi
    while pitch_error < -math.pi: pitch_error += 2.0 * math.pi
    if math.isnan(yaw_error) or math.isnan(pitch_error) or math.isinf(yaw_error) or math.isinf(pitch_error):
        return

    _PB_AIM_V = globals().setdefault('_PB_AIM_V', [0.0, 0.0])
    factor_x = float(getattr(cc, '_rotate_factor_x', 0.2) or 0.2)
    factor_y = float(getattr(cc, '_rotate_factor_y', factor_x) or factor_x)
    if any(math.isnan(v) or math.isinf(v) or abs(v) < .001 for v in (factor_x, factor_y)):
        _PB_TRG['message'] = 'Camera sensitivity unavailable'
        return

    if aim_lock:
        import time as _t2
        _PB_AIM_V[0], _PB_AIM_V[1] = 0.0, 0.0
        now_g = _t2.time()
        # Adaptive gain: learn true deg-per-unit from previous frame's camera response
        gain_st = globals().setdefault('_PB_LOCK_GAIN', {'gx': None, 'gy': None, 'last': None, 'scoped': None})
        if gain_st.get('scoped') != bool(scoped):
            gain_st['gx'] = None
            gain_st['gy'] = None
            gain_st['last'] = None
            gain_st['scoped'] = bool(scoped)
        last_rec = gain_st.get('last')
        if last_rec is not None and 0.004 <= (now_g - last_rec[0]) <= 0.08:
            lyaw, lpitch, lux, luy = last_rec[1], last_rec[2], last_rec[3], last_rec[4]
            dy_deg = math.degrees(cur_yaw - lyaw)
            while dy_deg > 180.0: dy_deg -= 360.0
            while dy_deg < -180.0: dy_deg += 360.0
            dp_deg = math.degrees(cur_pitch - lpitch)
            if abs(lux) > 0.5 and abs(dy_deg) > 0.05 and (dy_deg * lux) > 0:
                meas_gx = max(0.06, min(2.0, abs(dy_deg / lux)))
                gain_st['gx'] = meas_gx if gain_st['gx'] is None else (gain_st['gx'] * 0.6 + meas_gx * 0.4)
            # Do not learn pitch gain while firing; gun recoil corrupts dp_deg and causes upward scope kick.
            if not firing and abs(luy) > 0.5 and abs(dp_deg) > 0.05 and (-dp_deg * luy) > 0:
                meas_gy = max(0.06, min(2.0, abs(dp_deg / luy)))
                gain_st['gy'] = meas_gy if gain_st['gy'] is None else (gain_st['gy'] * 0.6 + meas_gy * 0.4)
        eff_x = gain_st['gx'] if gain_st['gx'] is not None else abs(factor_x)
        eff_y = gain_st['gy'] if gain_st['gy'] is not None else abs(factor_y)
        if factor_x < 0: eff_x = -eff_x
        if factor_y < 0: eff_y = -eff_y
        # Slight overdrive (1.08x) on active error so fast-moving targets stay dead-center
        ux = (math.degrees(yaw_error) / eff_x) * 1.08
        uy = (-math.degrees(pitch_error) / eff_y) * 1.08
        max_ux = 90.0 / max(0.06, abs(eff_x))
        max_uy = 25.0 / max(0.06, abs(eff_y))
        ux = max(-max_ux, min(max_ux, ux))
        uy = max(-max_uy, min(max_uy, uy))
        if abs(ux) + abs(uy) < 0.0002:
            _PB_TRG['message'] = 'Target aligned'
            gain_st['last'] = None
            return
        accepted, message = _pb_rotate_camera(cc, ux, uy)
        if accepted:
            _PB_TRG['rotated'] = 1
            gain_st['last'] = (now_g, cur_yaw, cur_pitch, ux, uy)
        else:
            gain_st['last'] = None
        _PB_TRG['message'] = message
        return

    smooth_value = max(1.0, float(smooth))
    power_value = max(0.1, float(power))

    target_ux = (math.degrees(yaw_error) / factor_x) * power_value / smooth_value
    target_uy = (-math.degrees(pitch_error) / factor_y) * power_value / smooth_value

    # Exponential velocity damping for butter-smooth aim tracking
    if target_changed:
        ux, uy = target_ux, target_uy
        _PB_AIM_V[0], _PB_AIM_V[1] = ux, uy
    elif smooth_value > 1.2:
        blend = min(0.85, max(0.20, 3.2 / smooth_value))
        ux = _PB_AIM_V[0] * (1.0 - blend) + target_ux * blend
        uy = _PB_AIM_V[1] * (1.0 - blend) + target_uy * blend
        _PB_AIM_V[0], _PB_AIM_V[1] = ux, uy
    else:
        ux, uy = target_ux, target_uy
        _PB_AIM_V[0], _PB_AIM_V[1] = 0.0, 0.0

    ux = max(-45.0 / abs(factor_x), min(45.0 / abs(factor_x), ux))
    uy = max(-45.0 / abs(factor_y), min(45.0 / abs(factor_y), uy))
    if abs(ux) + abs(uy) < 0.005:
        _PB_TRG['message'] = 'Target aligned'
        return
    accepted, message = _pb_rotate_camera(cc, ux, uy)
    _PB_TRG['rotated'] = int(accepted)
    _PB_TRG['message'] = message

def _pb_fire_objects(me):
    result = []; seen = set()
    def add(obj):
        if obj is None or id(obj) in seen:
            return
        seen.add(id(obj)); result.append(obj)
    add(me)
    for name in ('weaponComp', 'weaponLogicComp', 'shootWeaponComp', 'weaponMgr',
                 'weaponManager', 'gunCtrlComp', 'shootComp', 'cell', 'base'):
        try: add(getattr(me, name, None))
        except Exception: pass
    for owner in list(result):
        for name in ('curWeapon', 'currentWeapon', 'activeWeapon', 'holdingWeapon',
                     'weapon', 'getCurWeapon', 'getCurrentWeapon'):
            try:
                value = getattr(owner, name, None)
                if callable(value): value = value()
                add(value)
            except Exception:
                pass
    return result

_PB_BONES = [('head', 'biped Head'), ('neck', 'biped Neck'), ('chest', 'biped Spine2'),
    ('spine', 'biped Spine'), ('pelvis', 'biped Pelvis'),
    ('limbs_l_shoulder', 'biped L UpperArm'), ('limbs_r_shoulder', 'biped R UpperArm'),
    ('limbs_l_elbow', 'biped L Forearm'), ('limbs_r_elbow', 'biped R Forearm'),
    ('limbs_l_hand', 'biped L Hand'), ('limbs_r_hand', 'biped R Hand'),
    ('limbs_l_hip', 'biped L Thigh'), ('limbs_r_hip', 'biped R Thigh'),
    ('limbs_l_knee', 'biped L Calf'), ('limbs_r_knee', 'biped R Calf'),
    ('limbs_l_foot', 'biped L Foot'), ('limbs_r_foot', 'biped R Foot')]
_PB_BONE_NAME = dict(_PB_BONES)
_PB_SKEL = ['head', 'neck', 'chest', 'pelvis',
    'limbs_l_shoulder', 'limbs_l_elbow', 'limbs_l_hand',
    'limbs_r_shoulder', 'limbs_r_elbow', 'limbs_r_hand',
    'limbs_l_hip', 'limbs_l_knee', 'limbs_l_foot',
    'limbs_r_hip', 'limbs_r_knee', 'limbs_r_foot']
_PB_BS = {'s': None, 'fail': 0}
_PB_BMAP = {}
_PB_XRAY_PATH = 'effect/fx/weapon/weapon_shader_dsr.sfx'
_PB_XRAY_WALL_PATH = 'effect/fx/weapon/weapon_shader_no_z_test.sfx'
_PB_XRAY_PINK_PATH = 'effect/fx/character/hero/hero9youling/saomiao_enemy.sfx'


def _pb_xray_all_visible(effects):
    if not effects:
        return False
    for effect in effects:
        if not bool(getattr(effect, 'visible', False)):
            return False
    return True


class _PbXRayController(object):
    def __init__(self):
        self.owned = {}
        self.actors = {}
        self.wall_ready = set()
        self.hooks = []
        self.local = None
        self.appearance_type = None
        self.repairing = None
        self.active = False
        self.style = 0
        self.last_error = ''
        self.blocked_clears = 0

    def body_path(self):
        return _PB_XRAY_PINK_PATH if self.style == 1 else _PB_XRAY_PATH

    def native_scope_ids(self):
        import sys
        player = getattr(sys.modules.get('Globals'), 'player', None)
        appearance = player.GetComponent('PlayerFPAppear') if player is not None and callable(getattr(player, 'GetComponent', None)) else None
        return getattr(appearance, '_lastAvatarsInScopeEffect', set())

    def visible(self, appearance):
        return _pb_xray_all_visible(getattr(appearance, '_inScopeEffects', ()))

    def guarded(self, appearance):
        import sys
        if not self.active or self.repairing is appearance:
            return False
        entity = self.actors.get(id(appearance))
        if entity is None or getattr(entity, 'appear', None) is not appearance or bool(getattr(entity, 'deadInGame', False)):
            return False
        engine = sys.modules.get('BigWorld')
        return engine is not None and engine.player() is self.local

    def install_hooks(self, cls):
        if self.hooks:
            return
        state = self

        def wrap_leave(original):
            def leave(appearance, *args, **kwargs):
                if state.guarded(appearance):
                    state.blocked_clears += 1
                    return None
                return original(appearance, *args, **kwargs)
            return leave

        def wrap_perspective(original):
            function = getattr(original, 'im_func', getattr(original, '__func__', original))
            code = getattr(function, 'func_code', getattr(function, '__code__', None))
            if code is None or code.co_argcount < 3:
                return None
            argument_names = code.co_varnames[1:3]

            def perspective(appearance, *args, **kwargs):
                if not state.guarded(appearance):
                    return original(appearance, *args, **kwargs)
                if bool(getattr(appearance, '_enablePerspective', False)) and _pb_xray_all_visible(getattr(appearance, '_perspectEffects', ())):
                    state.blocked_clears += 1
                    return None
                forwarded = dict(kwargs)
                for name in argument_names:
                    forwarded.pop(name, None)
                return original(appearance, True, _PB_XRAY_WALL_PATH, *args[2:], **forwarded)
            return perspective

        for name, factory in (('leaveInScopeEffectStatus', wrap_leave), ('enablePerspectiveEffect', wrap_perspective)):
            if name == 'enablePerspectiveEffect' and self.style != 0:
                continue
            original = getattr(cls, name, None)
            if not callable(original):
                continue
            wrapper = factory(original)
            if wrapper is None:
                continue
            own = cls.__dict__.get(name)
            setattr(cls, name, wrapper)
            self.hooks.append((cls, name, own, wrapper))

    def detach_hooks(self):
        for cls, name, original, wrapper in reversed(self.hooks):
            try:
                if cls.__dict__.get(name) is wrapper:
                    if original is None:
                        delattr(cls, name)
                    else:
                        setattr(cls, name, original)
            except Exception:
                pass
        self.hooks = []

    def restore_one(self, identity):
        record = self.owned.get(identity)
        if record is None:
            return
        appearance, previous_path, previous_visible, previous_perspective, previous_perspective_path = record
        self.actors.pop(id(appearance), None)
        applied_path = self.body_path()
        try:
            if self.style == 0 and hasattr(appearance, '_enablePerspective') and callable(getattr(appearance, 'enablePerspectiveEffect', None)):
                appearance.enablePerspectiveEffect(previous_perspective, previous_perspective_path)
            if identity not in self.native_scope_ids() or self.style == 1:
                current = getattr(appearance, '_inScopeEffectPath', None)
                if current == applied_path and not (previous_visible and previous_path == applied_path):
                    leave = getattr(appearance, 'leaveInScopeEffectStatus', None)
                    if callable(leave):
                        leave()
                    current = getattr(appearance, '_inScopeEffectPath', None)
                enter = getattr(appearance, 'enterInScopeEffectStatus', None)
                if (previous_visible and previous_path and current in (None, applied_path, previous_path) and
                        (current != previous_path or not self.visible(appearance)) and callable(enter)):
                    enter(previous_path)
        except Exception:
            raise
        else:
            self.owned.pop(identity, None)
            self.wall_ready.discard(identity)

    def stop(self):
        self.active = False
        for identity in list(self.owned):
            try:
                self.restore_one(identity)
            except Exception as error:
                self.last_error = str(error)[:120]
        self.detach_hooks()
        self.local = self.appearance_type = None
        self.actors.clear()
        self.wall_ready.clear()

    def sync(self, cfg, local, enemy_entities):
        import sys
        enabled = bool(cfg and len(cfg) > 68 and cfg[68] >= 0.5)
        if not enabled or local is None or bool(getattr(local, 'deadInGame', False)):
            if self.owned or self.hooks or self.active:
                self.stop()
            return
        style = cfg[99] if len(cfg) > 99 else 0
        if style not in (0, 1):
            self.stop()
            self.last_error = 'Invalid Xray effect selection'
            return
        if local is not self.local or style != self.style:
            self.stop()
            if self.owned:
                self.last_error = 'Previous Xray effects still need restoration'
                return
            self.local = local
            self.style = int(style)
        module = sys.modules.get('player.appearance.PlayerTPAppear')
        cls = getattr(module, 'PlayerTPAppear', None) if module is not None else None
        if cls is None:
            for entity in enemy_entities.values():
                cand = getattr(getattr(entity, 'appear', None), '__class__', None)
                if cand is not None and 'PlayerTPAppear' in getattr(cand, '__name__', ''):
                    cls = cand
                    break
        if cls is None:
            self.last_error = 'Waiting for PlayerTPAppear'
            return
        if self.appearance_type is not None and self.appearance_type is not cls:
            self.stop()
            if self.owned:
                self.last_error = 'Previous appearances still need restoration'
                return
            self.local = local
        self.appearance_type = cls
        self.active = True
        self.last_error = ''
        self.install_hooks(cls)
        found = set()
        for identity, entity in enemy_entities.items():
            if len(found) >= 128:
                break
            if entity is local or bool(getattr(entity, 'deadInGame', False)):
                continue
            appearance = getattr(entity, 'appear', None)
            if not isinstance(appearance, cls):
                continue
            found.add(identity)
            previous = self.owned.get(identity)
            if previous is not None and previous[0] is not appearance:
                self.restore_one(identity)
                previous = None
            if previous is None:
                self.owned[identity] = (
                    appearance,
                    getattr(appearance, '_inScopeEffectPath', None),
                    self.visible(appearance),
                    bool(getattr(appearance, '_enablePerspective', False)),
                    next((getattr(effect, 'path', None) for effect in getattr(appearance, '_perspectEffects', ())
                          if getattr(effect, 'path', None)), None),
                )
            self.actors[id(appearance)] = entity
            body_path = self.body_path()
            body_needed = getattr(appearance, '_inScopeEffectPath', None) != body_path or not self.visible(appearance)
            wall_supported = hasattr(appearance, '_enablePerspective') and callable(getattr(appearance, 'enablePerspectiveEffect', None))
            if self.style == 0 and not wall_supported:
                self.last_error = 'Perspective effect unavailable on this appearance'
            wall_needed = self.style == 0 and wall_supported and (
                identity not in self.wall_ready
                or not bool(getattr(appearance, '_enablePerspective', False))
                or not _pb_xray_all_visible(getattr(appearance, '_perspectEffects', ()))
            )
            if body_needed or wall_needed:
                self.repairing = appearance
                try:
                    if body_needed:
                        appearance.enterInScopeEffectStatus(body_path)
                    if wall_needed:
                        appearance.enablePerspectiveEffect(True, _PB_XRAY_WALL_PATH)
                        self.wall_ready.add(identity)
                except Exception as error:
                    self.last_error = str(error)[:120]
                finally:
                    self.repairing = None
        for identity in list(self.owned):
            if identity not in found:
                self.restore_one(identity)


_PB_XRAY_OLD = globals().get('_PB_XRAY')
if _PB_XRAY_OLD is not None and callable(getattr(_PB_XRAY_OLD, 'stop', None)):
    try:
        _PB_XRAY_OLD.stop()
    except Exception:
        pass
_PB_XRAY = _PbXRayController()


def _pb_xray_clear():
    controller = globals().get('_PB_XRAY')
    if controller is not None and callable(getattr(controller, 'stop', None)):
        controller.stop()


def _pb_xray_sync(cfg, local, enemy_entities):
    controller = globals().get('_PB_XRAY')
    if controller is None:
        controller = _PbXRayController()
        globals()['_PB_XRAY'] = controller
    controller.sync(cfg, local, enemy_entities)


def _pb_xray_message():
    controller = globals().get('_PB_XRAY')
    if controller is None:
        return 'Waiting for Xray runtime'
    if not controller.active:
        if controller.owned:
            return 'Xray restore pending: ' + controller.last_error
        return controller.last_error if controller.last_error else 'OFF'
    if controller.last_error:
        return 'Xray: ' + controller.last_error
    count = 0
    for record in controller.owned.values():
        appearance = record[0]
        if not controller.visible(appearance):
            continue
        if controller.style == 0 and (not bool(getattr(appearance, '_enablePerspective', False)) or
                not _pb_xray_all_visible(getattr(appearance, '_perspectEffects', ()))):
            continue
        count += 1
    if not count:
        return 'Waiting for enemy appearance effects'
    label = 'Pink' if controller.style == 1 else 'Orange'
    return '%s: applied to %d loaded players' % (label, count)
_PB_PARTPAT = {'head': [' head '], 'neck': [' neck '],
    'chest': [' spine2 ', ' spine 2 ', ' spine1 ', ' spine 1 ', ' chest '], 'spine': [' spine '],
    'pelvis': [' pelvis ', ' hips '], 'shoulder': [' upperarm ', ' upper arm ', ' uparm ', ' shoulder '],
    'elbow': [' forearm ', ' lowerarm ', ' fore arm ', ' elbow '], 'hand': [' hand ', ' wrist '],
    'hip': [' thigh ', ' upleg ', ' upper leg ', ' hip '],
    'knee': [' calf ', ' lowerleg ', ' lower leg ', ' shin ', ' knee '], 'foot': [' foot ', ' ankle ']}
def _pb_norm(n):
    return ' ' + str(n).lower().replace('_', ' ').replace('-', ' ').replace('.', ' ') + ' '
def _pb_model(e):
    try:
        m = e._mesh.underlyingModel
        if m is not None:
            return m
    except Exception:
        pass
    try:
        return e.appear.mesh.underlyingModel
    except Exception:
        return None
def _pb_bonemap(e, m):
    k = getattr(e, 'id', 0)
    try:
        token = (id(m), int(m.get_bone_count()))
    except Exception:
        token = (id(m), 0)
    c = _PB_BMAP.get(k)
    if c is not None and c[0] == token:
        return c[1]
    names = []
    try:
        for i in range(int(m.get_bone_count())):
            names.append((i, _pb_norm(m.get_bone_name(i))))
    except Exception:
        pass
    mp = {}
    for key, bn in _PB_BONES:
        exact = _pb_norm(bn)
        exact_hit = [i for i, n in names if n == exact]
        if exact_hit:
            mp[key] = exact_hit[0]
            continue
        if key.startswith('limbs_'):
            sd = key[6]; part = key[8:]
            for i, n in names:
                if 'nub' in n or 'twist' in n or 'end' in n:
                    continue
                if not any(pt in n for pt in _PB_PARTPAT[part]):
                    continue
                if (' %s ' % sd) in n or (sd == 'l' and ' left ' in n) or (sd == 'r' and ' right ' in n):
                    mp[key] = i
                    break
        else:
            for pt in _PB_PARTPAT[key]:
                hit = [i for i, n in names if pt in n and 'nub' not in n and 'end' not in n]
                if hit:
                    mp[key] = hit[0]
                    break
    if len(_PB_BMAP) > 400:
        _PB_BMAP.clear()
    _PB_BMAP[k] = (token, mp)
    return mp
def _pb_bw_try(m, b, s):
    import world
    if s == 0:
        return m.get_bone_matrix(b, world.SPACE_TYPE_WORLD).translation
    if s == 1:
        return m.get_bone_matrix(b, 1).translation
    if s == 2:
        return m.get_bone_matrix(b, 2).translation
    return None
def _pb_boneworld(e, key):
    # Prefer the entity model's live named-bone API. It already returns the
    # animated world transform for this exact player and avoids index reuse.
    primary = _PB_BONE_NAME.get(key)
    if primary is not None:
        for bone_name in (primary, primary.replace('biped', 'Bip001'), primary.replace('biped ', '')):
            try:
                v = e.model.GetBoneWorldPosition(bone_name)
                if v is not None:
                    return v
            except Exception:
                pass
    s = _PB_BS['s']
    m = _pb_model(e)
    if m is None:
        return None
    mp = _pb_bonemap(e, m)
    b = mp.get(key)
    if b is None:
        return None
    if s is None:
        hb = mp.get('head')
        try:
            c = e.getModelCenter()
        except Exception:
            return None
        if hb is None:
            return None
        for i in range(3):
            try:
                v = _pb_bw_try(m, hb, i)
                d = ((v.x - c.x) ** 2 + (v.y - c.y) ** 2 + (v.z - c.z) ** 2) ** 0.5
                if d < 30.0 and v.y > c.y:
                    _PB_BS['s'] = i; s = i
                    break
            except Exception:
                pass
        if s is None:
            _PB_BS['fail'] += 1
            return None
    try:
        return _pb_bw_try(m, b, s)
    except Exception:
        # Models can be replaced while changing outfit/state. Re-detect the
        # matrix space on the next frame instead of permanently disabling bones.
        _PB_BS['s'] = None
        return None
def _pb_joint_screen(e, key, w2s):
    if w2s is None:
        return None
    try:
        import math
        v = _pb_boneworld(e, key)
        if v is None:
            return None
        xyz = (float(v.x), float(v.y), float(v.z))
        if any(math.isnan(q) or math.isinf(q) or abs(q) > 100000000.0 for q in xyz):
            return None
        # Reject corrupt matrices without substituting an estimated joint.
        try:
            root = e.position
            d2 = (v.x - root.x) ** 2 + (v.y - root.y) ** 2 + (v.z - root.z) ** 2
            if d2 > 1000000.0:
                return None
        except Exception:
            pass
        s = w2s(v)
        if s is None:
            return None
        sx, sy = float(s[0]), float(s[1])
        if math.isnan(sx) or math.isnan(sy) or math.isinf(sx) or math.isinf(sy):
            return None
        if abs(sx) > 100000000.0 or abs(sy) > 100000000.0:
            return None
        return sx, sy
    except Exception:
        return None
_PB_NRS = {'cls': None, 'try': 0, 'sil': False}
_PB_SIL = {'t': None, 'ts': 0.0, 'cam': None, 'n': 0, 'tv': 0, 'dist': 0.0, 'entity': None, 'local': None, 'owner_id': None}
_PB_SIL_FRAME = {}
_PB_SHOT_BONE = {'bone': 0, 'sequence': 0}


def _pb_silent_enabled(config):
    return bool(config and len(config) >= 14 and
                (config[13] >= .5 or (len(config) >= 15 and config[14] >= .5) or
                 (len(config) >= 48 and config[47] >= .5)))


def _pb_silent_trigger_allowed(me, config):
    if _pb_is_healer_gun(me):
        return False
    import math
    import sys
    try:
        mode = config[1]
        if math.isnan(mode) or math.isinf(mode) or mode not in (0, 1, 2, 3):
            return False
        if mode == 0:
            return True
        controller = getattr(me, 'camCtrlComp', None)
        controller = controller() if callable(controller) else controller
        scoped = _pb_flag((controller, me),
                          ('_gunSightOpened', 'isGunSightOpened', 'gunSightOpened', 'isScoped'))
        # v155's scope mode is also used by DtsWeaponManagerV2.Update.
        game = sys.modules.get('Globals')
        constants = sys.modules.get('const')
        scope_mode = getattr(getattr(constants, 'OperateModeType', None), 'SCOPE_SHOOT', None)
        if scope_mode is not None and getattr(game, 'operateMode', None) == scope_mode:
            scoped = True
        objects = [me, controller]
        try:
            unused, entity, weapon, rail = _pb_local_attack()
            if entity is me:
                objects.extend((weapon, rail))
        except Exception:
            pass
        # DtsRail.onFire sets _isFiring before dispatching the shot; onFireEnd clears it.
        firing = _pb_flag(objects, ('isShooting', 'fireBtnPressed', 'isFiring', 'isAttacking', '_isFiring'))
        return scoped if mode == 1 else (firing if mode == 2 else scoped or firing)
    except Exception:
        return False


def _pb_current_bone(mode):
    mode = min(3, max(0, int(mode)))
    if mode != 3:
        return mode
    return globals().get('_PB_SHOT_BONE', {}).get('bone', 0)


def _pb_next_shot_bone():
    import random
    state = globals().setdefault('_PB_SHOT_BONE', {'bone': 0, 'sequence': 0})
    state['bone'] = random.randrange(3)
    state['sequence'] += 1
    return state['bone']


def _pb_local_shot_valid(rail):
    if rail is None:
        return False
    try:
        unused, unused_entity, unused_weapon, current_rail = _pb_local_attack()
        return rail is current_rail
    except Exception:
        pass
    try:
        local = BigWorld.player()
        if local is None or not _pb_target_alive(local):
            return False
        for weapon in _pb_fire_objects(local):
            if getattr(weapon, '_curRail', None) is not rail:
                continue
            holder = getattr(weapon, 'holder', None)
            if holder is None or getattr(getattr(holder, 'entity', None), 'id', None) == local.id:
                return True
    except Exception:
        pass
    return False

def _pb_local_attack():
    import sys
    player = getattr(sys.modules.get('Globals'), 'player', None)
    entity = getattr(player, 'entity', None)
    alive = getattr(entity, 'isAlive', None)
    alive = alive() if callable(alive) else alive
    if (entity is None or alive is False or alive == 0 or
            getattr(entity, 'deadInGame', False) or not getattr(entity, 'hp', 0) > 0):
        raise ValueError('Waiting for a living local player')
    manager = player.GetComponent('WeaponManager')
    weapon = getattr(manager, '_weapon', None)
    rail = getattr(weapon, '_curRail', None)
    if weapon is None or rail is None:
        raise ValueError('Waiting for the current local weapon rail')
    holder = getattr(weapon, 'holder', None)
    if holder is not None and getattr(getattr(holder, 'entity', None), 'id', None) != entity.id:
        raise ValueError('Weapon belongs to another player')
    return player, entity, weapon, rail

def _pb_owner_ray_valid(rail, bone_override=None):
    import time
    c = _PB_NRS.get('config') or []
    owner = c[54] >= .5 if len(c) >= 55 else _PB_NRS.get('owner_mode', False)
    if not owner:
        return True  # Preserve the separate Client trajectory path.
    if len(c) < 55:
        return False
    now = time.time()
    if not (c[47] >= .5 and 0 <= now - c[42] <= 5.0 and _PB_NRS['sil']):
        return False
    refreshed = _pb_retarget_silent(bone_override)
    # Retargeting stamps a newly selected point. Sample its age afterwards;
    # using the earlier `now` makes every fresh point appear to be in the future.
    now = time.time()
    if not (refreshed and
            _pb_silent_target_valid(_PB_SIL.get('local'), _PB_SIL.get('entity')) and
            _PB_SIL['t'] is not None and 0 <= now - _PB_SIL['ts'] <= .35):
        return False
    if rail is None:
        try:
            me = BigWorld.player()
            return me is not None and me is _PB_SIL.get('local') and _pb_target_alive(me)
        except Exception:
            return False
    try:
        unused, entity, unused_weapon, current_rail = _pb_local_attack()
        return rail is current_rail and entity.id == _PB_SIL.get('owner_id')
    except Exception:
        return _pb_local_shot_valid(rail)



def _pb_isvec(v):
    return hasattr(v, 'x') and hasattr(v, 'y') and hasattr(v, 'z') and not hasattr(v, 'w')

def _pb_ray_pack(original, items):
    if type(original) is tuple:
        return tuple(items)
    if type(original) is list:
        return list(items)
    try:
        if isinstance(original, tuple) and hasattr(original, '_fields'):
            return type(original)(*items)
        return type(original)(items)
    except Exception:
        return original

def _pb_redir(v, t, org):
    import math
    if _pb_isvec(v):
        vals = (v.x, v.y, v.z) + tuple(t) + tuple(org)
        if any(math.isnan(float(x)) or math.isinf(float(x)) for x in vals):
            return v
        dx = t[0] - org[0]; dy = t[1] - org[1]; dz = t[2] - org[2]
        n = (dx * dx + dy * dy + dz * dz) ** 0.5
        if n < 1e-6:
            return v
        L = (v.x * v.x + v.y * v.y + v.z * v.z) ** 0.5
        if 0.9 < L < 1.1:
            return type(v)(dx / n, dy / n, dz / n)
        ox = v.x - org[0]; oy = v.y - org[1]; oz = v.z - org[2]
        d = (ox * ox + oy * oy + oz * oz) ** 0.5
        if d < 1e-6:
            return v
        # Redirect close-range endpoints too (no 50-unit cutoff)
        reach = max(d, n + 1e-3)
        return type(v)(org[0] + dx / n * reach, org[1] + dy / n * reach, org[2] + dz / n * reach)
    if isinstance(v, (tuple, list)):
        return _pb_ray_pack(v, [_pb_redir(x, t, org) for x in v])
    return v

def _pb_origin(it, cam):
    if not isinstance(it, (tuple, list)) or cam is None:
        return cam
    vecs = [x for x in it if _pb_isvec(x)]
    if len(vecs) >= 2:
        first = vecs[0]
        if abs(first.x - cam[0]) + abs(first.y - cam[1]) + abs(first.z - cam[2]) < 60.0:
            return (first.x, first.y, first.z)
    return cam

def _pb_ray_result(value, target, camera):
    if camera is None:
        return value
    if _pb_isvec(value):
        return _pb_redir(value, target, camera)
    if isinstance(value, (tuple, list)):
        if any(_pb_isvec(item) for item in value):
            org = _pb_origin(value, camera)
            out = []
            skipped_origin = False
            for item in value:
                if (not skipped_origin and _pb_isvec(item) and org is not None and
                        abs(item.x - org[0]) + abs(item.y - org[1]) + abs(item.z - org[2]) < 1e-4):
                    skipped_origin = True
                    out.append(item)
                else:
                    out.append(_pb_redir(item, target, org))
            return _pb_ray_pack(value, out)
        return _pb_ray_pack(value, [_pb_ray_result(item, target, camera) for item in value])
    return value

def _pb_silgen(g, t, cam, entity, me, selected_at, rail=None):
    origin = None
    first_vec = True
    for it in g:
        try:
            if not _PB_NRS['sil']:
                yield it
                continue
            if not _pb_retarget_silent(None) or not _pb_owner_ray_valid(rail, None):
                yield it
                continue
            t, cam = _PB_SIL['t'], _PB_SIL['cam']
            if origin is None:
                origin = cam
            if _pb_isvec(it) and first_vec and cam is not None:
                first_vec = False
                mag = (it.x * it.x + it.y * it.y + it.z * it.z) ** 0.5
                if not (0.9 < mag < 1.1) and abs(it.x - cam[0]) + abs(it.y - cam[1]) + abs(it.z - cam[2]) < 60.0:
                    origin = (it.x, it.y, it.z)
                    yield it
                    continue
            if origin is None:
                yield it
            else:
                _PB_SIL['n'] += 1
                yield _pb_ray_result(it, t, origin)
        except Exception:
            yield it

def _pb_wray(orig):
    def w(self, *a, **k):
        g = orig(self, *a, **k)
        try:
            if not _PB_NRS['sil']:
                return g
            _PB_NRS['ray_calls'] = _PB_NRS.get('ray_calls', 0) + 1
            rail = k.get('rail', None)
            if rail is None:
                for arg in a:
                    if hasattr(arg, '_magazine') or hasattr(arg, '_isFiring') or hasattr(arg, 'weaponID'):
                        rail = arg
                        break
            if hasattr(g, 'next') or hasattr(g, '__next__'):
                return _pb_silgen(g, None, None, None, None, 0.0, rail)
            if _pb_retarget_silent(None) and _pb_owner_ray_valid(rail, None):
                t, cam = _PB_SIL['t'], _PB_SIL['cam']
                if cam is not None:
                    _PB_SIL['n'] += 1
                    return _pb_ray_result(g, t, cam)
            return g
        except Exception:
            return g
    return w

def _pb_silent_point(entity, position, bone):
    bone = _pb_current_bone(bone)
    if bone == 0:
        point = _pb_head_pos(entity, 1.0)
    else:
        point = _pb_boneworld(entity, ['head', 'chest', 'pelvis'][bone])
    if point is not None:
        return point.x, point.y, point.z
    try:
        center = entity.getModelCenter()
    except Exception:
        center = None
    if center is not None:
        top = position.y + 2.0 * (center.y - position.y)
        fraction = .05 if bone == 0 else (.30 if bone == 1 else .55)
        return center.x, top - fraction * (top - position.y), center.z
    height = 17.2 if bone == 0 else (11.0 if bone == 1 else 7.5)
    return position.x, position.y + height, position.z

def _pb_silent_fov_distance(target, config, projection):
    import math
    invalid = float('inf')
    try:
        radius, width, height = config[2], config[8], config[9]
        values = tuple(target) + (radius, width, height)
        if (projection is None or any(math.isnan(v) or math.isinf(v) for v in values) or
                radius <= 0 or width <= 0 or height <= 0):
            return invalid
        import math3d
        screen = projection(math3d.vector(*target))
        if screen is None:
            return invalid
        metrics = config[16:22] if len(config) >= 22 else []
        x, y = _pb_aim_screen(screen, width, height, metrics)
        if math.isnan(x) or math.isinf(x) or math.isnan(y) or math.isinf(y):
            return invalid
        if not (0.0 <= x <= width and 0.0 <= y <= height):
            return invalid
        return math.hypot(x - width * .5, y - height * .5)
    except Exception:
        return invalid

def _pb_silent(me, cands, allc, cache_frame=True, bone_override=None):
    import time
    _pb_clear_silent()
    if not _PB_NRS['sil']:
        _PB_SIL_FRAME.clear()
        return
    c = _pb_aimcfg()
    _PB_NRS['config'] = c
    if not _pb_silent_enabled(c):
        _PB_SIL_FRAME.clear()
        return
    if cache_frame:
        # Keep a short, bounded frame for death-triggered selection at ray use.
        # This avoids another full ESP/bone scan and never extends the frame age.
        _PB_SIL_FRAME.update(local=me, cands=tuple(cands[:256]), allc=tuple(allc[:256]), ts=time.time())
    if not _pb_silent_trigger_allowed(me, c):
        return
    fov, vischk, ignkn, bone_raw, W, H, maxd = c[2], c[5], c[6], c[7], c[8], c[9], c[11]
    bone_mode = min(3, max(0, int(bone_raw)))
    dynamic_bone = (bone_override is None and bone_mode == 3)
    bone = _pb_current_bone(bone_mode) if bone_override is None else bone_override
    # Regular Silent Aim keeps its FOV even with conflicting legacy settings.
    s360 = c[13] < 0.5 and len(c) >= 15 and c[14] >= 0.5
    selected_id = int(c[48]) if (s360 and len(c) >= 49 and c[47] >= 0.5) else 0
    best = None; bd = fov; best_bone = bone
    projection = None
    if not s360 or dynamic_bone:
        try:
            unused, projection = _pb_w2s_get()
        except Exception:
            if not s360:
                return

    def choose_point(entity):
        if not dynamic_bone:
            target = _pb_silent_point(entity, entity.position, bone)
            return bone, target, _pb_silent_fov_distance(target, c, projection)
        # Dynamic Crosshair compares the actual bone points, including at ray use.
        # An off-screen 360 target has no crosshair distance; use its chest.
        chosen = (1, _pb_silent_point(entity, entity.position, 1), float('inf'))
        for index in range(3):
            point = _pb_silent_point(entity, entity.position, index)
            distance = _pb_silent_fov_distance(point, c, projection)
            if distance < chosen[2]:
                chosen = index, point, distance
        return chosen
    if s360:
        bd2 = 1e18
        for (e2, kn2, vis2, p2, dist2) in allc:
            if not _pb_silent_target_valid(me, e2):
                continue
            if selected_id > 0 and getattr(e2, 'id', 0) != selected_id:
                continue
            if vischk >= 0.5 and not vis2:
                continue
            if ignkn >= 0.5 and kn2:
                continue
            if dist2 / 10.0 > maxd:
                continue
            if dist2 < bd2:
                bd2 = dist2; best = (e2, p2, dist2); best_bone = choose_point(e2)[0]
    for (e, fs, hs, kn, vis, p, dist) in ([] if s360 else cands):
        if not _pb_silent_target_valid(me, e):
            continue
        if ignkn >= 0.5 and kn:
            continue
        if vischk >= 0.5 and not vis:
            continue
        if dist / 10.0 > maxd:
            continue
        cbone, target, d = choose_point(e)
        if d < float('inf') and (d < bd or (best is None and d == bd)):
            bd = d; best = (e, p, dist); best_bone = cbone
    if best is None:
        return
    e, p, edist = best
    try:
        _PB_SIL['tv'] = _pb_vis(me, e, me.getViewPos())
    except Exception:
        _PB_SIL['tv'] = 0
    t = _pb_silent_point(e, p, best_bone)
    try:
        v = me.getViewPos()
        _PB_SIL['cam'] = (v.x, v.y, v.z)
    except Exception:
        _PB_SIL['cam'] = None
    _PB_SIL['t'] = t
    _PB_SIL['bone'] = best_bone
    _PB_SIL['owner_id'] = getattr(me, 'id', None)
    _PB_SIL['ts'] = time.time()
    _PB_SIL['dist'] = edist
    _PB_SIL['entity'] = e
    _PB_SIL['local'] = me
def _pb_nrs_install():
    import sys
    import inspect
    installed = []
    seen = set()
    # Fast path: if already installed and no new modules loaded, just verify existing classes.
    prev_classes = _PB_NRS.get('classes') or []
    mod_count = len(sys.modules)
    if prev_classes and _PB_NRS.get('mod_count') == mod_count:
        all_ok = True
        for cls in prev_classes:
            try:
                ray = getattr(cls, 'getRayTrajectory', None)
                if callable(ray) and getattr(ray, '_pb_silent_version', 0) == 3:
                    installed.append(cls)
                else:
                    all_ok = False
                    break
            except Exception:
                all_ok = False
                break
        if all_ok and installed:
            return
        installed = []
    for module in list(sys.modules.values()):
        try:
            # Python 2 old-style classes are not instances of type. Discover by
            # the actual method rather than module/class naming conventions.
            candidates = [value for value in list(vars(module).values()) if inspect.isclass(value)]
            for cls in candidates:
                if cls is None or id(cls) in seen:
                    continue
                seen.add(id(cls))
                try:
                    ray = getattr(cls, 'getRayTrajectory', None)
                    if not callable(ray):
                        continue
                    if getattr(ray, '_pb_silent_version', 0) != 3:
                        ray = getattr(ray, '_pb_silent_original', ray)
                        wrapped = _pb_wray(ray)
                        wrapped._pb_silent_wrapped = True
                        wrapped._pb_silent_version = 3
                        wrapped._pb_silent_original = ray
                        setattr(cls, 'getRayTrajectory', wrapped)
                    installed.append(cls)
                except Exception:
                    continue
        except Exception:
            continue
    if installed:
        _PB_NRS['cls'] = installed[0]
    _PB_NRS['classes'] = installed
    _PB_NRS['mod_count'] = mod_count
    _PB_NRS['silent_error'] = '' if installed else 'No loaded class exposes getRayTrajectory'
def _pb_nrs_tick():
    import time
    c = _pb_aimcfg()
    _PB_NRS['config'] = c
    if c and len(c) >= 55:
        _PB_NRS['owner_mode'] = c[54] >= .5
    if not c or len(c) < 14:
        _PB_NRS['sil'] = False
        _PB_SIL['t'] = None
        _PB_SIL['tv'] = 0
        return
    _PB_NRS['sil'] = _pb_silent_enabled(c)
    if _PB_NRS['sil'] and time.time() >= _PB_NRS.get('next_install', 0):
        _PB_NRS['next_install'] = time.time() + (5.0 if _PB_NRS.get('classes') else 1.5)
        _pb_nrs_install()  # Re-check bindings after weapon/class initialization or replacement.
_PB_VIS = {}
def _pb_cam_pos(me):
    try:
        import world
        ac = world.get_active_scene().active_camera
        if ac is not None:
            p = getattr(ac, 'position', None) or getattr(ac, 'world_position', None)
            if p is not None and hasattr(p, 'x'): return p
    except Exception: pass
    try:
        sp = _pb_space()
        if sp is not None:
            for cn in ('camera', '_camera', 'cam'):
                c = getattr(sp, cn, None)
                if c is None: continue
                for obj in (getattr(c, 'engine_camera', None), c):
                    if obj is None: continue
                    p = getattr(obj, 'position', None) or getattr(obj, 'world_position', None)
                    if p is not None and hasattr(p, 'x'): return p
    except Exception: pass
    try: return me.getViewPos()
    except Exception: return me.position
def _pb_vis(me, e, cam, dist=0.0):
    import time, sys
    if dist > 3500.0:
        return 0
    k = getattr(e, 'id', 0)
    now = time.time()
    c = _PB_VIS.get(k)
    ttl = 0.25 + (int(k) & 3) * 0.035
    if c is not None and now - c[0] < ttl:
        return c[1]
    v = 0
    try:
        org = cam if (cam is not None and hasattr(cam, 'x')) else None
        if org is None:
            try:
                vp = me.getViewPos()
                if vp is not None and hasattr(vp, 'x'):
                    org = vp
            except Exception:
                pass
        if org is None:
            org = me.position
        h_aim = _pb_head_pos(e, 1.0)
        h_raw = _pb_head(e) if h_aim is None else None
        if h_aim is None and h_raw is None:
            h_raw = _pb_boneworld(e, 'head')
        if h_aim is None and h_raw is None:
            p_ent = getattr(e, 'position', None)
            if p_ent is not None:
                h_raw = type(me.position)(p_ent.x, p_ent.y + 16.5, p_ent.z)
        if h_raw is None and h_aim is None:
            raise Exception('no head pos')
        tgt = h_aim if h_aim is not None else h_raw
        su = sys.modules.get('shoot_utils')
        if su is not None and hasattr(su, 'isCanBeShot'):
            try:
                if su.isCanBeShot(org, tgt):
                    v = 1
            except Exception:
                pass
        else:
            sp = _pb_space()
            if sp is not None and hasattr(sp, 'RawRaycast'):
                target_id = getattr(e, 'id', None)
                try:
                    rc = sp.RawRaycast(org, 150.0, 19, with_trigger=False, to_pos=tgt)
                    if rc is None:
                        v = 1
                    else:
                        flags = getattr(rc, 'Flags', 0)
                        body = getattr(rc, 'Body', None)
                        if flags == 7 and body is None:
                            v = 1
                        elif body is not None:
                            oid = getattr(body, 'ownerid', None) or getattr(body, 'entity_id', None)
                            if oid == target_id:
                                v = 1
                except Exception:
                    pass
        if v == 0:
            try:
                if me.canSee(e):
                    v = 1
            except Exception:
                pass
    except Exception:
        pass
    if len(_PB_VIS) > 300:
        _PB_VIS.clear()
    _PB_VIS[k] = (now, v)
    return v
def _pb_team_id(entity):
    # Support object and dictionary camp records, without treating missing IDs
    # (or the unassigned zero ID) as proof that two players are opponents.
    ids = set()
    for record in (getattr(entity, 'campType', None), entity):
        if record is None:
            continue
        for name in ('teamID', 'teamId', 'team_id'):
            try:
                value = record.get(name) if isinstance(record, dict) else getattr(record, name, None)
                if callable(value):
                    value = value()
                if value is not None and int(value) > 0:
                    ids.add(int(value))
            except Exception:
                pass
    return next(iter(ids)) if len(ids) == 1 else None

def _pb_squad_member(me, entity):
    try:
        entity_id = int(entity.id)
        if entity_id > 0 and entity_id in getattr(me, 'fixedBattleTeamMateIds', ()):
            return True
    except Exception:
        entity_id = None
    try:
        roster = me.validBattleTeammates
    except Exception:
        roster = ()
    names = set()
    for field in ('nickname', 'playerName'):
        try:
            name = getattr(entity, field, None)
            if isinstance(name, (str, unicode)) and name:
                names.add(name)
        except Exception:
            pass
    try:
        for member in roster:
            try:
                member_id = member.get('id') if isinstance(member, dict) else getattr(member, 'id', None)
                if entity_id is not None and member_id is not None and int(member_id) == entity_id:
                    return True
            except Exception:
                pass
            for field in ('nickname', 'playerName'):
                try:
                    name = member.get(field) if isinstance(member, dict) else getattr(member, field, None)
                    if name and name in names:
                        return True
                except Exception:
                    pass
    except Exception:
        pass
    return False

def _pb_enemy(me, entity):
    if me is None or entity is None:
        return -1
    if entity is me:
        return 0
    try:
        if me.id == entity.id:
            return 0
    except Exception:
        pass
    # The live squad roster remains populated while lobby IsSameTeam is false.
    if _pb_squad_member(me, entity):
        return 0
    my_team, other_team = _pb_team_id(me), _pb_team_id(entity)
    if my_team is not None and other_team == my_team:
        return 0
    method_enemy = None
    for owner, other in ((me, entity), (entity, me)):
        try:
            method = getattr(owner, 'IsSameTeam', None)
            if callable(method):
                same = method(other)
                if same is True or same == 1:
                    return 0
                if same is False or same == 0:
                    method_enemy = 1
        except Exception:
            pass
    if my_team is not None and other_team is not None:
        return 1
    if _pb_is_training_dummy(entity):
        return 1
    # The live game API can resolve opponents when numeric IDs are absent.
    # A positive teammate result in either direction takes precedence.
    if method_enemy is not None:
        return method_enemy
    if _pb_combat_entity(entity):
        return 1
    return -1

def _pb_weapon_kind(entity):
    # Resolve only exposed weapon names; numeric IDs are not guessed.
    kinds = (
        (6, ('grenade', 'molotov', 'throwable')),
        (5, ('pistol', 'glock', 'desert eagle')),
        (4, ('shotgun', 'm870', 'saiga', 'aa12')),
        (3, ('sniper', 'awm', 'barrett', 'svd', 'qbu')),
        (2, ('smg', 'mp5', 'mp7', 'vector', 'p90', 'pp19', 'uzi')),
        (1, ('rifle', 'ak47', 'akm', 'm4a1', 'm416', 'scar', 'an94', 'aug')))
    for obj in _pb_fire_objects(entity):
        for field in ('weaponName', 'gunName', 'itemName', 'name'):
            if field == 'name' and obj is entity:
                continue
            try:
                name = getattr(obj, field, None)
                if callable(name):
                    name = name()
                if not isinstance(name, (str, unicode)):
                    continue
                name = name.lower()
                for kind, fragments in kinds:
                    if any(fragment in name for fragment in fragments):
                        return kind
            except Exception:
                pass
    return 0




def _pb_actions(me, cands, allc):
    import time
    global _PB_ACTION_TS
    now = time.time()
    c = _pb_aimcfg()
    fast_lock = bool(c and len(c) >= 4 and c[0] >= 0.5 and c[3] <= 0.5)
    min_dt = 0.008 if fast_lock else 0.018
    if now - _PB_ACTION_TS < min_dt:
        return
    _PB_ACTION_TS = now
    try:
        _pb_nrs_tick()
        _pb_silent(me, cands, allc)
    except Exception as exc:
        _pb_clear_silent()
        _PB_NRS['silent_error'] = '%s: %s' % (type(exc).__name__, str(exc)[:140])
    try:
        _pb_aim(me, cands, allc)
    except Exception as exc:
        _pb_clear_aim()
        _PB_TRG['message'] = 'Aim error: %s: %s' % (type(exc).__name__, str(exc)[:140])

def _pb_publish_aim_status():
    now = time.time()
    previous = globals().get('_PB_AIM_STATUS_TS', 0.)
    if 0 <= now - previous < .2:
        return
    globals()['_PB_AIM_STATUS_TS'] = now
    state = {'updated': now, 'aim_message': _PB_TRG.get('message', 'Waiting for battle'),
             'aim_selected': bool(_PB_TRG.get('selected')),
             'aim_input_accepted': bool(_PB_TRG.get('rotated')),
             'silent_enabled': bool(_PB_NRS['sil']),
             'silent_hook_classes': len(_PB_NRS.get('classes', ())),
             'silent_ray_calls': _PB_NRS.get('ray_calls', 0),
             'silent_redirects': _PB_SIL['n'],
             'silent_target_id': getattr(_PB_SIL.get('entity'), 'id', None),
             'silent_error': _PB_NRS.get('silent_error', ''),
             'xray_message': _pb_xray_message(),
             'xray_style': _PB_XRAY.style,
             'xray_effects': ['pink'] if _PB_XRAY.style == 1 else ['through_walls', 'body_highlight'],
             'visual_result_verified': False}
    path = os.path.join(_POSEIDON_DIR, 'feature-runtime-state.json')
    with open(path + '.new', 'w') as output:
        json.dump(state, output, allow_nan=False)
    getattr(os, 'replace', os.rename)(path + '.new', path)

def _pb_esp_detail(fs, hs, config, distance):
    import math
    if fs is None or hs is None:
        return False
    if config and len(config) > 26 and config[26] < 0.5:
        return False
    if config and len(config) > 46:
        limits = [limit for limit in config[45:47] if limit > 0]
        if config[44] < 0.5 or (limits and distance / 10.0 > min(limits)):
            return False
    if config and len(config) >= 22:
        width, height = config[8], config[9]
        feet = _pb_aim_screen(fs, width, height, config[16:22])
        head = _pb_aim_screen(hs, width, height, config[16:22])
        if not all(not math.isnan(v) and not math.isinf(v) for v in feet + head):
            return False
        return (abs(feet[1] - head[1]) >= 18.0 and
                max(feet[0], head[0]) >= 0 and min(feet[0], head[0]) <= width and
                max(feet[1], head[1]) >= 0 and min(feet[1], head[1]) <= height)
    return True


_PB_MODEL_SCALES = globals().get('_PB_MODEL_SCALES', {})
_PB_MODEL_SCALE_LAST_TICK = None
_PB_MODEL_SCALE_SESSION_STARTED = globals().get('_PB_MODEL_SCALE_SESSION_STARTED', time.time())


def _pb_scale_components(value):
    return float(value.x), float(value.y), float(value.z)


def _pb_same_scale(first, second):
    return all(abs(a - b) <= 1e-5 * max(1.0, abs(b)) for a, b in zip(first, second))


def _pb_try_model_scale(transform, current, applied):
    try:
        transform.localScale = type(current)(*applied)
        actual = _pb_scale_components(transform.localScale)
        if _pb_same_scale(actual, applied):
            return actual
    except Exception:
        pass
    # A setter can partially apply a change before failing. Restore the value
    # from this tick, which may already include a previous valid multiplier.
    try:
        transform.localScale = current
    except Exception:
        pass
    return None


def _pb_restore_model_scale(key):
    appearance, transform, baseline, applied = _PB_MODEL_SCALES.pop(key)
    try:
        current = transform.localScale
        if _pb_same_scale(_pb_scale_components(current), applied):
            transform.localScale = type(current)(*baseline)
    except Exception:
        # Appearance teardown can invalidate the native transform before cleanup.
        pass


def _pb_clear_model_scales():
    for key in list(_PB_MODEL_SCALES):
        _pb_restore_model_scale(key)


def _pb_sync_model_scales(config, local, enemies, now):
    import math
    import sys
    global _PB_MODEL_SCALE_LAST_TICK

    def factor(slot):
        value = config[slot]
        return value if 0.5 <= value <= 4.0 and abs(value - 1.0) > 1e-5 else 1.0

    if (not config or len(config) <= 71 or config[42] < _PB_MODEL_SCALE_SESSION_STARTED or
            not 0 <= now - config[42] <= 5.0):
        _pb_clear_model_scales()
        return
    enemy_factor, player_factor = factor(70), factor(71)
    if enemy_factor == player_factor == 1.0:
        _pb_clear_model_scales()
        return
    if _PB_MODEL_SCALE_LAST_TICK is not None and 0 <= now - _PB_MODEL_SCALE_LAST_TICK < 0.25:
        return
    _PB_MODEL_SCALE_LAST_TICK = now

    # v155 appearance Awake methods use gameObject.transform.localScale.
    # Resolve the appearance components directly so no guessed memory is written.
    third_person = getattr(sys.modules.get('player.appearance.PlayerTPAppear'), 'PlayerTPAppear', None)
    first_person = getattr(sys.modules.get('player.appearance.PlayerFPAppear'), 'PlayerFPAppear', None)
    wanted = {}
    claimed = set()

    def add(entity, appearance, cls, multiplier):
        try:
            if cls is None or not isinstance(appearance, cls):
                return
            game_object = appearance.gameObject
            if game_object.entity is not entity or id(game_object) in claimed:
                return
            transform = game_object.transform
            if transform is not None:
                claimed.add(id(game_object))
                wanted[id(appearance)] = (appearance, transform, multiplier)
        except Exception:
            pass

    if enemy_factor != 1.0:
        for entity in enemies.values():
            add(entity, getattr(entity, 'appear', None), third_person, enemy_factor)
    if player_factor != 1.0 and _pb_target_alive(local):
        add(local, getattr(local, 'appear', None), third_person, player_factor)
        player = getattr(sys.modules.get('Globals'), 'player', None)
        try:
            add(local, player.GetComponent('PlayerFPAppear'), first_person, player_factor)
        except Exception:
            pass

    for key in list(_PB_MODEL_SCALES):
        if key not in wanted:
            _pb_restore_model_scale(key)

    for key, (appearance, transform, multiplier) in wanted.items():
        try:
            value = transform.localScale
            current = _pb_scale_components(value)
            if not all(not math.isnan(axis) and not math.isinf(axis) and abs(axis) > 1e-6 for axis in current):
                continue
            previous = _PB_MODEL_SCALES.get(key)
            # Preserve an engine-side scale change instead of compounding ours.
            baseline = previous[2] if previous and _pb_same_scale(current, previous[3]) else current
            applied = tuple(axis * multiplier for axis in baseline)
            if not all(abs(axis) <= 3.402823466e38 for axis in applied):
                continue
            if not _pb_same_scale(current, applied):
                # Rebuild the rollback vector in case the getter returned a live view.
                applied = _pb_try_model_scale(transform, type(value)(*current), applied)
                if applied is None:
                    continue
            _PB_MODEL_SCALES[key] = (appearance, transform, baseline, applied)
        except Exception:
            pass


def _pb_esp(g):
    import time
    if g != _PB_GEN:
        return
    globals()['_PB_CALLBACK_PENDING'] = False
    globals()['_PB_LAST_CALLBACK'] = time.time()
    delay = 0.250
    mo = 0; ne = 0; na = 0
    me6 = [0.0] * 9
    try:
        _pb_install_spectator_hook(_PB_LAST_CALLBACK)
        me = BigWorld.player()
        if not _pb_gameplay_player(me):
            raise _PBNotBattle('not battle')
        delay = 0.020
        ents = BigWorld.entities
        ne = len(ents)
        mo = 1
        mp = me.position
        me6[0], me6[1], me6[2] = mp.x, mp.y, mp.z
        try:
            v = me.getViewPos()
            me6[3], me6[4], me6[5] = v.x, v.y, v.z
        except Exception:
            pass
        try:
            d = me.getViewDirection()
            me6[6], me6[7], me6[8] = d.x, d.y, d.z
        except Exception:
            pass
        lines = []
        cands = []
        allc = []
        enemy_entities = {}
        nb = 0
        rows = 0
        bcand = []
        live_bone_ids = set()
        mode, w2s = _pb_w2s_get()
        delay = 0.014
        frame_cfg = _pb_aimcfg()
        if frame_cfg and len(frame_cfg) >= 4 and frame_cfg[0] >= 0.5 and frame_cfg[3] <= 0.5 and _PB_TRG.get('selected'):
            delay = 0.010
        hide_bots = bool(frame_cfg and len(frame_cfg) >= 26 and frame_cfg[25] >= 0.5)
        draw_skeleton = not frame_cfg or len(frame_cfg) < 27 or frame_cfg[26] >= 0.5
        try:
            cam = _pb_cam_pos(me)
        except Exception:
            cam = me.getViewPos() if hasattr(me, 'getViewPos') else mp
        for k in list(ents.keys()):
            e = ents[k]
            if e is me or not _pb_combat_entity(e):
                continue
            try:
                eid = int(getattr(e, 'id', k) or k)
                hp, mhp = _pb_health(e)
                if not _pb_target_alive(e):
                    _PB_BMAP.pop(eid, None)
                    continue
                live_bone_ids.add(eid)
                na += 1
                p = e.position
                vid = getattr(e, 'vehicleEntID', 0) or 0
                if vid:
                    try:
                        p = ents[vid].position
                    except Exception:
                        pass
                try:
                    vp = e.getViewPos()
                    vx, vy, vz = vp.x, vp.y, vp.z
                except Exception:
                    vx, vy, vz = p.x, p.y + 18.0, p.z
                enemy = _pb_enemy(me, e)
                if enemy == 1 and not bool(getattr(e, 'deadInGame', False)):
                    enemy_entities[eid] = e
                if enemy == 0:
                    _PB_BMAP.pop(eid, None)
                    continue
                dx = p.x - mp.x; dy = p.y - mp.y; dz = p.z - mp.z
                dist = (dx * dx + dy * dy + dz * dz) ** 0.5
                vis = _pb_vis(me, e, cam, dist)
                kn = _pb_knocked(e, frame_cfg)
                nick = getattr(e, 'nickname', '') or getattr(e, 'playerName', '') or ''
                bot = _pb_is_bot(me, e, nick)
                try:
                    team = _pb_team_id(e) or 0
                except Exception:
                    team = 0
                sh = int(getattr(e, 'shieldHp', 0) or 0)
                msh = int(getattr(e, 'maxShieldHp', 0) or 0)
                fs = None; hs = None
                if mode >= 1:
                    hp_w = _pb_head_pos(e, 1.0)
                    if hp_w is None:
                        hp_w = _pb_head(e)
                        if hp_w is None:
                            hp_w = _pb_boneworld(e, 'head')
                    if hp_w is not None:
                        try:
                            import math
                            offset2 = (hp_w.x-p.x)**2 + (hp_w.y-p.y)**2 + (hp_w.z-p.z)**2
                            if math.isnan(offset2) or math.isinf(offset2) or offset2 > 1000000.0:
                                hp_w = None
                        except Exception:
                            hp_w = None
                    if hp_w is None:
                        try:
                            import math3d
                            hp_w = math3d.vector(p.x, p.y + 17.5, p.z)
                        except Exception:
                            try:
                                hp_w = type(p)(p.x, p.y + 17.5, p.z)
                            except Exception:
                                pass
                    if hp_w is not None:
                        try:
                            hs = w2s(hp_w)
                        except Exception:
                            hs = None
                    try:
                        fs = w2s(p)
                    except Exception:
                        fs = None
                    if fs is not None and hs is None:
                        try:
                            cs = w2s(e.getModelCenter())
                            hs = (cs[0], fs[1] - 2.0 * (fs[1] - cs[1]))
                        except Exception:
                            hs = (fs[0], fs[1] - 40.0)
                    elif hs is not None and fs is None:
                        fs = (hs[0], hs[1] + 40.0)
                skeleton_visible = mode >= 1 and draw_skeleton and _pb_esp_detail(fs, hs, frame_cfg, dist)
                if skeleton_visible:
                    bone_parts = []
                    for bone_key in _PB_SKEL:
                        joint = _pb_joint_screen(e, bone_key, w2s)
                        if joint is None:
                            bone_parts.append('0 0 0')
                        else:
                            bone_parts.append('1 %.4f %.4f' % (joint[0], joint[1]))
                    bone_text = ';'.join(bone_parts)
                else:
                    bone_text = ''
                on = 1 if (fs is not None or hs is not None) else 0
                if fs is None and hs is None:
                    fs = (0.0, 0.0); hs = (0.0, 0.0)
                elif fs is None:
                    fs = (hs[0], hs[1] + 40.0)
                elif hs is None:
                    hs = (fs[0], fs[1] - 40.0)
                nm = nick.strip().replace(' ', '_').replace('\t', '_').replace('\r', '').replace('\n', '').replace('|', '_')[:24]
                if not nm:
                    nm = 'Bot' if bot else 'Player'
                lines.append('%.4f %.4f %.4f %.4f %d %.2f %.2f %.2f %.2f %.2f %.2f %d %d %d %d %.3f %d %d %d %d %d %d %d %s|%s|0' %
                    (fs[0], fs[1], hs[0], hs[1], on, p.x, p.y, p.z, vx, vy, vz,
                     hp, mhp, enemy, vis, dist, kn, bot, team, sh, msh, 1 if vid else 0, eid, nm, bone_text))
                aim_candidate = enemy != 0 and not (hide_bots and bot)
                if on and aim_candidate:
                    cands.append((e, fs, hs, kn, vis, p, dist))
                if aim_candidate:
                    allc.append((e, kn, vis, p, dist))
                rows += 1
            except Exception:
                pass
        for cached_id in list(_PB_BMAP.keys()):
            if cached_id not in live_bone_ids:
                _PB_BMAP.pop(cached_id, None)
        _pb_actions(me, cands, allc)
        _pb_sync_model_scales(frame_cfg, me, enemy_entities, _PB_LAST_CALLBACK)
        try:
            _pb_xray_sync(frame_cfg, me, enemy_entities)
        except Exception as exc:
            _PB_XRAY.last_error = str(exc)[:120]
        bs = _PB_BS['s'] if _PB_BS['s'] is not None else -2
        trig = 1 if ((_PB_SIL['t'] is not None and _PB_SIL.get('tv') and _PB_SIL.get('dist', 9999) / 10.0 <= 200.0) or _PB_TRG['aim']) else 0
        spec_cnt = _pb_spectator_count(me)
        hdr = '%d %s %d %d %d %d' % (len(lines) - nb, ' '.join(['%.3f' % x for x in me6]), mode, bs, trig, spec_cnt)
        globals()['_PB_T'] = globals().get('_PB_T', 0) + 1
        _pb_publish(_PB_PATH, hdr + '\n' + '\n'.join(lines))
        global _PB_EMPTY
        _PB_EMPTY = False
    except _PBNotBattle:
        _pb_clear_model_scales()
        try:
            _pb_xray_clear()
        except Exception:
            pass
        _pb_clear_aim()
        _PB_TRG.update(aim=0, selected=0, rotated=0, message='Waiting for battle')
        try:
            _pb_empty()
        except Exception:
            pass
    except Exception as exc:
        # An incomplete tick must not replace a complete snapshot with an empty one.
        # Native code expires the last complete frame after 100 ms without an update.
        _pb_clear_model_scales()
        try:
            _pb_xray_clear()
        except Exception:
            pass
        _pb_clear_aim()
        _PB_TRG.update(aim=0, selected=0, rotated=0,
                       message='Frame error: %s: %s' % (type(exc).__name__, str(exc)[:140]))
    try:
        _poseidon_schedule(delay, g)
    except Exception:
        pass























def _pb_team_diag(me, ents):
    pass

def _pb_diag(me, ents):
    # Capture only bounded health observations, once per second from _pb_esp.
    # Read all supported aliases here so a cached/default hp=100 can be traced.
    try:
        import json
        import time
        players = [me]
        for key in list(ents.keys())[:1024]:
            entity = ents[key]
            if entity is not me and 'BattleGround' in type(entity).__name__:
                players.append(entity)
            if len(players) >= 16:
                break
        samples = []
        for entity in players:
            sample = _pb_health_sample(entity, True)
            sample.update(entity_id=str(getattr(entity, 'id', 'unknown'))[:64],
                          local=entity is me, entity_type=type(entity).__module__ + '.' + type(entity).__name__)
            samples.append(sample)
        report = {'updated': time.time(), 'generation': _PB_GEN, 'entities': samples}
        path = os.path.join(_POSEIDON_DIR, 'health-state.json')
        with open(path + '.new', 'w') as output:
            json.dump(report, output, allow_nan=False)
        getattr(os, 'replace', os.rename)(path + '.new', path)
    except Exception:
        pass
# One callback owner for ESP and aim. Heartbeats never stack loops.
_PB_CALLBACK_PENDING = False
_PB_LAST_CALLBACK = 0.0


def _poseidon_schedule(delay, generation):
    global _PB_CALLBACK_PENDING
    if generation != _PB_GEN or _PB_CALLBACK_PENDING:
        return False
    _PB_CALLBACK_PENDING = True
    try:
        BigWorld.callback(delay, lambda: _pb_esp(generation))
    except Exception:
        _PB_CALLBACK_PENDING = False
        raise
    return True


_PB_AC_PATCHED_MODS = set()


def _pb_ac_noop(*args, **kwargs):
    return None


def _pb_ac_true(*args, **kwargs):
    return True


def _pb_ac_false(*args, **kwargs):
    return False


def _pb_ac_empty_dict(*args, **kwargs):
    return {}


_PB_SPEC_REPORT = [None]
_PB_SPEC_LAST_HOOK_CHECK = None


def _pb_install_spectator_hook(now):
    global _PB_SPEC_LAST_HOOK_CHECK
    if _PB_SPEC_LAST_HOOK_CHECK is not None and 0 <= now - _PB_SPEC_LAST_HOOK_CHECK < 1.0:
        return
    _PB_SPEC_LAST_HOOK_CHECK = now
    import functools
    import sys
    # v155 forwards the watched player's count to this UI method. The observer
    # camera has a separate UI and can report counts for a different player.
    cls = getattr(sys.modules.get('ui.UIBattlegroundsInGame'), 'UIPanelMain', None)
    original = getattr(cls, 'onObserversCntChanged', None)
    if not callable(original) or getattr(original, '_pb_spectator_hook', False):
        return

    @functools.wraps(original)
    def on_count(self, count):
        try:
            player = BigWorld.player()
            if player is not None and _pb_gameplay_player(player):
                value = int(count)
                if not isinstance(count, bool) and value == count and 0 <= value <= 2147483647:
                    _PB_SPEC_REPORT[0] = (player, getattr(player, 'spaceID', None), value)
        except Exception:
            pass
        return original(self, count)

    on_count._pb_spectator_hook = True
    try:
        setattr(cls, 'onObserversCntChanged', on_count)
    except Exception:
        pass


def _pb_spectator_count(me):
    report = _PB_SPEC_REPORT[0]
    if report is None:
        return 0
    if report[0] is not me or report[1] != getattr(me, 'spaceID', None):
        _PB_SPEC_REPORT[0] = None
        return 0
    return report[2]


def _pb_is_bot(me, e, nick):
    nl = (nick or '').lower()
    if '[bot]' in nl or 'bot' in nl:
        return 1
    try:
        cname = type(e).__name__.lower()
        if any(w in cname for w in ('robot', 'dummy', 'npc', 'puppet', 'bot')):
            return 1
    except Exception:
        pass
    try:
        if hasattr(me, 'robotInAoI') and me.robotInAoI and e.id in me.robotInAoI:
            return 1
    except Exception:
        pass
    for attr in ('isRobot', 'is_robot', 'isBot', 'is_bot', 'isAI', 'is_ai',
                 'isDummy', 'is_dummy', 'isNpc', 'is_npc', 'isFake', 'is_fake',
                 'isServerBot'):
        try:
            v = getattr(e, attr, None)
            if callable(v):
                v = v()
            if v:
                return 1
        except Exception:
            pass
    for attr in ('robotId', 'aiType', 'ai_type'):
        try:
            v = getattr(e, attr, 0)
            if v and v != 0:
                return 1
        except Exception:
            pass
    return 0


def _pb_ac_install():
    # Idempotently patch v155 Python anticheat modules once loaded in sys.modules.
    specs = (
        ('entities.iAntiCheating', 'iAntiCheating', (
            ('startImportantValueCheck', _pb_ac_noop),
            ('excuteAnticheatTask', _pb_ac_noop),
            ('checkImportantValue', _pb_ac_noop),
            ('checkWeaponImportantValue', _pb_ac_noop),
            ('checkClientTimeSpeed', _pb_ac_noop),
            ('checkRC2ImportantValue', _pb_ac_noop),
            ('checkRC4ImportantValue', _pb_ac_noop),
            ('checkCurrentWeapaonProperty', _pb_ac_noop),
            ('_checkPhysicsValue', _pb_ac_noop),
            ('_checkWeaponValue', _pb_ac_noop),
            ('_checkSceneValue', _pb_ac_noop),
            ('kickOutToHall', _pb_ac_noop),
            ('startImportantValueFix', _pb_ac_noop),
            ('fixImportantValue', _pb_ac_noop),
            ('checkConstantValue', _pb_ac_noop),
            ('_checkConstantValueCoro', _pb_ac_noop),
            ('checkRandomSceneCollision', _pb_ac_noop),
            ('sweepTestCheck', _pb_ac_noop),
            ('checkGameFrame', _pb_ac_noop),
            ('checkClientAllProcess', _pb_ac_noop),
            ('checkRawInputMessage', _pb_ac_noop),
            ('checkMemSegment', _pb_ac_noop),
            ('checkMemDigest', _pb_ac_noop),
            ('checkACSDK', _pb_ac_noop),
            ('asyncCheckACSDK', _pb_ac_noop),
            ('coroCheckACSDK', _pb_ac_noop),
            ('_needReport', _pb_ac_false),
            ('checkFireSpeed', _pb_ac_noop),
            ('checkScreenCapture', _pb_ac_noop),
            ('constUpload', _pb_ac_noop),
        )),
        ('entities.iAntiCheatingWatcher', 'iAntiCheatingWatcher', (
            ('onRequestFileList', _pb_ac_noop),
            ('onRequestBLFileList', _pb_ac_noop),
            ('forceKillGame', _pb_ac_noop),
            ('uploadGameClientInfo', _pb_ac_noop),
            ('uploadGameClientProcess', _pb_ac_noop),
            ('uploadGameConfigFile', _pb_ac_noop),
            ('uploadGameNpkVersionInfo', _pb_ac_noop),
            ('doMLighting', _pb_ac_noop),
            ('presentMLighting', _pb_ac_noop),
            ('mlightingGame', _pb_ac_noop),
            ('setMLightingTimer', _pb_ac_noop),
            ('_onMLighting', _pb_ac_noop),
            ('uploadHTProtectInfo', _pb_ac_noop),
            ('onSyncMachineFingerprint', _pb_ac_noop),
            ('uploadAntiCheatingData', _pb_ac_noop),
            ('onSyncBanRelatedInfo', _pb_ac_noop),
        )),
        ('entities.iCheatSupervisor', 'iCheatSupervisor', (
            ('judgeCheat', _pb_ac_noop),
        )),
        ('anticheat_record.record_mgr', 'RecordMgr', (
            ('setSuspicious', _pb_ac_noop),
            ('pushBack', _pb_ac_noop),
            ('pushBackCameraRotate', _pb_ac_noop),
            ('pushBackShootAssist', _pb_ac_noop),
            ('pushBackVehicleShootAssist', _pb_ac_noop),
            ('pushBackHeight', _pb_ac_noop),
            ('triggerHurt', _pb_ac_noop),
            ('uploadBuffer', _pb_ac_noop),
        )),
        ('common.anticheat_utils', None, (
            ('checkNumberPoolAsync', _pb_ac_noop),
            ('checkNumberPoolSync', _pb_ac_noop),
            ('checkConstantFloatAsync', _pb_ac_noop),
            ('checkConstantFloatSync', _pb_ac_noop),
            ('checkPropertyValuesAsync', _pb_ac_noop),
            ('checkPropertyValuesSync', _pb_ac_noop),
            ('checkDataAsync', _pb_ac_noop),
            ('checkDataSync', _pb_ac_noop),
            ('checkDataSyncServerSide', _pb_ac_noop),
            ('checkCurrentWeaponProperty', _pb_ac_noop),
            ('checkCurrentWeaponPropertyServerSide', _pb_ac_noop),
            ('calcMemSegments', _pb_ac_empty_dict),
            ('checkMemSegmentValid', _pb_ac_true),
            ('checkMemRandomValue', _pb_ac_true),
            ('calcMemDigest', _pb_ac_empty_dict),
            ('acsdk_check', _pb_ac_noop),
            ('acsdk_upload_info', _pb_ac_noop),
            ('htprotect_upload_info', _pb_ac_noop),
            ('checkIpaFiles', _pb_ac_true),
        )),
    )
    for mod_name, cls_name, hooks in specs:
        if mod_name in _PB_AC_PATCHED_MODS:
            continue
        mod = sys.modules.get(mod_name)
        if mod is None:
            continue
        target = getattr(mod, cls_name, None) if cls_name else mod
        if target is None:
            continue
        for attr, fn in hooks:
            if hasattr(target, attr):
                try:
                    setattr(target, attr, fn)
                except Exception:
                    pass
        _PB_AC_PATCHED_MODS.add(mod_name)


def _poseidon_heartbeat():
    _pb_ac_install()
    _poseidon_schedule(0.250, _PB_GEN)
    state = {'updated': time.time(), 'build': _POSEIDON_SUPPORT_BUILD,
             'mode': 'hariki-esp-aim-single', 'ready': True,
             'callback_pending': _PB_CALLBACK_PENDING,
             'last_callback': _PB_LAST_CALLBACK, 'generation': _PB_GEN}
    path = os.path.join(_POSEIDON_DIR, 'bootstrap-state.json')
    with open(path + '.new', 'w') as stream:
        json.dump(state, stream, allow_nan=False)
    getattr(os, 'replace', os.rename)(path + '.new', path)


_pb_empty()
_poseidon_heartbeat()
