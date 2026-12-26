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
            return (False, 12.0, 0.0, 25.0, False)
        age = time.time() - float(vals[42])
        if not (0.0 <= age <= 5.0):
            st['config_status'] = 'short-or-stale'
            return (False, 12.0, 0.0, 25.0, False)
        wall_on = float(vals[80]) >= 0.5
        enabled = float(vals[82]) >= 0.5
        speed = float(vals[83])
        if math.isnan(speed) or math.isinf(speed) or speed <= 0.0:
            speed = 12.0
        vert = float(vals[84]) if len(vals) >= 85 else 0.0
        if math.isnan(vert) or math.isinf(vert):
            vert = 0.0
        vspeed = float(vals[85]) if len(vals) >= 86 else 25.0
        if math.isnan(vspeed) or math.isinf(vspeed) or vspeed <= 0.0:
            vspeed = 25.0
        st['config_status'] = 'fresh'
        return (enabled, max(1.0, min(100.0, speed)), max(-1.0, min(1.0, vert)), max(1.0, min(150.0, vspeed)), wall_on)
    except Exception as exc:
        st['config_status'] = 'read-error: %s' % exc
        return (False, 12.0, 0.0, 25.0, False)


_PB_FLY_SKIP_SUBSTRS = (
    'package', 'credit', 'currency', 'task', 'guide', 'layout', 'deviceinfo',
    'legion', 'mission', 'costume', 'repertory', 'temporary', 'touched',
    'achievement', 'mail', 'friend', 'chat', 'shop', 'mall', 'rank', 'season',
    'badge', 'title', 'emote', 'avatar_info', 'voice', 'audio',
)


def _pb_fly_is_junk(name, obj):
    tname = type(obj).__name__.lower()
    if tname in ('int', 'long', 'float', 'str', 'unicode', 'bytes', 'bool', 'nonetype'):
        return True
    if 'package' in tname or 'arraydatainstance' in tname:
        return True
    lname = name.lower()
    return any(s in lname for s in _PB_FLY_SKIP_SUBSTRS)


def _pb_fly_get_char_ctrl(player):
    st = _PB_FLY_STATE
    st['lookup_trace'] = []
    priority = []
    normal = []
    go = getattr(player, 'gameObject', None)
    if go is not None:
        priority.append((go, 'player.gameObject', 1))
    normal.append((player, 'player', 0))
    visited = set()
    while (priority or normal) and len(visited) < 256:
        obj, path, depth = priority.pop(0) if priority else normal.pop(0)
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
        if depth >= 7:
            continue
        children = []
        if isinstance(obj, dict):
            children = [(str(key), value) for key, value in list(obj.items())[:64]]
        elif isinstance(obj, (list, tuple, set)):
            children = [(str(index), value) for index, value in enumerate(list(obj)[:64])]
        else:
            names = [
                '____components__', '____componentMap__', '____singletonComponents__',
                'transform', 'entityBehaviour', 'collider',
                '____provider__', '____character__', '____collider__', '____cc__',
                '_cc', '_charCtrl', 'charCtrl', '_char_ctrl', 'char_ctrl',
                'cc', 'character', '_character', 'characterController', '_characterController',
                'motor', '_motor', 'physics', '_physics', 'phys', '_phys',
                'controller', '_controller', '_char', '_provider', 'provider',
                '_characterObject', 'characterObject', 'gameObject',
                'components', 'componentList', 'comp_list',
            ]
            try:
                for name in dir(obj):
                    if name.startswith('__') and not name.startswith('____'):
                        continue
                    low = name.lower()
                    if any(tag in low for tag in (
                        'phys', 'char', 'motor', 'move', 'component', 'controller',
                        'gameobject', 'transform', 'collider', 'provider', 'body',
                        'rigid', 'ctrl', 'cc', 'behav', 'walk',
                    )):
                        names.append(name)
            except Exception:
                pass
            if path != 'player':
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
            seen_names = set()
            for name in names[:256]:
                if name in seen_names or name in ('entities', 'space', 'target', 'parent', 'entity'):
                    continue
                seen_names.add(name)
                try:
                    val = getattr(obj, name, None)
                except Exception:
                    continue
                if val is None or callable(val):
                    continue
                if _pb_fly_is_junk(name, val):
                    continue
                children.append((name, val))
        if len(st['lookup_trace']) < 32:
            st['lookup_trace'].append(dict(path=path, type=type(obj).__name__,
                members=[name for name, _ in children][:48]))
        is_high = ('gameObject' in path or 'component' in path.lower() or
                   'transform' in path.lower() or 'char' in path.lower() or
                   'cc' in path.lower() or 'behav' in path.lower())
        target_q = priority if is_high else normal
        for name, child in children:
            if child is None or callable(child) or _pb_fly_is_junk(name, child):
                continue
            if len(priority) + len(normal) < 384:
                target_q.append((child, path + '.' + name, depth + 1))
    st['path'] = ''
    return None

