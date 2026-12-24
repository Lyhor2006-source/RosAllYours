R"POSEIDON_MOVEMENT(
# -*- coding: utf-8 -*-
import BigWorld
import os
import time

_PB_MOVE_STATE = globals().setdefault('_PB_MOVE_STATE', {
    'speed_scale': 1.0,
    'wall_walk': False,
    'orig_speeds': {},
    'orig_col': {},
    'orig_walk_dir_fn': None,
    'hooked_cc_type': None,
    'timer_id': None,
})


def _pb_move_read_cfg():
    try:
        with open(os.path.join(_POSEIDON_DIR, 'aim_cfg.txt')) as f:
            vals = f.read().split()
        if len(vals) < 81:
            return None
        age = time.time() - float(vals[42])
        if not (0.0 <= age <= 5.0):
            return (1.0, False)
        spd = float(vals[79])
        if spd < 1.0 or spd > 5.0:
            spd = 1.0
        wall = float(vals[80]) >= 0.5
        return (spd, wall)
    except Exception:
        return None


def _pb_move_get_char_ctrl(player):
    for attr in ('char_ctrl', 'character_controller', '_char_ctrl', 'cc', 'physics'):
        obj = getattr(player, attr, None)
        if obj is not None:
            return obj
    return None


def _pb_move_apply_speed(player, scale):
    st = _PB_MOVE_STATE
    orig = st['orig_speeds']
    speed_attrs = (
        'speed_scale', 'move_speed_scale', 'run_speed_scale',
        'move_speed', 'run_speed', 'max_speed', 'speed',
    )
    for attr in speed_attrs:
        try:
            val = getattr(player, attr, None)
            if isinstance(val, (int, float)):
                if attr not in orig:
                    orig[attr] = float(val)
                base = orig[attr]
                target = base * scale if scale > 1.01 else base
                if abs(float(val) - target) > 1e-3:
                    setattr(player, attr, target)
        except Exception:
            pass

    cc = _pb_move_get_char_ctrl(player)
    if cc is not None:
        cc_type = type(cc)
        if st['hooked_cc_type'] is not cc_type and hasattr(cc_type, 'set_walk_direction'):
            try:
                orig_fn = getattr(cc_type, 'set_walk_direction')
                if not getattr(orig_fn, '_pb_wrapped', False):
                    def _wrapped_walk_dir(self_cc, vec, *args, **kwargs):
                        sc = _PB_MOVE_STATE.get('speed_scale', 1.0)
                        if sc > 1.01 and vec is not None:
                            try:
                                vec = vec * sc
                            except Exception:
                                pass
                        return orig_fn(self_cc, vec, *args, **kwargs)
                    _wrapped_walk_dir._pb_wrapped = True
                    setattr(cc_type, 'set_walk_direction', _wrapped_walk_dir)
                    st['orig_walk_dir_fn'] = orig_fn
                    st['hooked_cc_type'] = cc_type
            except Exception:
                pass


def _pb_move_apply_wall(player, enabled):
    st = _PB_MOVE_STATE
    orig = st['orig_col']
    cc = _pb_move_get_char_ctrl(player)
    if cc is None:
        return
    for attr in ('collision_mask', 'mask', 'filter_mask'):
        try:
            if hasattr(cc, attr):
                cur = getattr(cc, attr)
                if isinstance(cur, int):
                    if attr not in orig:
                        orig[attr] = cur
                    # Keep ground bit (1) so player does not fall through terrain while clearing wall bits.
                    target = (orig[attr] & 1) if enabled else orig[attr]
                    if cur != target:
                        setattr(cc, attr, target)
        except Exception:
            pass
    for attr in ('enable_collision', 'collision_enabled'):
        try:
            if hasattr(cc, attr):
                cur = getattr(cc, attr)
                if isinstance(cur, bool):
                    if attr not in orig:
                        orig[attr] = cur
                    target = (not enabled) if enabled else orig[attr]
                    if cur != target:
                        setattr(cc, attr, target)
        except Exception:
            pass


def _pb_move_tick():
    try:
        cfg = _pb_move_read_cfg()
        if cfg is None:
            return
        spd, wall = cfg
        _PB_MOVE_STATE['speed_scale'] = spd
        _PB_MOVE_STATE['wall_walk'] = wall
        player = BigWorld.player()
        if player is None:
            return
        _pb_move_apply_speed(player, spd)
        _pb_move_apply_wall(player, wall)
    except Exception:
        pass


def _pb_move_install():
    try:
        import Timer
        old_id = _PB_MOVE_STATE.get('timer_id')
        if old_id is not None:
            try:
                Timer.delTimer(old_id)
            except Exception:
                pass
        _PB_MOVE_STATE['timer_id'] = Timer.addRepeatTimer(0.1, _pb_move_tick)
    except Exception:
        pass


_pb_move_install()
)POSEIDON_MOVEMENT"
