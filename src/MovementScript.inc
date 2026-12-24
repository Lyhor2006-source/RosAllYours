R"POSEIDON_MOVE(
# -*- coding: utf-8 -*-
import BigWorld
import gc
import os
import time

_PB_MOVE_STATE = globals().setdefault('_PB_MOVE_STATE', {
    'speed_scale': 1.0,
    'wall_walk': False,
    'orig_speed_rate': None,
    'speed_rate_applied': False,
    'orig_speeds': {},
    'orig_filters': {},
    'orig_groups': {},
    'orig_gravities': {},
    'orig_col': {},
    'cached_cc': None,
    'last_gc_scan': 0.0,
    'last_walk_vec': None,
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
        if spd <= 0.0 or spd > 100.0:
            spd = 1.0
        wall = float(vals[80]) >= 0.5
        return (spd, wall)
    except Exception:
        return None


def _pb_move_is_character(obj):
    if obj is None:
        return False
    try:
        if type(obj).__name__ == 'Character':
            return True
    except Exception:
        pass
    return (
        hasattr(obj, 'setWalkDirection') and
        (hasattr(obj, 'filter') or hasattr(obj, 'groundGroup'))
    )


def _pb_move_pos_tuple(obj):
    if obj is None:
        return None
    for attr in ('position', 'world_position'):
        p = getattr(obj, attr, None)
        if p is not None:
            try:
                return (float(p.x), float(p.y), float(p.z))
            except Exception:
                try:
                    return (float(p[0]), float(p[1]), float(p[2]))
                except Exception:
                    pass
    go = getattr(obj, 'gameObject', None)
    tr = getattr(go, 'transform', None) if go is not None else None
    if tr is not None:
        return _pb_move_pos_tuple(tr)
    return None


def _pb_move_get_char_ctrl(player):
    st = _PB_MOVE_STATE
    for attr in ('char_ctrl', 'character_controller', '_char_ctrl',
                 'charCtrl', '_charCtrl', 'character', '_character',
                 'cc', 'physics', 'phys', 'motor', '_motor',
                 'controller', '_controller'):
        obj = getattr(player, attr, None)
        if _pb_move_is_character(obj):
            st['cached_cc'] = obj
            return obj

    # Bounded BFS (depth <= 3) over player and gameObject attributes
    queue = [(player, 0)]
    visited = {id(player)}
    while queue and len(visited) < 64:
        cur, depth = queue.pop(0)
        if depth >= 3:
            continue
        try:
            items = list(vars(cur).values())
        except Exception:
            continue
        for obj in items:
            if _pb_move_is_character(obj):
                st['cached_cc'] = obj
                return obj
            if obj is not None and id(obj) not in visited and not isinstance(obj, (int, float, str, bytes, bool)):
                visited.add(id(obj))
                queue.append((obj, depth + 1))

    # Reuse cached Character if still alive/valid
    cached = st.get('cached_cc')
    if cached is not None:
        try:
            _ = cached.filter
            return cached
        except Exception:
            st['cached_cc'] = None

    # Rate-limited gc scan for C extension Character closest to player
    now = time.time()
    if now - st.get('last_gc_scan', 0.0) >= 1.0:
        st['last_gc_scan'] = now
        ppos = _pb_move_pos_tuple(player)
        best = None
        best_d2 = None
        try:
            for obj in gc.get_objects():
                if not _pb_move_is_character(obj):
                    continue
                if ppos is None:
                    best = obj
                    break
                cpos = _pb_move_pos_tuple(obj)
                if cpos is None:
                    if best is None:
                        best = obj
                    continue
                dx = cpos[0] - ppos[0]
                dy = cpos[1] - ppos[1]
                dz = cpos[2] - ppos[2]
                d2 = dx * dx + dy * dy + dz * dz
                if best_d2 is None or d2 < best_d2:
                    best_d2 = d2
                    best = obj
        except Exception:
            pass
        if best is not None:
            st['cached_cc'] = best
            return best

    # Legacy fallback if a custom wrapper lacks Character properties
    for attr in ('char_ctrl', 'character_controller', '_char_ctrl', 'cc', 'physics'):
        obj = getattr(player, attr, None)
        if obj is not None:
            return obj
    return None


def _pb_move_apply_speed(player, scale):
    st = _PB_MOVE_STATE
    active = scale > 1.01

    # Primary: NeoX native global speed rate (game3d.set_global_speed_rate)
    used_native_rate = False
    try:
        import game3d
        if hasattr(game3d, 'set_global_speed_rate'):
            if active:
                if st['orig_speed_rate'] is None:
                    try:
                        st['orig_speed_rate'] = float(game3d.get_global_speed_rate())
                    except Exception:
                        st['orig_speed_rate'] = 1.0
                try:
                    cur_rate = float(game3d.get_global_speed_rate())
                except Exception:
                    cur_rate = -1.0
                if abs(cur_rate - scale) > 1e-3:
                    game3d.set_global_speed_rate(float(scale))
                st['speed_rate_applied'] = True
                used_native_rate = True
            elif st.get('speed_rate_applied'):
                orig_rate = st['orig_speed_rate'] if st['orig_speed_rate'] is not None else 1.0
                game3d.set_global_speed_rate(float(orig_rate))
                st['speed_rate_applied'] = False
                st['orig_speed_rate'] = None
                used_native_rate = True
            else:
                used_native_rate = True
    except Exception:
        pass

    if used_native_rate:
        return

    # Fallback: scale player speed attributes and Character.getWalkDirection/setWalkDirection
    orig = st['orig_speeds']
    for attr in ('speed_scale', 'move_speed_scale', 'run_speed_scale',
                 'move_speed', 'run_speed', 'max_speed', 'speed'):
        try:
            val = getattr(player, attr, None)
            if isinstance(val, (int, float)):
                if attr not in orig:
                    orig[attr] = float(val)
                target = orig[attr] * scale if active else orig[attr]
                if abs(float(val) - target) > 1e-3:
                    setattr(player, attr, target)
        except Exception:
            pass

    cc = _pb_move_get_char_ctrl(player)
    if cc is not None and hasattr(cc, 'getWalkDirection') and hasattr(cc, 'setWalkDirection'):
        if not active:
            st['last_walk_vec'] = None
            return
        try:
            cur = cc.getWalkDirection()
            if cur is None:
                return
            cx, cy, cz = float(cur.x), float(cur.y), float(cur.z)
            if cx * cx + cz * cz < 1e-6:
                st['last_walk_vec'] = None
                return
            last = st.get('last_walk_vec')
            if last is not None:
                if abs(cx - last[0]) < 1e-2 and abs(cz - last[2]) < 1e-2:
                    return
            scaled = cur * scale
            try:
                scaled.y = cy
            except Exception:
                pass
            cc.setWalkDirection(scaled)
            st['last_walk_vec'] = (float(scaled.x), float(scaled.y), float(scaled.z))
        except Exception:
            pass


def _pb_move_get_terrain_height(x, z):
    try:
        import world
        scene = world.get_active_scene()
        if scene is None:
            return None
        for obj in (scene, getattr(scene, 'landscape', None)):
            if obj is not None and hasattr(obj, 'get_height'):
                try:
                    h = obj.get_height(x, z)
                    if isinstance(h, (int, float)):
                        return float(h)
                except Exception:
                    pass
    except Exception:
        pass
    return None


def _pb_move_apply_wall(player, enabled):
    st = _PB_MOVE_STATE
    cc = _pb_move_get_char_ctrl(player)
    if cc is None:
        return

    # Primary: Full Wall Hack via PhysX Character.filter=0, group=0, gravity=0
    # Walks through walls, buildings, objects, vehicles, props, and water without falling through map.
    if hasattr(cc, 'filter'):
        try:
            key = id(cc)
            cur_filter = int(cc.filter)
            if key not in st['orig_filters']:
                st['orig_filters'][key] = (cc, cur_filter)
            orig_filter = st['orig_filters'][key][1]

            if hasattr(cc, 'group'):
                cur_group = int(cc.group)
                if key not in st['orig_groups']:
                    st['orig_groups'][key] = (cc, cur_group)
            if hasattr(cc, 'getGravity') and hasattr(cc, 'setGravity'):
                if key not in st['orig_gravities']:
                    try:
                        st['orig_gravities'][key] = (cc, float(cc.getGravity()))
                    except Exception:
                        pass

            if enabled:
                if cur_filter != 0:
                    cc.filter = 0
                if hasattr(cc, 'group') and int(cc.group) != 0:
                    cc.group = 0
                if hasattr(cc, 'setGravity'):
                    try:
                        cc.setGravity(0.0)
                    except Exception:
                        pass
                if hasattr(cc, 'verticalVelocity'):
                    try:
                        cc.verticalVelocity = 0.0
                    except Exception:
                        pass
                # Keep player above terrain slopes while letting them walk across water/buildings
                cpos = getattr(cc, 'position', None)
                if cpos is not None:
                    try:
                        px, py, pz = float(cpos.x), float(cpos.y), float(cpos.z)
                        gy = _pb_move_get_terrain_height(px, pz)
                        if gy is not None and py < gy:
                            try:
                                cpos.y = gy
                                cc.position = cpos
                            except Exception:
                                pass
                    except Exception:
                        pass
                for wattr in ('isInWater', 'inWater', 'is_in_water'):
                    try:
                        if getattr(player, wattr, False) is True:
                            setattr(player, wattr, False)
                    except Exception:
                        pass
            else:
                if cur_filter != orig_filter:
                    cc.filter = orig_filter
                st['orig_filters'].pop(key, None)
                if key in st['orig_groups']:
                    saved_cc, orig_group = st['orig_groups'].pop(key)
                    try:
                        if int(saved_cc.group) != orig_group:
                            saved_cc.group = orig_group
                    except Exception:
                        pass
                if key in st['orig_gravities']:
                    saved_cc, orig_grav = st['orig_gravities'].pop(key)
                    try:
                        saved_cc.setGravity(orig_grav)
                    except Exception:
                        pass
            return
        except Exception:
            pass

    # Legacy fallback for custom collision_mask / enable_collision wrappers
    orig = st['orig_col']
    for attr in ('collision_mask', 'mask', 'filter_mask'):
        try:
            if hasattr(cc, attr):
                cur = getattr(cc, attr)
                if isinstance(cur, int):
                    if attr not in orig:
                        orig[attr] = cur
                    target = 0 if enabled else orig[attr]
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
            if not (spd > 1.01) and _PB_MOVE_STATE.get('speed_rate_applied'):
                _pb_move_apply_speed(None, 1.0)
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
        _PB_MOVE_STATE['timer_id'] = Timer.addRepeatTimer(0.05, _pb_move_tick)
        return
    except Exception:
        pass
    try:
        def _bw_loop():
            _pb_move_tick()
            try:
                BigWorld.callback(0.05, _bw_loop)
            except Exception:
                pass
        BigWorld.callback(0.05, _bw_loop)
    except Exception:
        pass


_pb_move_install()
)POSEIDON_MOVE"
