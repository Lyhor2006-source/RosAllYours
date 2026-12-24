R"POSEIDON_FLY(
# -*- coding: utf-8 -*-
import BigWorld
import json
import math
import os
import time

_PB_FLY_ATTRS = (
    'gameObject', 'transform', 'collider', 'components', 'componentList', 'comp_list',
    '_phys', '_char', 'char_ctrl', 'character_controller',
    '_char_ctrl', 'charCtrl', '_charCtrl', 'character', '_character',
    'cc', 'physics', 'phys', 'motor', '_motor', 'controller', '_controller',
    '_provider', 'provider', '_characterObject', 'characterObject',
)
_PB_FLY_STATE = globals().setdefault('_PB_FLY_STATE', {
    'owner': None, 'cc': None, 'orig_gravity': None, 'was_active': False,
    'anchor': None, 'last_tick': None, 'generation': 0,
    'last_diag': 0.0, 'writes': 0, 'error': '', 'path': '',
})


def _pb_fly_xyz(value):
    xyz = (float(value.x), float(value.y), float(value.z))
    if any(math.isnan(v) or math.isinf(v) for v in xyz):
        raise ValueError('non-finite fly vector')
    return xyz


def _pb_fly_read_cfg():
    st = _PB_FLY_STATE
    st['config_status'] = 'reading'
    try:
        with open(os.path.join(_POSEIDON_DIR, 'aim_cfg.txt')) as f:
            vals = f.read().split()
        if len(vals) < 84:
            st['config_status'] = 'short-or-stale'
            return (False, 12.0, 0.0)
        age = time.time() - float(vals[42])
        if not (0.0 <= age <= 5.0):
            st['config_status'] = 'short-or-stale'
            return (False, 12.0, 0.0)
        enabled = float(vals[82]) >= 0.5
        speed = float(vals[83])
        if math.isnan(speed) or math.isinf(speed) or speed <= 0.0:
            speed = 12.0
        vert = float(vals[84]) if len(vals) >= 85 else 0.0
        if math.isnan(vert) or math.isinf(vert):
            vert = 0.0
        st['config_status'] = 'fresh'
        return (enabled, max(1.0, min(100.0, speed)), max(-1.0, min(1.0, vert)))
    except Exception as exc:
        st['config_status'] = 'read-error: %s' % exc
        return (False, 12.0, 0.0)


def _pb_fly_get_char_ctrl(player):
    # Native descriptors and component containers are absent from vars/slots.
    # Keep the search rooted at the local player; never search global entities.
    st = _PB_FLY_STATE
    st['lookup_trace'] = []
    queue = [(player, 'player', 0)]
    visited = set()
    while queue and len(visited) < 192:
        obj, path, depth = queue.pop(0)
        if obj is None or id(obj) in visited:
            continue
        visited.add(id(obj))
        try:
            if (callable(getattr(obj, 'getWalkDirection', None)) and
                    hasattr(obj, 'position')):
                st['path'] = path
                return obj
        except Exception:
            continue
        if depth >= 6:
            continue
        names = list(_PB_FLY_ATTRS)
        try:
            names.extend(vars(obj).keys())
        except Exception:
            pass
        try:
            names.extend(name for name in dir(obj) if any(tag in name.lower()
                for tag in ('phys', 'char', 'motor', 'movement', 'component', 'controller', 'gameobject',
                            'transform', 'collider', 'provider', 'body', 'rigid', 'move', 'ctrl')))
        except Exception:
            pass
        try:
            for cls in type(obj).__mro__:
                slots = getattr(cls, '__slots__', ())
                names.extend((slots,) if isinstance(slots, str) else slots)
        except Exception:
            pass
        children = []
        if isinstance(obj, dict):
            children = [(str(key), value) for key, value in list(obj.items())[:64]]
        elif isinstance(obj, (list, tuple)):
            children = [(str(index), value) for index, value in enumerate(obj[:64])]
        else:
            seen_names = set()
            for name in names[:256]:
                if name in seen_names or name in ('entities', 'space', 'target', 'parent'):
                    continue
                seen_names.add(name)
                try:
                    children.append((name, getattr(obj, name, None)))
                except Exception:
                    pass
        if len(st['lookup_trace']) < 32:
            st['lookup_trace'].append(dict(path=path, type=type(obj).__name__,
                members=[name for name, child in children][:48]))
        for name, child in children:
            if (child is not None and not callable(child) and
                    not isinstance(child, (int, float, str, bytes, bool))):
                if len(queue) < 256:
                    queue.append((child, path + '.' + name, depth + 1))
    st['path'] = ''
    return None

def _pb_fly_restore():
    st = _PB_FLY_STATE
    cc = st['cc']
    if cc is not None:
        if st['orig_gravity'] is not None and callable(getattr(cc, 'setGravity', None)):
            try:
                cc.setGravity(st['orig_gravity'])
            except Exception as exc:
                st['error'] = 'restore gravity: %s' % exc
        if st['was_active'] and hasattr(cc, 'verticalVelocity'):
            try:
                cc.verticalVelocity = 0.0
            except Exception:
                pass
    st['orig_gravity'] = None
    st['was_active'] = False
    st['anchor'] = None


