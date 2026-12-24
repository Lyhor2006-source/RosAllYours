R"POSEIDON_BOMB(
# -*- coding: utf-8 -*-
# ROS Hariki iOS v155: freeze thrown bombs and suppress explosion visuals.
import BigWorld
import json
import os
import sys
import time

_PB_BOMB_STATE = globals().setdefault('_PB_BOMB_STATE', {
    'enabled': False, 'error': '', 'intercepts': {}, 'last_diag': 0.0,
    'last_import': 0.0,
    'hooked': {}, 'classes': [], 'bomb_classes': [], 'effect_classes': [],
    'stopped': set(), 'effect_stopped': set(), 'visible': 0, 'visible_effects': 0})
for _key, _empty in (('bomb_classes', []), ('effect_classes', []),
                     ('effect_stopped', set()), ('visible_effects', 0)):
    _PB_BOMB_STATE.setdefault(_key, _empty)

_PB_BOMB_NAMES = ('DtsBombSummonEntity', 'DtsBombCarrierSummonEntity',
                  'DtsFlowerSummonEntity', 'DtsFlowerCarrierSummonEntity',
                  'DtsBulletSummonBombEntity')
_PB_EXPLOSION_NAMES = ('iDtsExplode', 'iDtsMultipleExplode',
                       'DtsExplodeImmediatelyEntity')
_PB_SMOKE_NAMES = ('AutoRoyaleSmoke',)


def _pb_bomb_config():
    try:
        with open(os.path.join(_POSEIDON_DIR, 'aim_cfg.txt')) as stream:
            values = stream.read().split()
        if len(values) < 73:
            return False
        age = time.time() - float(values[42])
        return 0.0 <= age <= 5.0 and float(values[72]) >= 0.5
    except Exception as exc:
        _PB_BOMB_STATE['error'] = 'Config: %s' % str(exc)[:100]
        return False


def _pb_bomb_position(entity):
    try:
        source = entity.throwPos
        transform = entity.gameObject.transform
        try:
            from libclaudia import Vector3
            transform.position = Vector3(source.x, source.y, source.z)
        except ImportError:
            transform.position = type(transform.position)(source.x, source.y, source.z)
        return True
    except Exception as exc:
        _PB_BOMB_STATE['error'] = 'Position: %s' % str(exc)[:100]
        return False


def _pb_bomb_wrapper(original, method):
    def wrapped(self, *args, **kwargs):
        if not _PB_BOMB_STATE['enabled']:
            return original(self, *args, **kwargs)
        # Never block lifecycle/weapon methods on an Avatar / local player.
        if hasattr(self, 'dtsCurWeapon') or hasattr(self, 'camCtrlComp'):
            if method in ('enterWorld', 'set_points', 'onAddPoint', 'initMotor'):
                return original(self, *args, **kwargs)
        counts = _PB_BOMB_STATE['intercepts']
        counts[method] = counts.get(method, 0) + 1
        if method == 'initMotor':
            _pb_bomb_position(self)
        # Skip motor setup, impact/fuse callbacks, explosion RPC, and local SFX.
        return None
    wrapped._poseidon_bomb_freeze = True
    return wrapped


def _pb_bomb_patch_class(cls, class_name):
    if cls is None or cls in _PB_BOMB_STATE['classes']:
        return
    methods = ('doExploedAndNotifyServer', 'doExplode', 'onExploded',
               'damageFlowControl', 'damageCheck')
    if class_name in _PB_BOMB_NAMES:
        methods += ('initMotor', 'onMotorHit', 'onMotorTimeOut',
                    'onMotorTouchGround', 'onMotorTouchBreakElement',
                    '_delayExplode', 'loadSfx', 'loadFlashSfx', 'bindBombEffect')
    elif class_name == 'DtsExplodeImmediatelyEntity':
        methods += ('enterWorld', 'set_points', 'onAddPoint')
    installed = 0
    already_wrapped = 0
    for method in methods:
        original = getattr(cls, method, None)
        if not callable(original):
            continue
        if getattr(original, '_poseidon_bomb_freeze', False):
            already_wrapped += 1
            continue
        try:
            setattr(cls, method, _pb_bomb_wrapper(original, method))
            _PB_BOMB_STATE['hooked'][(class_name, method)] = original
            installed += 1
        except Exception as exc:
            _PB_BOMB_STATE['error'] = 'Hook %s.%s: %s' % (
                class_name, method, str(exc)[:80])
    if installed or already_wrapped:
        _PB_BOMB_STATE['classes'].append(cls)
        if class_name in _PB_BOMB_NAMES:
            _PB_BOMB_STATE['bomb_classes'].append(cls)
        else:
            _PB_BOMB_STATE['effect_classes'].append(cls)


def _pb_bomb_install():
    target_names = _PB_BOMB_NAMES + _PB_EXPLOSION_NAMES
    if len(_PB_BOMB_STATE['classes']) >= len(target_names):
        return
    now = time.time()
    if (_PB_BOMB_STATE['enabled'] and
            now - _PB_BOMB_STATE['last_import'] >= 1.0):
        _PB_BOMB_STATE['last_import'] = now
        for class_name in target_names:
            if any(name.rsplit('.', 1)[-1] == class_name for name in sys.modules):
                continue
            for module_name in ('entities.' + class_name, class_name):
                try:
                    __import__(module_name, fromlist=[class_name])
                    break
                except ImportError:
                    pass
    for module_name, module in list(sys.modules.items()):
        if module_name.rsplit('.', 1)[-1] not in target_names:
            continue
        class_name = module_name.rsplit('.', 1)[-1]
        cls = getattr(module, class_name, None)
        _pb_bomb_patch_class(cls, class_name)
    # BigWorld can expose an entity before its NPK module appears in sys.modules.
    for entity in list(BigWorld.entities.values()):
        for cls in type(entity).__mro__:
            class_name = getattr(cls, '__name__', '')
            if class_name in target_names:
                _pb_bomb_patch_class(cls, class_name)


