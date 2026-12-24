R"POSEIDON_BLOOD(
# -*- coding: utf-8 -*-
# ROS Hariki iOS v155: Real 3D Hit Effect replacer using verified BulletSfxDict .sfx paths.
import BigWorld
import os
import sys
import time

_PB_BLOOD_STATE = globals().setdefault('_PB_BLOOD_STATE', {
    'mode': 0, 'hooked': False, 'swapped': 0, 'dead_state': {}, 'spawned': [], 'error': ''})
_PB_BLOOD_STATE.setdefault('dead_state', {})
_PB_BLOOD_STATE.setdefault('spawned', [])

# Verified from assets.npk (BulletSfxDict): (otheravatar_sfx, ownavatar_sfx)
_PB_HIT_SFX_PRESETS = {
    1: ('effect/fx/weapon/bq_m14xuetielong_shouji01_s.sfx', 'effect/fx/weapon/bq_m14xuetielong_shouji01.sfx'),
    3: ('effect/fx/character/shouji_xuewu_vn.sfx', 'effect/fx/character/shouji_xuewu_s_vn.sfx'),
    4: ('effect/fx/weapon/cfq_03_yinghua_shouji_xuewu.sfx', 'effect/fx/weapon/cfq_03_yinghua_shouji_xuewu.sfx'),
    5: ('effect/fx/weapon/new_gun/xingkongyinhe/xingkongyinhe_shouji01_s.sfx', 'effect/fx/weapon/new_gun/xingkongyinhe/xingkongyinhe_shouji01.sfx'),
    6: ('effect/fx/weapon/bq_yuanziliebian_shouji01_s.sfx', 'effect/fx/weapon/bq_yuanziliebian_shouji01.sfx'),
    7: ('effect/fx/weapon/new_gun/jjq_jianyuqiang/jianyuqiang_shouji01_s.sfx', 'effect/fx/weapon/new_gun/jjq_jianyuqiang/jianyuqiang_shouji01.sfx'),
    8: ('effect/fx/weapon/new_gun/shuiqiangpp19/cfq_shuiqiang_shouji01_s.sfx', 'effect/fx/weapon/new_gun/shuiqiangpp19/cfq_shuiqiang_shouji01.sfx'),
    9: ('effect/fx/weapon/bq_lvjianshenghua_shouji01.sfx', 'effect/fx/weapon/bq_lvjianshenghua_shouji01_s.sfx'),
    10: ('effect/fx/weapon/bq_shengdanjieqiang_shouji01_s.sfx', 'effect/fx/weapon/bq_shengdanjieqiang_shouji01.sfx'),
    11: ('effect/fx/weapon/new_gun/qingrenjiechuizi/chuizi_shouji01_s.sfx', 'effect/fx/weapon/new_gun/qingrenjiechuizi/chuizi_shouji01.sfx'),
    12: ('effect/fx/weapon/new_gun/laba_mp7/labaqiang_mp7_shouji01_s.sfx', 'effect/fx/weapon/new_gun/laba_mp7/labaqiang_mp7_shouji01.sfx'),
}

_PB_BLOOD_ORIG = ('shouji_xuewu.sfx', 'shouji_xuewu_s.sfx')


def _pb_blood_mode():
    try:
        with open(os.path.join(_POSEIDON_DIR, 'aim_cfg.txt')) as stream:
            c = stream.read().split()
        if len(c) < 79 or not 0.0 <= time.time() - float(c[42]) <= 5.0:
            return 0
        m = int(round(float(c[78])))
        return m if m in _PB_HIT_SFX_PRESETS else 0
    except Exception:
        return 0


def _pb_blood_is_default_sfx(path):
    if not path:
        return False
    try:
        low = str(path).lower().replace('\\', '/')
    except Exception:
        return False
    for name in _PB_BLOOD_ORIG:
        if low.endswith(name):
            return True
    return False