def _pb_fly_diag(enabled, speed, vert):
    st = _PB_FLY_STATE
    now = time.time()
    if now - st['last_diag'] < 1.0:
        return
    st['last_diag'] = now
    try:
        owner = st.get('owner')
        p_attrs = []
        go_attrs = []
        if owner is not None and st['cc'] is None:
            try:
                p_attrs = [n for n in dir(owner) if not n.startswith('__')][:60]
            except Exception:
                pass
            go = getattr(owner, 'gameObject', None)
            if go is not None:
                try:
                    go_attrs = [n for n in dir(go) if not n.startswith('__')][:60]
                except Exception:
                    pass
        data = dict(
            timestamp=now,
            fly_enabled=enabled,
            fly_speed=speed,
            fly_vertical=vert,
            controller_path=st['path'],
            controller_found=st['cc'] is not None,
            position_writes=st['writes'],
            error=st['error'],
        )
        data.update(revision='training-probe-3', player_type=type(owner).__name__,
                    ticks=st.get('ticks', 0), velocity=st.get('velocity'),
                    before=st.get('before'), requested=st.get('requested'),
                    readback=st.get('readback'), lookup_trace=st.get('lookup_trace', []),
                    player_attrs=p_attrs, go_attrs=go_attrs,
                    config_status=st.get('config_status', 'unknown'))
        with open(os.path.join(_POSEIDON_DIR, 'fly-state.json'), 'w') as f:
            json.dump(data, f)
    except Exception:
        pass


def _pb_fly_fast_resolve(player, path):
    if not path or not path.startswith('player.'):
        return None
    cur = player
    for part in path.split('.')[1:]:
        if cur is None:
            return None
        if isinstance(cur, dict):
            cur = cur.get(part)
        elif isinstance(cur, (list, tuple)):
            try:
                cur = cur[int(part)]
            except Exception:
                return None
        else:
            cur = getattr(cur, part, None)
    try:
        if cur is not None and callable(getattr(cur, 'getWalkDirection', None)) and hasattr(cur, 'position'):
            return cur
    except Exception:
        pass
    return None


def _pb_fly_tick():
    st = _PB_FLY_STATE
    st['ticks'] = st.get('ticks', 0) + 1
    enabled, speed, vert = _pb_fly_read_cfg()
    now = time.time()
    previous = st['last_tick']
    st['last_tick'] = now
    dt = min(0.1, max(0.0, now - previous)) if previous is not None else 0.0
    try:
        player = BigWorld.player()
        if not enabled:
            if st['was_active'] or st['orig_gravity'] is not None or st['anchor'] is not None:
                _pb_fly_restore()
            if player is not st['owner']:
                st.update(owner=player, cc=None, path='', last_lookup=0.0)
            st['error'] = ''
            return
        if player is None:
            if st['owner'] is not None or st['cc'] is not None:
                _pb_fly_restore()
                st.update(owner=None, cc=None, path='', last_lookup=0.0)
            st['error'] = 'BigWorld.player() is None'
            return
        cc = None
        if player is st['owner'] and st['cc'] is not None:
            cc = _pb_fly_fast_resolve(player, st['path'])
        if cc is None:
            if player is not st['owner'] or st['cc'] is not None or (now - st.get('last_lookup', 0.0)) >= 2.0:
                st['last_lookup'] = now
                cc = _pb_fly_get_char_ctrl(player)
        if player is not st['owner'] or cc is not st['cc']:
            _pb_fly_restore()
            st.update(owner=player, cc=cc, path=st['path'] if cc is not None else '')
            dt = 0.0
        st['error'] = ''
        if cc is None:
            st['error'] = 'local Character with position/getWalkDirection unavailable'
            return

        if st['orig_gravity'] is None and callable(getattr(cc, 'getGravity', None)) and callable(getattr(cc, 'setGravity', None)):
            try:
                st['orig_gravity'] = float(cc.getGravity())
                cc.setGravity(0.0)
            except Exception:
                pass

        position = cc.position
        px, py, pz = _pb_fly_xyz(position)
        if st['anchor'] is None:
            st['anchor'] = (px, py, pz)
        ax, ay, az = st['anchor']

        vx, vy, vz = _pb_fly_xyz(cc.getWalkDirection())
        st['velocity'] = (vx, vy, vz)
        horiz = math.hypot(vx, vz)
        step = speed * dt if dt > 0.0 else 0.0
        dx = (vx / horiz) * step if (horiz > 1e-3 and step > 0.0) else 0.0
        dz = (vz / horiz) * step if (horiz > 1e-3 and step > 0.0) else 0.0
        dy = vert * step if (abs(vert) > 1e-3 and step > 0.0) else 0.0
        target = (ax + dx, ay + dy, az + dz)

        position.x, position.y, position.z = target
        st['before'] = (px, py, pz)
        st['requested'] = target
        cc.position = position
        st['readback'] = _pb_fly_xyz(cc.position)
        st['anchor'] = target
        st['was_active'] = True
        if hasattr(cc, 'verticalVelocity'):
            try:
                cc.verticalVelocity = 0.0
            except Exception:
                pass
        st['writes'] += 1
    except Exception as exc:
        st['error'] = '%s: %s' % (type(exc).__name__, exc)
        _pb_fly_restore()
    finally:
        _pb_fly_diag(enabled, speed, vert)


def _pb_fly_install():
    st = _PB_FLY_STATE
    st['generation'] += 1
    generation = st['generation']

    def loop():
        if generation != st['generation']:
            return
        _pb_fly_tick()
        try:
            BigWorld.callback(1.0 / 60.0, loop)
        except Exception:
            pass

    try:
        BigWorld.callback(1.0 / 60.0, loop)
    except Exception as exc:
        st['error'] = 'fly scheduler unavailable: %s' % exc
        _pb_fly_diag(False, 12.0, 0.0)


_pb_fly_install()
)POSEIDON_FLY"
