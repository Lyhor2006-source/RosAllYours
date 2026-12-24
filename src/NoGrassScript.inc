R"POSEIDON_NOGRASS(
# -*- coding: utf-8 -*-
# ROS Hariki iOS v155: No Grass (cancels bound iAntiCheating timer + disables meadow/vegetation cleanly).
import BigWorld
import json
import os
import sys
import time

_PB_NOGRASS_STATE = globals().setdefault('_PB_NOGRASS_STATE', {
    'enabled': False, 'error': '', 'applied': [], 'scene_id': 0,
    'orig_meadow_range': None, 'orig_meadow_sys_range': None,
    'orig_veg_enable': None, 'orig_veg_density': None, 'orig_veg_range': None,
    'hooked_ac': set(), 'ac_blocked': 0, 'ac_timer_paused': False, 'last_diag': 0.0})
_PB_NOGRASS_STATE.setdefault('hooked_ac', set())
_PB_NOGRASS_STATE.setdefault('ac_blocked', 0)
_PB_NOGRASS_STATE.setdefault('ac_timer_paused', False)


def _pb_nograss_config():
    try:
        with open(os.path.join(_POSEIDON_DIR, 'aim_cfg.txt')) as stream:
            values = stream.read().split()
        if len(values) < 78:
            return False
        age = time.time() - float(values[42])
        return 0.0 <= age <= 5.0 and float(values[77]) >= 0.5
    except (IOError, OSError, ValueError):
        # Transient file-replace race: keep previous state instead of flickering off/on.
        return None
    except Exception as exc:
        _PB_NOGRASS_STATE['error'] = 'Config: %s' % str(exc)[:100]
        return None


def _pb_nograss_pause_ac_timer():
    # startImportantValueFix() binds self.fixImportantValue before we hook the class,
    # so cancel the already-running repeat timer on BigWorld.player() while No Grass is ON.
    try:
        local = BigWorld.player()
        if local is None:
            return
        tid = getattr(local, '_iAntiCheating__timerCheckFixValue', None)
        if tid is not None:
            import Timer
            Timer.delTimer(tid)
            try:
                setattr(local, '_iAntiCheating__timerCheckFixValue', None)
            except Exception:
                pass
            _PB_NOGRASS_STATE['ac_timer_paused'] = True
            _PB_NOGRASS_STATE['ac_blocked'] += 1
    except Exception:
        pass


def _pb_nograss_resume_ac_timer():
    if not _PB_NOGRASS_STATE.get('ac_timer_paused'):
        return
    _PB_NOGRASS_STATE['ac_timer_paused'] = False
    try:
        local = BigWorld.player()
        if local is None:
            return
        if getattr(local, '_iAntiCheating__timerCheckFixValue', None) is None:
            starter = getattr(local, 'startImportantValueFix', None)
            if callable(starter):
                starter()
    except Exception:
        pass


def _pb_nograss_hook_anticheat():
    candidates = []
    mod = sys.modules.get('entities.iAntiCheating') or sys.modules.get('iAntiCheating')
    if mod is not None:
        cls = getattr(mod, 'iAntiCheating', None)
        if cls is not None:
            candidates.append(cls)
    try:
        local = BigWorld.player()
        if local is not None:
            for cls in type(local).__mro__:
                if 'fixImportantValue' in cls.__dict__:
                    candidates.append(cls)
    except Exception:
        pass
    for cls in candidates:
        if cls in _PB_NOGRASS_STATE['hooked_ac']:
            continue
        original = getattr(cls, 'fixImportantValue', None)
        if not callable(original) or getattr(original, '_poseidon_nograss_ac', False):
            _PB_NOGRASS_STATE['hooked_ac'].add(cls)
            continue

        def make_wrapped(orig_fn):
            def wrapped(self, *args, **kwargs):
                if _PB_NOGRASS_STATE['enabled']:
                    _PB_NOGRASS_STATE['ac_blocked'] += 1
                    return None
                return orig_fn(self, *args, **kwargs)
            wrapped._poseidon_nograss_ac = True
            return wrapped

        try:
            setattr(cls, 'fixImportantValue', make_wrapped(original))
            _PB_NOGRASS_STATE['hooked_ac'].add(cls)
        except Exception as exc:
            _PB_NOGRASS_STATE['error'] = 'Hook AC: %s' % str(exc)[:80]


