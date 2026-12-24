R"POSEIDON_MOVE(
# -*- coding: utf-8 -*-
import BigWorld
import json
import math
import os
import time

# All-Yours 1.2026.1219.1: getWalkDirection returns velocity;
# setWalkDirection takes velocity / 60. They are not a symmetric pair.
_PB_MOVE_ATTRS = (
    'gameObject', '_phys', '_char', 'char_ctrl', 'character_controller',
    '_char_ctrl', 'charCtrl', '_charCtrl', 'character', '_character',
    'cc', 'physics', 'phys', 'motor', '_motor', 'controller', '_controller',
)
_PB_MOVE_STATE = globals().setdefault('_PB_MOVE_STATE_V2', {
    'owner': None, 'cc': None, 'saved': {}, 'anchor': None,
    'last_tick': None, 'timer_id': None, 'generation': 0,
    'last_diag': 0.0, 'writes': 0, 'error': '', 'path': '',
})


def _pb_move_xyz(value):
    xyz = (float(value.x), float(value.y), float(value.z))
    if any(math.isnan(v) or math.isinf(v) for v in xyz):
        raise ValueError('non-finite movement vector')
    return xyz


def _pb_move_read_cfg():
    try:
        with open(os.path.join(_POSEIDON_DIR, 'aim_cfg.txt')) as f:
            vals = f.read().split()
        if len(vals) < 81:
            return (1.0, False)
        age = time.time() - float(vals[42])
        if not (0.0 <= age <= 5.0):
            return (1.0, False)
        speed = float(vals[79])
        if math.isnan(speed) or math.isinf(speed) or speed <= 0:
            speed = 1.0
        return (max(1.0, min(100.0, speed)), float(vals[80]) >= 0.5)
    except Exception:
        return (1.0, False)


def _pb_move_get_char_ctrl(player):
    # Only search objects owned by this player, including native descriptors
    # and slots. A nearest-object GC scan may select another player's Character.
    queue = [(player, 'player', 0)]
    visited = set()
    while queue and len(visited) < 96:
        obj, path, depth = queue.pop(0)
        if obj is None or id(obj) in visited:
            continue
        visited.add(id(obj))
        if (callable(getattr(obj, 'getWalkDirection', None)) and
                hasattr(obj, 'position')):
            _PB_MOVE_STATE['path'] = path
            return obj
        if depth >= 4:
            continue
        names = list(_PB_MOVE_ATTRS)
        try:
            names.extend(vars(obj).keys())
        except Exception:
            pass
        try:
            for cls in type(obj).__mro__:
                slots = getattr(cls, '__slots__', ())
                names.extend((slots,) if isinstance(slots, str) else slots)
        except Exception:
            pass
        for name in set(names):
            try:
                child = getattr(obj, name, None)
                if child is not None and not isinstance(child, (int, float, str, bytes, bool)):
                    queue.append((child, path + '.' + name, depth + 1))
            except Exception:
                pass
    return None


def _pb_move_restore():
    st = _PB_MOVE_STATE
    cc = st['cc']
    for name, value in list(st['saved'].items()):
        try:
            setattr(cc, name, value)
            del st['saved'][name]
        except Exception as exc:
            st['error'] = 'restore %s: %s' % (name, exc)
    st['anchor'] = None


def _pb_move_diag(speed, wall):
    st = _PB_MOVE_STATE
    now = time.time()
    if now - st['last_diag'] < 1.0:
        return
    st['last_diag'] = now
    try:
        data = dict(timestamp=now, speed_scale=speed, wall_requested=wall,
                    controller_path=st['path'], controller_found=st['cc'] is not None,
                    position_writes=st['writes'], error=st['error'])
        with open(os.path.join(_POSEIDON_DIR, 'movement-state.json'), 'w') as f:
            json.dump(data, f)
    except Exception:
        pass


def _pb_move_tick():
    st = _PB_MOVE_STATE
    speed, wall = _pb_move_read_cfg()
    now = time.time()
    previous = st['last_tick']
    st['last_tick'] = now
    # Do not catch up suspended frames with a large teleport.
    dt = min(0.1, max(0.0, now - previous)) if previous is not None else 0.0
    try:
        player = BigWorld.player()
        cc = _pb_move_get_char_ctrl(player) if player is not None else None
        if player is not st['owner'] or cc is not st['cc']:
            _pb_move_restore()
            if st['saved']:
                raise RuntimeError('previous controller restore pending')
            st.update(owner=player, cc=cc, path=st['path'] if cc is not None else '')
            dt = 0.0
        st['error'] = ''
        if cc is None:
            if wall or speed > 1.0:
                st['error'] = 'local Character with position/getWalkDirection unavailable'
            return
        if not wall:
            _pb_move_restore()
        if not wall and speed <= 1.0:
            return
        velocity = _pb_move_xyz(cc.getWalkDirection())
        position = cc.position
        px, py, pz = _pb_move_xyz(position)
        if wall:
            # Character.position is writable; gravity methods are absent.
            # Hold altitude instead of assigning guessed water/swimming flags.
            if st['anchor'] is None:
                st['anchor'] = (px, py, pz)
            for name in ('filter', 'group'):
                if hasattr(cc, name):
                    if name not in st['saved']:
                        st['saved'][name] = getattr(cc, name)
                    setattr(cc, name, 0)
            ax, ay, az = st['anchor']
            target = (ax + velocity[0] * dt * speed, ay,
                      az + velocity[2] * dt * speed)
        else:
            # The controller supplies 1x motion; add only the excess.
            target = (px + velocity[0] * dt * (speed - 1.0), py,
                      pz + velocity[2] * dt * (speed - 1.0))
        position.x, position.y, position.z = target
        cc.position = position
        if wall:
            st['anchor'] = target
            if hasattr(cc, 'verticalVelocity'):
                cc.verticalVelocity = 0.0
        st['writes'] += 1
    except Exception as exc:
        st['error'] = '%s: %s' % (type(exc).__name__, exc)
        _pb_move_restore()
    finally:
        _pb_move_diag(speed, wall)


def _pb_move_install():
    st = _PB_MOVE_STATE
    st['generation'] += 1
    generation = st['generation']
    try:
        import Timer
        if st['timer_id'] is not None:
            Timer.delTimer(st['timer_id'])
        st['timer_id'] = Timer.addRepeatTimer(1.0 / 60.0, _pb_move_tick)
        return
    except Exception:
        pass
    def loop():
        if generation != st['generation']:
            return
        _pb_move_tick()
        BigWorld.callback(1.0 / 60.0, loop)
    try:
        BigWorld.callback(1.0 / 60.0, loop)
    except Exception as exc:
        st['error'] = 'movement scheduler unavailable: %s' % exc
        _pb_move_diag(1.0, False)


_pb_move_install()
)POSEIDON_MOVE"
