R"POSEIDON_NOFALL(
# -*- coding: utf-8 -*-
import BigWorld
import os
import sys
import time

_PB_NFD_STATE = globals().setdefault('_PB_NFD_STATE', {
    'enabled': False,
    'hooks': {},
    'wrapped_cc_cb': set(),
    'wrapped_methods': set(),
    'orig_fall_speed': {},
    'last_import': 0.0,
    'timer_id': None,
})

_PB_NFD_ENTITY_MODULES = (
    'entities.Avatar',
    'entities.PlayerAvatar',
    'entities.iAvatar',
)

_PB_NFD_TOUCH_METHODS = (
    'onTouchGround',
    '_onTouchGround',
    'on_touch_ground',
    'touchGround',
    '_touchGround',
    'onTouchGroundCallback',
    '_onTouchGroundCallback',
    'onLand',
    '_onLand',
)

_PB_NFD_DAMAGE_METHODS = (
    'calcFallDamage',
    '_calcFallDamage',
    'onFallDamage',
    '_onFallDamage',
    'hurtByFall',
    '_hurtByFall',
    'takeFallDamage',
    '_takeFallDamage',
    'doFallDamage',
    '_doFallDamage',
    'fallDamage',
)


def _pb_nfd_read_cfg():
    try:
        with open(os.path.join(_POSEIDON_DIR, 'aim_cfg.txt')) as f:
            vals = f.read().split()
        if len(vals) < 82:
            return False
        age = time.time() - float(vals[42])
        if not (0.0 <= age <= 5.0):
            return False
        return float(vals[81]) >= 0.5
    except Exception:
        return False


def _pb_nfd_get_move_unit_and_cc(player):
    if player is None:
        return (None, None)
    go = getattr(player, 'gameObject', None)
    if go is not None:
        comp_map = getattr(go, '____componentMap__', None)
        if isinstance(comp_map, dict):
            mu = comp_map.get('MoveUnit')
            if mu is not None:
                cc = getattr(mu, 'character', None)
                if cc is not None:
                    return (mu, cc)
        comps = getattr(go, '____components__', None)
        if isinstance(comps, (list, tuple)):
            for comp in comps:
                cc = getattr(comp, 'character', None)
                if cc is not None and (hasattr(cc, 'verticalVelocity') or hasattr(cc, 'setFallSpeed')):
                    return (comp, cc)
    for attr in ('char_ctrl', 'character_controller', '_char_ctrl',
                 'charCtrl', '_charCtrl', 'character', 'cc', 'physics', 'phys', 'motor'):
        obj = getattr(player, attr, None)
        if obj is not None and (
            hasattr(obj, 'setOnTouchGroundCallback') or
            hasattr(obj, 'set_touch_ground_callback') or
            hasattr(obj, 'setFallSpeed') or
            hasattr(obj, 'verticalVelocity')
        ):
            return (None, obj)
    return (None, None)


def _pb_nfd_get_char_ctrl(player):
    _, cc = _pb_nfd_get_move_unit_and_cc(player)
    return cc


def _pb_nfd_wrap_touch_method(orig):
    if getattr(orig, '_pb_nfd_wrapped', False):
        return orig

    def _wrapped_touch(self, *args, **kwargs):
        if _PB_NFD_STATE.get('enabled') and args and isinstance(args[0], (int, float)):
            args = (0.0,) + args[1:]
        return orig(self, *args, **kwargs)

    _wrapped_touch._pb_nfd_wrapped = True
    return _wrapped_touch


def _pb_nfd_wrap_damage_method(orig):
    if getattr(orig, '_pb_nfd_wrapped', False):
        return orig

    def _wrapped_damage(self, *args, **kwargs):
        if _PB_NFD_STATE.get('enabled'):
            return 0.0
        return orig(self, *args, **kwargs)

    _wrapped_damage._pb_nfd_wrapped = True
    return _wrapped_damage


