R"POSEIDON_GUN(
# -*- coding: utf-8 -*-
# v155 weapon appearance scale, applied to the local player's gun only.
import BigWorld
import json
import math
import os
import sys
import time

_PB_GUN_STATE = globals().setdefault('_PB_GUN_STATE', {
    'seen': {}, 'scaled': {}, 'hooks': {}, 'error': '', 'last_diag': 0.0,
    'last_import': 0.0, 'factor': 1.0})
_PB_GUN_CLASSES = ('WeaponFPAppear', 'WeaponTPAppear', 'WeaponFPPAppear')


def _pb_gun_config():
    try:
        with open(os.path.join(_POSEIDON_DIR, 'aim_cfg.txt')) as stream:
            values = stream.read().split()
        if len(values) < 74 or not 0.0 <= time.time() - float(values[42]) <= 5.0:
            return 1.0
        factor = float(values[73])
        return factor if 0.5 <= factor <= 4.0 and not math.isnan(factor) and not math.isinf(factor) else 1.0
    except Exception as exc:
        _PB_GUN_STATE['error'] = 'Config: %s' % str(exc)[:100]
        return 1.0


def _pb_gun_owner(appearance, local):
    for obj in (getattr(appearance, 'gameObject', None),
                getattr(appearance, 'master', None),
                getattr(getattr(appearance, 'master', None), 'gameObject', None)):
        try:
            if obj is local or obj.entity is local:
                return True
        except Exception:
            pass
    return False


def _pb_gun_type(appearance):
    # v155 doSetRail reads weaponData.weaponType and compares DtsWeaponType.Gun.
    import dts_const
    for data in (getattr(appearance, '_gunData', None),
                 getattr(getattr(appearance, '_railInst', None), 'weaponData', None),
                 getattr(appearance, 'weaponData', None)):
        try:
            if data.weaponType == dts_const.DtsWeaponType.Gun:
                return True
        except Exception:
            pass
    return False


def _pb_gun_capture(original):
    def wrapped(self, *args, **kwargs):
        result = original(self, *args, **kwargs)
        if _PB_GUN_STATE['factor'] != 1.0:
            _PB_GUN_STATE['seen'][id(self)] = self
        return result
    wrapped._poseidon_gun_scale = True
    return wrapped


def _pb_gun_install():
    if time.time() - _PB_GUN_STATE['last_import'] >= 1.0:
        _PB_GUN_STATE['last_import'] = time.time()
        for name in _PB_GUN_CLASSES:
            module_name = 'weapon.appearance.' + name
            if module_name not in sys.modules:
                try:
                    __import__(module_name, fromlist=[name])
                except ImportError:
                    pass
    for name in _PB_GUN_CLASSES:
        module = sys.modules.get('weapon.appearance.' + name)
        cls = getattr(module, name, None)
        if cls is None:
            continue
        for method in ('Awake', 'onLoadModel', 'doSetRail'):
            key = (name, method)
            if key in _PB_GUN_STATE['hooks']:
                continue
            original = getattr(cls, method, None)
            if not callable(original):
                continue
            try:
                setattr(cls, method, _pb_gun_capture(original))
                _PB_GUN_STATE['hooks'][key] = original
            except Exception as exc:
                _PB_GUN_STATE['error'] = 'Hook %s.%s: %s' % (name, method, str(exc)[:80])


def _pb_gun_existing(local):
    # GetComponent is used by v155 appearance code and by the player-scale path.
    owners = (getattr(sys.modules.get('Globals'), 'player', None),
              getattr(local, 'gameObject', None))
    for owner in owners:
        if owner is None:
            continue
        for name in _PB_GUN_CLASSES:
            try:
                obj = owner.GetComponent(name)
                cls = getattr(sys.modules.get('weapon.appearance.' + name), name, None)
                if cls is not None and isinstance(obj, cls):
                    _PB_GUN_STATE['seen'][id(obj)] = obj
            except Exception:
                pass


def _pb_gun_vector(value):
    axes = (float(value.x), float(value.y), float(value.z))
    if not all(not math.isnan(axis) and not math.isinf(axis) and abs(axis) > 1e-6 for axis in axes):
        raise ValueError('Invalid scale')
    return axes