def _pb_blood_remap_path(path, mode):
    pair = _PB_HIT_SFX_PRESETS.get(mode)
    if not pair:
        return path
    low = str(path).lower().replace('\\', '/')
    return pair[1] if '_s.' in low or '_s_' in low else pair[0]


def _pb_blood_spawn_3d(pos, mode):
    pair = _PB_HIT_SFX_PRESETS.get(mode)
    if not pair or pos is None:
        return
    world_mod = sys.modules.get('world')
    if world_mod is None:
        return
    try:
        scene = None
        get_sc = getattr(world_mod, 'get_active_scene', None)
        if callable(get_sc):
            scene = get_sc()
        if scene is None:
            return
        orig_ctor = _PB_BLOOD_STATE.get('orig_sfx') or getattr(world_mod, 'sfx', None)
        if not callable(orig_ctor):
            return
        new_sfx = orig_ctor(pair[0])
        if new_sfx is None:
            return
        try:
            new_sfx.world_position = pos
        except Exception:
            try:
                new_sfx.position = pos
            except Exception:
                pass
        try:
            scene.add_object(new_sfx)
        except Exception:
            pass
        try:
            new_sfx.restart()
        except Exception:
            pass
        now = time.time()
        _PB_BLOOD_STATE['spawned'].append((now, new_sfx))
        _PB_BLOOD_STATE['swapped'] += 1
    except Exception as exc:
        _PB_BLOOD_STATE['error'] = 'Spawn3D: %s' % str(exc)[:80]


def _pb_blood_cleanup_spawned(force_all=False):
    spawned = _PB_BLOOD_STATE['spawned']
    if not spawned:
        return
    now = time.time()
    scene = None
    world_mod = sys.modules.get('world')
    if world_mod is not None:
        get_sc = getattr(world_mod, 'get_active_scene', None)
        if callable(get_sc):
            try:
                scene = get_sc()
            except Exception:
                scene = None
    keep = []
    for ts, obj in spawned:
        if force_all or (now - ts >= 0.65):
            try:
                obj.visible = False
            except Exception:
                pass
            try:
                obj.shutdown(True)
            except Exception:
                pass
            if scene is not None:
                try:
                    scene.del_object(obj)
                except Exception:
                    pass
            try:
                obj.remove_from_parent()
            except Exception:
                pass
            try:
                obj.destroy()
            except Exception:
                pass
        else:
            keep.append((ts, obj))
    _PB_BLOOD_STATE['spawned'] = keep


def _pb_blood_scan_pooled(mode):
    world_mod = sys.modules.get('world')
    if world_mod is None:
        return
    get_all = getattr(world_mod, 'get_all_sfx', None)
    if not callable(get_all):
        return
    try:
        all_sfx = get_all()
        if not all_sfx:
            return
        dead_state = _PB_BLOOD_STATE['dead_state']
        own_ids = set(id(obj) for _, obj in _PB_BLOOD_STATE['spawned'])
        alive_ids = set()
        for sfx in all_sfx:
            if sfx is None:
                continue
            sid = id(sfx)
            if sid in own_ids:
                continue
            path = getattr(sfx, 'filename', None) or getattr(sfx, 'name', None) or ''
            if not _pb_blood_is_default_sfx(path):
                continue
            alive_ids.add(sid)
            pos = getattr(sfx, 'world_position', None) or getattr(sfx, 'position', None)
            if pos is None:
                continue
            if abs(float(pos.x)) < 1e-3 and abs(float(pos.y)) < 1e-3 and abs(float(pos.z)) < 1e-3:
                continue
            get_st = getattr(sfx, 'get_state', None)
            cur_st = int(get_st()) if callable(get_st) else None
            prev_dead = dead_state.get(sid)
            if prev_dead is None or (cur_st is not None and cur_st != prev_dead):
                try:
                    sfx.visible = False
                except Exception:
                    pass
                try:
                    sfx.alpha_percent = 0.0
                except Exception:
                    pass
                try:
                    sfx.shutdown(True)
                except Exception:
                    pass
                try:
                    dead_state[sid] = int(get_st()) if callable(get_st) else -999
                except Exception:
                    dead_state[sid] = -999
                _pb_blood_spawn_3d(pos, mode)
        if len(dead_state) > 128:
            for k in list(dead_state.keys()):
                if k not in alive_ids:
                    del dead_state[k]
    except Exception as exc:
        _PB_BLOOD_STATE['error'] = 'Scan: %s' % str(exc)[:80]