def _pb_nfd_wrap_cb_setter(orig):
    if getattr(orig, '_pb_nfd_wrapped', False):
        return orig

    def _wrapped_setter(self_cc, cb, *args, **kwargs):
        if callable(cb) and not getattr(cb, '_pb_nfd_cb_wrapped', False):
            orig_cb = cb

            def _safe_cb(*cb_args, **cb_kwargs):
                if _PB_NFD_STATE.get('enabled') and cb_args and isinstance(cb_args[0], (int, float)):
                    cb_args = (0.0,) + cb_args[1:]
                return orig_cb(*cb_args, **cb_kwargs)

            _safe_cb._pb_nfd_cb_wrapped = True
            cb = _safe_cb
        return orig(self_cc, cb, *args, **kwargs)

    _wrapped_setter._pb_nfd_wrapped = True
    return _wrapped_setter


def _pb_nfd_wrap_fall_cb_setter(orig):
    if getattr(orig, '_pb_nfd_wrapped', False):
        return orig

    def _wrapped_fall_setter(self_cc, cb, *args, **kwargs):
        if callable(cb) and not getattr(cb, '_pb_nfd_cb_wrapped', False):
            orig_cb = cb

            def _safe_fall_cb(*cb_args, **cb_kwargs):
                if _PB_NFD_STATE.get('enabled'):
                    return None
                return orig_cb(*cb_args, **cb_kwargs)

            _safe_fall_cb._pb_nfd_cb_wrapped = True
            cb = _safe_fall_cb
        return orig(self_cc, cb, *args, **kwargs)

    _wrapped_fall_setter._pb_nfd_wrapped = True
    return _wrapped_fall_setter


def _pb_nfd_hook_class(cls):
    if cls is None or cls is object:
        return
    st = _PB_NFD_STATE
    cls_dict = getattr(cls, '__dict__', {})

    touch_names = list(_PB_NFD_TOUCH_METHODS)
    dmg_names = list(_PB_NFD_DAMAGE_METHODS)
    for name in cls_dict.keys():
        low = name.lower()
        if 'touchground' in low or 'touch_ground' in low:
            if name not in touch_names:
                touch_names.append(name)
        elif any(tag in low for tag in ('falldamage', 'fall_damage', 'hurtbyfall', 'takefalldamage')):
            if name not in dmg_names:
                dmg_names.append(name)

    for name in touch_names:
        if name not in cls_dict:
            continue
        fn = cls_dict[name]
        if not callable(fn) or getattr(fn, '_pb_nfd_wrapped', False):
            continue
        try:
            wrapped = _pb_nfd_wrap_touch_method(fn)
            setattr(cls, name, wrapped)
            st['hooks'][(cls, name)] = fn
            st['wrapped_methods'].add((id(cls), name))
        except Exception:
            pass

    for name in dmg_names:
        if name not in cls_dict:
            continue
        fn = cls_dict[name]
        if not callable(fn) or getattr(fn, '_pb_nfd_wrapped', False):
            continue
        try:
            wrapped = _pb_nfd_wrap_damage_method(fn)
            setattr(cls, name, wrapped)
            st['hooks'][(cls, name)] = fn
            st['wrapped_methods'].add((id(cls), name))
        except Exception:
            pass


def _pb_nfd_hook_modules():
    st = _PB_NFD_STATE
    if time.time() - st['last_import'] >= 1.0:
        st['last_import'] = time.time()
        for mod_name in _PB_NFD_ENTITY_MODULES:
            if mod_name not in sys.modules:
                try:
                    __import__(mod_name, fromlist=[mod_name.rsplit('.', 1)[-1]])
                except Exception:
                    pass
    for mod_name in _PB_NFD_ENTITY_MODULES:
        mod = sys.modules.get(mod_name)
        if mod is None:
            continue
        cls_name = mod_name.rsplit('.', 1)[-1]
        cls = getattr(mod, cls_name, None)
        if cls is not None:
            for base in getattr(cls, '__mro__', (cls,)):
                _pb_nfd_hook_class(base)