def _pb_nograss_get_scene():
    try:
        import world
        get_scene = getattr(world, 'get_active_scene', None)
        scene = get_scene() if callable(get_scene) else None
        if scene is not None:
            return scene
    except Exception:
        pass
    try:
        import libclaudia
        app = getattr(libclaudia, 'Application', None)
        get_scene = getattr(app, 'GetScene', None) if app is not None else None
        if callable(get_scene):
            return get_scene()
    except Exception:
        pass
    return None


def _pb_nograss_call_range(setter, value):
    if isinstance(value, (tuple, list)):
        try:
            setter(*value)
            return True
        except Exception:
            try:
                setter(value)
                return True
            except Exception:
                return False
    try:
        setter(value)
        return True
    except Exception:
        return False


def _pb_nograss_is_zero(value):
    if isinstance(value, (tuple, list)):
        return bool(value) and all(float(v) == 0.0 for v in value)
    try:
        return float(value) == 0.0
    except Exception:
        return False


def _pb_nograss_zero_range(setter, orig):
    if isinstance(orig, (tuple, list)) and len(orig) > 0:
        zeros = tuple(0.0 for _ in orig)
        if _pb_nograss_call_range(setter, zeros):
            return True
    for args in ((0.0, 0.0, 0.0, 0.0), (0.0, 0.0, 0.0), (0.0,)):
        try:
            setter(*args)
            return True
        except Exception:
            pass
    return False


def _pb_nograss_reset_orig():
    for key in ('orig_meadow_range', 'orig_meadow_sys_range',
                'orig_veg_enable', 'orig_veg_density', 'orig_veg_range'):
        _PB_NOGRASS_STATE[key] = None


def _pb_nograss_apply(scene):
    if scene is None:
        return
    if _PB_NOGRASS_STATE['scene_id'] != id(scene):
        _PB_NOGRASS_STATE['scene_id'] = id(scene)
        _pb_nograss_reset_orig()
    applied = []
    # Never touch set_EnableDetail or set_detail_view_range (they collapse terrain mesh/height).
    landscape = getattr(scene, 'landscape', None)
    if landscape is not None:
        set_meadow_range = getattr(landscape, 'set_meadow_view_range', None)
        if callable(set_meadow_range):
            get_meadow_range = getattr(landscape, 'get_meadow_view_range', None)
            cur = None
            if callable(get_meadow_range):
                try:
                    cur = get_meadow_range()
                except Exception:
                    cur = None
            if _PB_NOGRASS_STATE['orig_meadow_range'] is None:
                _PB_NOGRASS_STATE['orig_meadow_range'] = cur if cur is not None else (150.0, 150.0, 150.0, 150.0)
            if cur is None or not _pb_nograss_is_zero(cur):
                if _pb_nograss_zero_range(set_meadow_range, _PB_NOGRASS_STATE['orig_meadow_range']):
                    applied.append('landscape.set_meadow_view_range')
            else:
                applied.append('landscape.set_meadow_view_range')
    meadow = getattr(scene, 'meadow', None)
    if meadow is not None:
        set_view_range = getattr(meadow, 'set_view_range', None)
        if callable(set_view_range):
            get_view_range = getattr(meadow, 'get_view_range', None)
            cur = None
            if callable(get_view_range):
                try:
                    cur = get_view_range()
                except Exception:
                    cur = None
            if _PB_NOGRASS_STATE['orig_meadow_sys_range'] is None:
                _PB_NOGRASS_STATE['orig_meadow_sys_range'] = cur if cur is not None else (150.0, 150.0, 150.0, 150.0)
            if cur is None or not _pb_nograss_is_zero(cur):
                if _pb_nograss_zero_range(set_view_range, _PB_NOGRASS_STATE['orig_meadow_sys_range']):
                    applied.append('meadow.set_view_range')
            else:
                applied.append('meadow.set_view_range')
    if hasattr(scene, 'vegetation_enable'):
        try:
            cur = bool(scene.vegetation_enable)
            if _PB_NOGRASS_STATE['orig_veg_enable'] is None:
                _PB_NOGRASS_STATE['orig_veg_enable'] = cur
            if cur:
                scene.vegetation_enable = False
            applied.append('scene.vegetation_enable')
        except Exception:
            pass
    if hasattr(scene, 'vegetation_density'):
        try:
            cur = float(scene.vegetation_density)
            if _PB_NOGRASS_STATE['orig_veg_density'] is None:
                _PB_NOGRASS_STATE['orig_veg_density'] = cur
            if cur != 0.0:
                scene.vegetation_density = 0.0
            applied.append('scene.vegetation_density')
        except Exception:
            pass
    set_veg_range = getattr(scene, 'set_vegetation_visible_range', None)
    if callable(set_veg_range):
        get_veg_range = getattr(scene, 'get_vegetation_visible_range', None)
        cur = None
        if callable(get_veg_range):
            try:
                cur = get_veg_range()
            except Exception:
                cur = None
        if _PB_NOGRASS_STATE['orig_veg_range'] is None:
            _PB_NOGRASS_STATE['orig_veg_range'] = cur if cur is not None else 150.0
        if cur is None or not _pb_nograss_is_zero(cur):
            try:
                set_veg_range(0.0)
                applied.append('scene.set_vegetation_visible_range')
            except Exception:
                pass
        else:
            applied.append('scene.set_vegetation_visible_range')
    _PB_NOGRASS_STATE['applied'] = applied