def _pb_fly_restore():
    st = _PB_FLY_STATE
    cc = st['cc']
    if cc is not None:
        saved_col = st.setdefault('saved_col', {})
        for name, val in list(saved_col.items()):
            try:
                setattr(cc, name, val)
            except Exception:
                pass
            saved_col.pop(name, None)
        if (st['was_active'] or st['orig_gravity'] is not None) and callable(getattr(cc, 'setGravity', None)):
            try:
                restore_g = st['orig_gravity'] if (st['orig_gravity'] is not None and st['orig_gravity'] > 0.1) else 20.0
                cc.setGravity(restore_g)
            except Exception as exc:
                st['error'] = 'restore gravity: %s' % exc
        if st['was_active'] and hasattr(cc, 'verticalVelocity'):
            try:
                # Give a small downward velocity so PhysX immediately resumes falling to ground
                cc.verticalVelocity = -2.0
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
        data.update(revision='training-probe-4', player_type=type(owner).__name__,
                    ticks=st.get('ticks', 0), velocity=st.get('velocity'),
                    before=st.get('before'), requested=st.get('requested'),
                    readback=st.get('readback'),
                    lookup_trace=st.get('lookup_trace', []) if st['cc'] is None else [],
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


def _pb_fly_wall_clamp(px, py, pz, dx, dz, exclude_group=0):
    dist = math.hypot(dx, dz)
    if dist <= 0.45:
        return (dx, dz)
    try:
        import math3d
        sc = None
        try:
            import world
            scene = world.get_active_scene()
            sc = getattr(scene, 'scene_col', None) if scene is not None else None
        except Exception:
            pass
        if sc is None:
            try:
                import scene_col as sc
            except Exception:
                return (dx, dz)
        hit_fn = getattr(sc, 'hit_by_ray', None)
        if not callable(hit_fn):
            return (dx, dz)
        ux, uz = dx / dist, dz / dist
        sv = math3d.vector(px + ux * 0.45, py, pz + uz * 0.45)
        ev = math3d.vector(px + dx, py, pz + dz)
        try:
            res = hit_fn(sv, ev, 0, int(exclude_group), 0) if exclude_group else hit_fn(sv, ev)
        except TypeError:
            res = hit_fn(sv, ev)
        if res and res[0] and res[1] is not None:
            hpt = _pb_fly_xyz(res[1])
            hnrm = _pb_fly_xyz(res[2]) if (len(res) > 2 and res[2] is not None) else (0.0, 0.0, 0.0)
            frac = float(res[3]) if (len(res) > 3 and res[3] is not None) else 1.0
            if frac >= 0.02 and hnrm[1] < 0.55:
                hx_dist = math.hypot(hpt[0] - px, hpt[2] - pz)
                safe = max(0.0, hx_dist - 0.45)
                return (ux * safe, uz * safe)
    except Exception:
        pass
    return (dx, dz)


def _pb_fly_restore_col(cc, st):
    saved_col = st.setdefault('saved_col', {})
    for name, val in list(saved_col.items()):
        try:
            setattr(cc, name, val)
        except Exception:
            pass
        saved_col.pop(name, None)


def _pb_fly_tick():
    st = _PB_FLY_STATE
    st['ticks'] = st.get('ticks', 0) + 1
    enabled, speed, vert, vspeed, wall_on = _pb_fly_read_cfg()
    now = time.time()
    previous = st['last_tick']
    st['last_tick'] = now
    dt = min(0.1, max(0.0, now - previous)) if previous is not None else 0.0
    try:
        player = BigWorld.player()
        if not enabled:
            if st['was_active'] or st['orig_gravity'] is not None or st['anchor'] is not None or st.get('saved_col'):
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
                cur_g = float(cc.getGravity())
                st['orig_gravity'] = cur_g if cur_g > 0.1 else 20.0
                cc.setGravity(0.0)
            except Exception:
                pass

        # Only clear cc.filter while actively ascending/descending (Up/Down pressed)
        # so Down goes underground and Up returns through floors/terrain. When hovering
        # or moving horizontally with Wall Hack OFF, keep collision solid so Fly does
        # not walk through walls or objects unless Wall Hack is enabled.
        saved_col = st.setdefault('saved_col', {})
        if abs(vert) > 1e-3:
            if hasattr(cc, 'filter'):
                try:
                    if 'filter' not in saved_col:
                        saved_col['filter'] = getattr(cc, 'filter')
                    if getattr(cc, 'filter') != 0:
                        setattr(cc, 'filter', 0)
                except Exception:
                    pass
            if hasattr(cc, 'group'):
                try:
                    cur_grp = getattr(cc, 'group')
                    if cur_grp == 0:
                        if 'group' not in saved_col:
                            saved_col['group'] = cur_grp
                        setattr(cc, 'group', 1)
                except Exception:
                    pass
        elif not wall_on and saved_col:
            _pb_fly_restore_col(cc, st)

        position = cc.position
        px, py, pz = _pb_fly_xyz(position)
        if st['anchor'] is None:
            st['anchor'] = py
        ay = st['anchor']

        vx, vy, vz = _pb_fly_xyz(cc.getWalkDirection())
        st['velocity'] = (vx, vy, vz)
        horiz = math.hypot(vx, vz)
        # Never pin X/Z to a stale anchor: preserve live horizontal motion from the game
        # and only add excess horizontal boost when Fly Speed exceeds current walk speed.
        extra = max(0.0, speed - horiz) * dt if (horiz > 1e-3 and dt > 0.0) else 0.0
        dx = (vx / horiz) * extra if extra > 0.0 else 0.0
        dz = (vz / horiz) * extra if extra > 0.0 else 0.0
        if not wall_on and extra > 0.45:
            excl = saved_col.get('group', getattr(cc, 'group', 0))
            dx, dz = _pb_fly_wall_clamp(px, py, pz, dx, dz, exclude_group=excl)
        dy = vert * vspeed * dt if (abs(vert) > 1e-3 and dt > 0.0) else 0.0
        target = (px + dx, ay + dy, pz + dz)

        position.x, position.y, position.z = target
        st['before'] = (px, py, pz)
        st['requested'] = target
        cc.position = position
        st['readback'] = _pb_fly_xyz(cc.position)
        st['anchor'] = target[1]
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