def _pb_nfd_hook_cc(cc):
    if cc is None:
        return
    st = _PB_NFD_STATE
    cc_type = type(cc)
    for setter_name, wrapper_fn in (
        ('setOnTouchGroundCallback', _pb_nfd_wrap_cb_setter),
        ('set_touch_ground_callback', _pb_nfd_wrap_cb_setter),
        ('setOnFallCallback', _pb_nfd_wrap_fall_cb_setter),
    ):
        if hasattr(cc_type, setter_name):
            fn = getattr(cc_type, setter_name)
            if callable(fn) and not getattr(fn, '_pb_nfd_wrapped', False):
                try:
                    setattr(cc_type, setter_name, wrapper_fn(fn))
                    st['hooks'][(cc_type, setter_name)] = fn
                    st['wrapped_cc_cb'].add((id(cc_type), setter_name))
                except Exception:
                    pass


def _pb_nfd_apply_fall_speed_fallback(cc, enabled):
    st = _PB_NFD_STATE
    if cc is None:
        return
    key = id(cc)
    if enabled:
        # Clamp C++ downward verticalVelocity ([Character+0xd8] -> landing [Character+0xd4])
        # below the fall-damage / hard-land threshold so health, fall sound, and drop
        # animation never trigger on touchdown.
        if hasattr(cc, 'verticalVelocity'):
            try:
                vv = float(cc.verticalVelocity)
                if vv < -5.5:
                    cc.verticalVelocity = -5.5
            except Exception:
                pass
        if hasattr(cc, 'getFallSpeed') and hasattr(cc, 'setFallSpeed'):
            try:
                cur = float(cc.getFallSpeed())
                if key not in st['orig_fall_speed']:
                    st['orig_fall_speed'][key] = (cc, cur)
                if cur > 5.5:
                    cc.setFallSpeed(5.5)
            except Exception:
                pass
    elif key in st['orig_fall_speed']:
        saved_cc, orig = st['orig_fall_speed'].pop(key)
        try:
            saved_cc.setFallSpeed(orig)
        except Exception:
            pass


def _pb_nfd_tick():
    try:
        enabled = _pb_nfd_read_cfg()
        _PB_NFD_STATE['enabled'] = enabled
        player = BigWorld.player()
        if player is None:
            return
        if enabled:
            _pb_nfd_hook_modules()
            for base in getattr(type(player), '__mro__', (type(player),)):
                _pb_nfd_hook_class(base)
        mu, cc = _pb_nfd_get_move_unit_and_cc(player)
        if enabled and mu is not None:
            for base in getattr(type(mu), '__mro__', (type(mu),)):
                _pb_nfd_hook_class(base)
            pctrl = getattr(mu, '_playerCtrl', None)
            if pctrl is not None:
                for base in getattr(type(pctrl), '__mro__', (type(pctrl),)):
                    _pb_nfd_hook_class(base)
        if cc is not None:
            if enabled:
                _pb_nfd_hook_cc(cc)
            _pb_nfd_apply_fall_speed_fallback(cc, enabled)
    except Exception:
        pass


def _pb_nfd_install():
    _pb_nfd_hook_modules()
    try:
        import Timer
        old_id = _PB_NFD_STATE.get('timer_id')
        if old_id is not None:
            try:
                Timer.delTimer(old_id)
            except Exception:
                pass
        _PB_NFD_STATE['timer_id'] = Timer.addRepeatTimer(1.0 / 60.0, _pb_nfd_tick)
        return
    except Exception:
        pass
    try:
        def _bw_loop():
            _pb_nfd_tick()
            try:
                BigWorld.callback(1.0 / 60.0, _bw_loop)
            except Exception:
                pass
        BigWorld.callback(1.0 / 60.0, _bw_loop)
    except Exception:
        pass


_pb_nfd_install()
)POSEIDON_NOFALL"