def _pb_bomb_stop_existing():
    bomb_seen = set()
    effect_seen = set()
    visible = 0
    visible_effects = 0
    bomb_classes = tuple(_PB_BOMB_STATE['bomb_classes'])
    effect_classes = tuple(_PB_BOMB_STATE['effect_classes'])
    if not bomb_classes and not effect_classes:
        _PB_BOMB_STATE['visible'] = 0
        _PB_BOMB_STATE['visible_effects'] = 0
        return
    for entity in list(BigWorld.entities.values()):
        key = id(entity)
        if bomb_classes and isinstance(entity, bomb_classes):
            visible += 1
            bomb_seen.add(key)
            if key not in _PB_BOMB_STATE['stopped']:
                motor = getattr(entity, '_motor', None)
                if motor is not None:
                    for stop_name in ('stop', 'Stop'):
                        stop_fn = getattr(motor, stop_name, None)
                        if callable(stop_fn):
                            try:
                                stop_fn()
                            except Exception:
                                pass
                            break
                _pb_bomb_position(entity)
                _pb_bomb_stop_effect(entity)
                _PB_BOMB_STATE['stopped'].add(key)
        elif effect_classes and isinstance(entity, effect_classes):
            visible_effects += 1
            effect_seen.add(key)
            if key not in _PB_BOMB_STATE['effect_stopped']:
                if _pb_bomb_stop_effect(entity):
                    _PB_BOMB_STATE['effect_stopped'].add(key)
    _PB_BOMB_STATE['stopped'].intersection_update(bomb_seen)
    _PB_BOMB_STATE['effect_stopped'].intersection_update(effect_seen)
    _PB_BOMB_STATE['visible'] = visible
    _PB_BOMB_STATE['visible_effects'] = visible_effects


def _pb_bomb_stop_effect(entity):
    stopped = False
    present = False
    for name in ('explodeSfx', 'explodeSubSfx', 'sfx', 'bombSfx', 'smokeSfx',
                 'flashSfx', 'eff', 'effList'):
        try:
            effects = getattr(entity, name, None)
            if isinstance(effects, dict):
                effects = effects.values()
            elif not isinstance(effects, (tuple, list, set)):
                effects = (effects,)
            for effect in effects:
                if effect is None:
                    continue
                present = True
                stop = getattr(effect, 'Stop', None)
                if callable(stop):
                    stop()
                    stopped = True
        except Exception as exc:
            _PB_BOMB_STATE['error'] = 'Effect.Stop: %s' % str(exc)[:100]
    for cleanup_name in ('stopEffect', 'stopEff'):
        try:
            cleanup = getattr(entity, cleanup_name, None)
            if callable(cleanup) and (present or cleanup_name == 'stopEff'):
                cleanup()
                stopped = True
        except Exception as exc:
            _PB_BOMB_STATE['error'] = '%s: %s' % (cleanup_name, str(exc)[:100])
    return stopped


def _pb_bomb_diagnostics(now):
    if now - _PB_BOMB_STATE['last_diag'] < 1.0:
        return
    _PB_BOMB_STATE['last_diag'] = now
    data = {
        'updated': now, 'enabled': bool(_PB_BOMB_STATE['enabled']),
        'hooked_methods': len(_PB_BOMB_STATE['hooked']),
        'hooked_classes': [cls.__name__ for cls in _PB_BOMB_STATE['classes']],
        'visible_bombs': _PB_BOMB_STATE['visible'],
        'visible_explosion_entities': _PB_BOMB_STATE['visible_effects'],
        'stopped_explosion_entities': len(_PB_BOMB_STATE['effect_stopped']),
        'intercepts': dict(_PB_BOMB_STATE['intercepts']),
        'error': _PB_BOMB_STATE['error']}
    path = os.path.join(_POSEIDON_DIR, 'bomb-freeze-state.json')
    try:
        with open(path + '.new', 'w') as stream:
            json.dump(data, stream, allow_nan=False)
        try:
            os.rename(path + '.new', path)
        except OSError:
            os.remove(path)
            os.rename(path + '.new', path)
    except Exception:
        pass


def _pb_bomb_tick():
    try:
        _PB_BOMB_STATE['enabled'] = _pb_bomb_config()
        if _PB_BOMB_STATE['enabled']:
            _pb_bomb_install()
            _pb_bomb_stop_existing()
        else:
            _PB_BOMB_STATE['stopped'].clear()
            _PB_BOMB_STATE['effect_stopped'].clear()
            _PB_BOMB_STATE['visible'] = 0
            _PB_BOMB_STATE['visible_effects'] = 0
        _pb_bomb_diagnostics(time.time())
    except Exception as exc:
        _PB_BOMB_STATE['error'] = 'Tick: %s' % str(exc)[:100]
    try:
        BigWorld.callback(0.3 if _PB_BOMB_STATE['enabled'] else 0.5, _pb_bomb_tick)
    except Exception as exc:
        _PB_BOMB_STATE['error'] = 'Schedule: %s' % str(exc)[:100]
        globals()['_PB_BOMB_LOOP'] = False


if not globals().get('_PB_BOMB_LOOP', False):
    globals()['_PB_BOMB_LOOP'] = True
    _pb_bomb_tick()
)POSEIDON_BOMB"