def _pb_nograss_restore(scene):
    if scene is not None and _PB_NOGRASS_STATE['scene_id'] == id(scene):
        landscape = getattr(scene, 'landscape', None)
        if landscape is not None and _PB_NOGRASS_STATE['orig_meadow_range'] is not None:
            try:
                _pb_nograss_call_range(landscape.set_meadow_view_range, _PB_NOGRASS_STATE['orig_meadow_range'])
            except Exception:
                pass
        meadow = getattr(scene, 'meadow', None)
        if meadow is not None and _PB_NOGRASS_STATE['orig_meadow_sys_range'] is not None:
            try:
                _pb_nograss_call_range(meadow.set_view_range, _PB_NOGRASS_STATE['orig_meadow_sys_range'])
            except Exception:
                pass
        if _PB_NOGRASS_STATE['orig_veg_enable'] is not None:
            try:
                scene.vegetation_enable = _PB_NOGRASS_STATE['orig_veg_enable']
            except Exception:
                pass
        if _PB_NOGRASS_STATE['orig_veg_density'] is not None:
            try:
                scene.vegetation_density = _PB_NOGRASS_STATE['orig_veg_density']
            except Exception:
                pass
        if _PB_NOGRASS_STATE['orig_veg_range'] is not None:
            try:
                scene.set_vegetation_visible_range(_PB_NOGRASS_STATE['orig_veg_range'])
            except Exception:
                pass
    _pb_nograss_reset_orig()
    _PB_NOGRASS_STATE['scene_id'] = 0
    _PB_NOGRASS_STATE['applied'] = []
    _pb_nograss_resume_ac_timer()


def _pb_nograss_diagnostics(now):
    if now - _PB_NOGRASS_STATE['last_diag'] < 2.0:
        return
    _PB_NOGRASS_STATE['last_diag'] = now
    try:
        path = os.path.join(_POSEIDON_DIR, 'no-grass-state.json')
        payload = {
            'enabled': _PB_NOGRASS_STATE['enabled'],
            'applied': list(_PB_NOGRASS_STATE['applied']),
            'ac_blocked': _PB_NOGRASS_STATE['ac_blocked'],
            'ac_timer_paused': _PB_NOGRASS_STATE['ac_timer_paused'],
            'error': _PB_NOGRASS_STATE['error'],
            'updated': now,
        }
        with open(path + '.new', 'w') as stream:
            json.dump(payload, stream)
        try:
            os.rename(path + '.new', path)
        except OSError:
            os.remove(path)
            os.rename(path + '.new', path)
    except Exception:
        pass


def _pb_nograss_tick():
    delay = 0.5
    try:
        now = time.time()
        _pb_nograss_hook_anticheat()
        cfg_enabled = _pb_nograss_config()
        if cfg_enabled is None:
            enabled = _PB_NOGRASS_STATE['enabled']
        else:
            enabled = cfg_enabled
        was_enabled = _PB_NOGRASS_STATE['enabled']
        _PB_NOGRASS_STATE['enabled'] = enabled
        scene = _pb_nograss_get_scene()
        if enabled:
            _pb_nograss_pause_ac_timer()
            _pb_nograss_apply(scene)
        elif was_enabled or _PB_NOGRASS_STATE['applied']:
            _pb_nograss_restore(scene)
        _pb_nograss_diagnostics(now)
    except Exception as exc:
        _PB_NOGRASS_STATE['error'] = 'Tick: %s' % str(exc)[:100]
    try:
        BigWorld.callback(delay, _pb_nograss_tick)
    except Exception as exc:
        _PB_NOGRASS_STATE['error'] = 'Schedule: %s' % str(exc)[:100]
        globals()['_PB_NOGRASS_LOOP'] = False


if not globals().get('_PB_NOGRASS_LOOP', False):
    globals()['_PB_NOGRASS_LOOP'] = True
    _pb_nograss_tick()
)POSEIDON_NOGRASS"