def _pb_gun_same(left, right):
    return all(abs(a - b) <= 1e-4 * max(1.0, abs(a), abs(b))
               for a, b in zip(left, right))


def _pb_gun_restore(key):
    saved = _PB_GUN_STATE['scaled'].pop(key, None)
    if saved is None:
        return
    appearance, transform, baseline, applied = saved
    try:
        value = transform.localScale
        if _pb_gun_same(_pb_gun_vector(value), applied):
            transform.localScale = type(value)(*baseline)
    except Exception:
        pass


def _pb_gun_sync():
    factor = _pb_gun_config()
    _PB_GUN_STATE['factor'] = factor
    if factor == 1.0:
        for key in list(_PB_GUN_STATE['scaled']):
            _pb_gun_restore(key)
        _PB_GUN_STATE['seen'].clear()
        return
    _pb_gun_install()
    local = BigWorld.player()
    if local is not None:
        _pb_gun_existing(local)
    if len(_PB_GUN_STATE['seen']) > 64:
        for key in list(_PB_GUN_STATE['seen'])[:-64]:
            _pb_gun_restore(key)
            _PB_GUN_STATE['seen'].pop(key, None)
    wanted = set()
    if factor != 1.0 and local is not None:
        for key, appearance in list(_PB_GUN_STATE['seen'].items()):
            try:
                if not _pb_gun_owner(appearance, local) or not _pb_gun_type(appearance):
                    continue
                transform = appearance.gameObject.transform
                value = transform.localScale
                current = _pb_gun_vector(value)
                previous = _PB_GUN_STATE['scaled'].get(key)
                baseline = previous[2] if previous and _pb_gun_same(current, previous[3]) else current
                applied = tuple(axis * factor for axis in baseline)
                if any(abs(axis) > 3.402823466e38 for axis in applied):
                    continue
                if not _pb_gun_same(current, applied):
                    try:
                        transform.localScale = type(value)(*applied)
                        if not _pb_gun_same(_pb_gun_vector(transform.localScale), applied):
                            raise ValueError('Scale readback differs')
                    except Exception:
                        try:
                            transform.localScale = type(value)(*current)
                        except Exception:
                            pass
                        raise
                _PB_GUN_STATE['scaled'][key] = (appearance, transform, baseline, applied)
                wanted.add(key)
            except Exception as exc:
                _PB_GUN_STATE['error'] = 'Scale: %s' % str(exc)[:100]
    for key in list(_PB_GUN_STATE['scaled']):
        if key not in wanted:
            _pb_gun_restore(key)
    if factor == 1.0:
        _PB_GUN_STATE['seen'].clear()


def _pb_gun_diagnostics():
    now = time.time()
    if now - _PB_GUN_STATE['last_diag'] < 1.0:
        return
    _PB_GUN_STATE['last_diag'] = now
    data = {'updated': now, 'factor': _PB_GUN_STATE['factor'],
            'captured': len(_PB_GUN_STATE['seen']),
            'scaled': len(_PB_GUN_STATE['scaled']),
            'hooked_methods': len(_PB_GUN_STATE['hooks']),
            'error': _PB_GUN_STATE['error']}
    path = os.path.join(_POSEIDON_DIR, 'gun-scale-state.json')
    try:
        with open(path + '.new', 'w') as stream:
            json.dump(data, stream, allow_nan=False)
        os.rename(path + '.new', path)
    except Exception:
        pass


def _pb_gun_tick():
    try:
        _pb_gun_sync()
        _pb_gun_diagnostics()
    except Exception as exc:
        _PB_GUN_STATE['error'] = 'Tick: %s' % str(exc)[:100]
    try:
        BigWorld.callback(0.2 if _PB_GUN_STATE['factor'] != 1.0 else 0.5,
                          _pb_gun_tick)
    except Exception as exc:
        _PB_GUN_STATE['error'] = 'Schedule: %s' % str(exc)[:100]
        globals()['_PB_GUN_LOOP'] = False


if not globals().get('_PB_GUN_LOOP', False):
    globals()['_PB_GUN_LOOP'] = True
    _pb_gun_tick()
)POSEIDON_GUN"