def _pb_blood_install_hooks():
    if _PB_BLOOD_STATE['hooked']:
        return
    world_mod = sys.modules.get('world')
    if world_mod is None:
        try:
            import world as world_mod
        except Exception:
            return

    def _wrap_sync(orig):
        def wrapped(path, *args, **kwargs):
            mode = _PB_BLOOD_STATE['mode']
            if mode and _pb_blood_is_default_sfx(path):
                path = _pb_blood_remap_path(path, mode)
                _PB_BLOOD_STATE['swapped'] += 1
            return orig(path, *args, **kwargs)
        wrapped._poseidon_blood3d = True
        return wrapped

    def _wrap_async(orig):
        def wrapped(path, cb=None, *args, **kwargs):
            mode = _PB_BLOOD_STATE['mode']
            if mode and _pb_blood_is_default_sfx(path):
                path = _pb_blood_remap_path(path, mode)
                _PB_BLOOD_STATE['swapped'] += 1
            return orig(path, cb, *args, **kwargs)
        wrapped._poseidon_blood3d = True
        return wrapped

    hooked_any = False
    for name in ('sfx', 'create_sfx'):
        orig = getattr(world_mod, name, None)
        if callable(orig) and not getattr(orig, '_poseidon_blood3d', False):
            if name == 'sfx':
                _PB_BLOOD_STATE['orig_sfx'] = orig
            try:
                setattr(world_mod, name, _wrap_sync(orig))
                hooked_any = True
            except Exception:
                pass
    orig_async = getattr(world_mod, 'create_sfx_async', None)
    if callable(orig_async) and not getattr(orig_async, '_poseidon_blood3d', False):
        try:
            setattr(world_mod, 'create_sfx_async', _wrap_async(orig_async))
            hooked_any = True
        except Exception:
            pass
    if hooked_any:
        _PB_BLOOD_STATE['hooked'] = True


def _pb_blood_restore_default():
    _PB_BLOOD_STATE['dead_state'].clear()
    world_mod = sys.modules.get('world')
    if world_mod is None:
        return
    get_all = getattr(world_mod, 'get_all_sfx', None)
    if not callable(get_all):
        return
    try:
        for sfx in (get_all() or ()):
            if sfx is None:
                continue
            path = getattr(sfx, 'filename', None) or getattr(sfx, 'name', None) or ''
            if not _pb_blood_is_default_sfx(path):
                continue
            try:
                sfx.visible = True
            except Exception:
                pass
            try:
                sfx.alpha_percent = 1.0
            except Exception:
                pass
    except Exception:
        pass


def _pb_blood_tick():
    delay = 0.25
    try:
        prev_mode = _PB_BLOOD_STATE['mode']
        mode = _pb_blood_mode()
        if mode != prev_mode:
            _pb_blood_cleanup_spawned(force_all=True)
            if mode == 0:
                _pb_blood_restore_default()
        else:
            _pb_blood_cleanup_spawned(force_all=False)
        _PB_BLOOD_STATE['mode'] = mode
        if mode:
            _pb_blood_scan_pooled(mode)
            delay = 0.016
    except Exception as exc:
        _PB_BLOOD_STATE['error'] = 'Tick: %s' % str(exc)[:80]
    try:
        BigWorld.callback(delay, _pb_blood_tick)
    except Exception:
        globals()['_PB_BLOOD_LOOP'] = False


if not globals().get('_PB_BLOOD_LOOP', False):
    globals()['_PB_BLOOD_LOOP'] = True
    _pb_blood_tick()
)POSEIDON_BLOOD"
