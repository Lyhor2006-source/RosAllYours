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
    'gameObject', 'transform', 'collider', 'components', 'componentList', 'comp_list',
    '_phys', '_char', 'char_ctrl', 'character_controller',
    '_char_ctrl', 'charCtrl', '_charCtrl', 'character', '_character',
    'cc', 'physics', 'phys', 'motor', '_motor', 'controller', '_controller',
    '_provider', 'provider', '_characterObject', 'characterObject',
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
    st = _PB_MOVE_STATE
    st['config_status'] = 'reading'
    try:
        with open(os.path.join(_POSEIDON_DIR, 'aim_cfg.txt')) as f:
            vals = f.read().split()
        if len(vals) < 81:
            st['config_status'] = 'short-or-stale'
            return (1.0, False, False, 0.0)
        age = time.time() - float(vals[42])
        if not (0.0 <= age <= 5.0):
            st['config_status'] = 'short-or-stale'
            return (1.0, False, False, 0.0)
        speed = float(vals[79])
        if math.isnan(speed) or math.isinf(speed) or speed <= 0:
            speed = 1.0
        fly_on = len(vals) >= 83 and float(vals[82]) >= 0.5
        fly_vert = float(vals[84]) if len(vals) >= 85 else 0.0
        if math.isnan(fly_vert) or math.isinf(fly_vert):
            fly_vert = 0.0
        st['config_status'] = 'fresh'
        return (max(1.0, min(100.0, speed)), float(vals[80]) >= 0.5, fly_on, fly_vert)
    except Exception as exc:
        st['config_status'] = 'read-error: %s' % exc
        return (1.0, False, False, 0.0)


_PB_MOVE_SKIP_SUBSTRS = (
    'package', 'credit', 'currency', 'task', 'guide', 'layout', 'deviceinfo',
    'legion', 'mission', 'costume', 'repertory', 'temporary', 'touched',
    'achievement', 'mail', 'friend', 'chat', 'shop', 'mall', 'rank', 'season',
    'badge', 'title', 'emote', 'avatar_info', 'voice', 'audio',
)


def _pb_move_is_junk(name, obj):
    tname = type(obj).__name__.lower()
    if tname in ('int', 'long', 'float', 'str', 'unicode', 'bytes', 'bool', 'nonetype'):
        return True
    if 'package' in tname or 'arraydatainstance' in tname:
        return True
    lname = name.lower()
    return any(s in lname for s in _PB_MOVE_SKIP_SUBSTRS)


def _pb_move_get_char_ctrl(player):
    # Priority search rooted at local player: inspect gameObject & its Cython
    # component containers (____components__, ____componentMap__, transform,
    # entityBehaviour, collider) before scanning player's own movement attrs,
    # skipping inventory/quest/task dicts that otherwise exhaust the budget.
    st = _PB_MOVE_STATE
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
                if _pb_move_is_junk(name, val):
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
            if child is None or callable(child) or _pb_move_is_junk(name, child):
                continue
            if len(priority) + len(normal) < 384:
                target_q.append((child, path + '.' + name, depth + 1))
    st['path'] = ''
    return None

def _pb_move_ray(sx, sy, sz, ex, ey, ez, exclude_group=0):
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
                return None
        hit_fn = getattr(sc, 'hit_by_ray', None)
        if not callable(hit_fn):
            return None
        start_v = math3d.vector(sx, sy, sz)
        end_v = math3d.vector(ex, ey, ez)
        try:
            if exclude_group:
                res = hit_fn(start_v, end_v, 0, int(exclude_group), 0)
            else:
                res = hit_fn(start_v, end_v)
        except TypeError:
            res = hit_fn(start_v, end_v)
        if res and res[0] and res[1] is not None:
            pt = _pb_move_xyz(res[1])
            nrm = _pb_move_xyz(res[2]) if (len(res) > 2 and res[2] is not None) else (0.0, 1.0, 0.0)
            frac = float(res[3]) if (len(res) > 3 and res[3] is not None) else 1.0
            if frac < 0.02:
                return None
            return (pt, nrm, frac)
    except Exception:
        pass
    return None


def _pb_move_ground_y(tx, ref_y, tz, up_range=0.65, down_range=3.0, exclude_group=0):
    hit = _pb_move_ray(tx, ref_y + up_range, tz, tx, ref_y - down_range, tz, exclude_group=exclude_group)
    if hit is not None:
        pt, nrm, _ = hit
        if nrm[1] >= 0.65:
            return pt[1]
    return None


def _pb_move_pos_int(val):
    if val is None or isinstance(val, bool):
        return 0
    try:
        iv = int(val)
        return iv if iv > 0 else 0
    except Exception:
        return 0


_PB_WALL_CLEAR_NAMES = (
    'GROUP_STATIC', 'GROUP_SCENE', 'GROUP_VOID_STATIC',
    'GROUP_VEHICLE', 'GROUP_BOAT', 'GROUP_BLAST_MODEL', 'GROUP_BLAST_DEBRIS',
    'GROUP_WOOD', 'GROUP_METAL', 'GROUP_GLASS', 'GROUP_PLASTIC', 'GROUP_CARDBOARD',
)

_PB_DIAG_GROUP_NAMES = (
    'GROUP_TERRAIN', 'GROUP_STATIC', 'GROUP_SCENE', 'GROUP_VOID_STATIC',
    'GROUP_DIRT', 'GROUP_GRASS', 'GROUP_SAND', 'GROUP_SNOW', 'GROUP_WATER',
    'GROUP_VEHICLE', 'GROUP_WOOD', 'GROUP_METAL', 'GROUP_GLASS', 'GROUP_AVATAR',
    'GROUP_CHARACTER', 'GROUP_AIR', 'GROUP_MATERIAL',
)


def _pb_move_physics_groups():
    st = _PB_MOVE_STATE
    cached = st.get('physics_groups')
    if cached:
        return cached
    found = {}
    try:
        import sys
        for mod in list(sys.modules.values()):
            if mod is None:
                continue
            for holder in (getattr(mod, 'PhysicsMask', None), mod):
                if holder is None:
                    continue
                if _pb_move_pos_int(getattr(holder, 'GROUP_TERRAIN', None)):
                    for name in set(_PB_WALL_CLEAR_NAMES) | set(_PB_DIAG_GROUP_NAMES):
                        iv = _pb_move_pos_int(getattr(holder, name, None))
                        if iv:
                            found[name] = iv
                    if found:
                        st['physics_groups'] = found
                        return found
    except Exception:
        pass
    return found


def _pb_move_wall_filter(cc, orig_filter):
    groups = _pb_move_physics_groups()
    terrain = groups.get('GROUP_TERRAIN', 0)
    if not terrain:
        terrain = _pb_move_pos_int(getattr(cc, 'groundGroup', 0))
    return terrain


_PB_POSE_HOOK_METHODS = (
    'changePose', 'onChangePose', 'checkStand', 'checkPoseState', 'checkBreakPose',
)
_PB_LOCK_SUPPRESS_METHODS = ('onEnterLockArea',)


def _pb_move_pose_filter(player):
    st = _PB_MOVE_STATE
    cc = st.get('cc')
    if player is not st.get('owner') or cc is None or 'filter' not in st['saved']:
        return None
    # A queued stance callback can run before the next movement tick notices
    # deactivation, stale config, player replacement, or vertical flight.
    _, wall, fly_on, fly_vert = _pb_move_read_cfg()
    if not wall or (fly_on and abs(fly_vert) > 1e-3) or BigWorld.player() is not player:
        return None
    mask = _pb_move_wall_filter(cc, st['saved']['filter'])
    if cc.filter != mask:
        cc.filter = mask
    return cc, mask


def _pb_move_remove_pose_hooks():
    st = _PB_MOVE_STATE
    for (cls, name), orig in list(st.get('pose_hooks', {}).items()):
        current = getattr(cls, '__dict__', {}).get(name)
        if getattr(current, '_pb_move_pose_wrapped', False):
            setattr(cls, name, orig)
    st['pose_hooks'] = {}
    st.pop('pose_grace_until', None)


def _pb_move_pose_snapshot(player):
    result = {}
    for name in ('pose', 'clientPose', 'inSquating', 'standCheckCor', 'coldWeaponLocked'):
        try:
            result[name] = repr(getattr(player, name, None))[:120]
        except Exception as exc:
            result[name] = '<%s>' % type(exc).__name__
    return result


def _pb_move_pose_code(fn):
    fn = getattr(fn, 'im_func', getattr(fn, '__func__', fn))
    return getattr(fn, 'func_code', getattr(fn, '__code__', None))


def _pb_move_pose_describe(code):
    # Preserve the interpreter version and raw bytecode too: the game's Python 2
    # instruction format must not be decoded as the host Python's bytecode.
    import binascii
    import sys
    row = dict(name=code.co_name, filename=code.co_filename,
               line=code.co_firstlineno, argcount=code.co_argcount,
               names=list(code.co_names)[:160], varnames=list(code.co_varnames)[:80],
               constants=[repr(v)[:240] for v in code.co_consts[:100]],
               bytecode=binascii.hexlify(code.co_code[:8192]).decode('ascii'),
               python=sys.version, truncated=len(code.co_code) > 8192)
    return row


def _pb_move_pose_trace_begin(player, fn, name, args):
    st = _PB_MOVE_STATE
    if st.get('pose_trace_active') or name not in ('changePose', 'checkStand'):
        return None
    # Capture a bounded sample rather than profiling every frame indefinitely.
    _, wall, _, _ = _pb_move_read_cfg()
    bucket = '%s:%s' % ('on' if wall else 'off', name)
    counts = st.setdefault('pose_trace_counts', {})
    if counts.get(bucket, 0) >= 24:
        return None
    import sys
    root_code = _pb_move_pose_code(fn)
    if root_code is None:
        st['pose_trace_status'] = 'native callable: no Python code object'
        return None
    if sys.getprofile() is not None:
        st['pose_trace_status'] = 'existing profiler preserved'
        return None
    request = dict(method=name, args=repr(args)[:160], wall_enabled=wall,
                   cc_filter=getattr(st.get('cc'), 'filter', None),
                   before=_pb_move_pose_snapshot(player), events=[], truncated=False)
    codes = st.setdefault('pose_code', {})
    inside = [False]
    diagnostic_file = _pb_move_pose_code(_pb_move_pose_trace_begin).co_filename
    def record(frame, event, value):
        try:
            code = frame.f_code
            if event == 'call' and code is root_code:
                inside[0] = True
            if not inside[0] or code.co_filename == diagnostic_file:
                return
            if len(request['events']) >= 160:
                request['truncated'] = True
                return
            if event in ('call', 'return'):
                key = '%s:%s:%s' % (code.co_filename, code.co_firstlineno, code.co_name)
                if key not in codes and len(codes) < 32:
                    codes[key] = _pb_move_pose_describe(code)
                row = dict(event=event, code=key, line=frame.f_lineno)
                if event == 'call':
                    # Only record primitive arguments, never traverse game objects.
                    local = frame.f_locals
                    row['args'] = dict((k, repr(local[k])[:160])
                        for k in code.co_varnames[:code.co_argcount]
                        if k in local and (local[k] is None or
                           isinstance(local[k], (bool, int, float, type(''), type(u'')))))
                else:
                    row['result'] = repr(value)[:160]
                    row['locals'] = dict((k, repr(v)[:160])
                        for k, v in frame.f_locals.items()
                        if not k.startswith('_') and (v is None or
                           isinstance(v, (bool, int, float, type(''), type(u'')))))
                request['events'].append(row)
            if event == 'return' and code is root_code:
                inside[0] = False
        except Exception as exc:
            st['pose_trace_status'] = 'capture error: %s' % type(exc).__name__
    try:
        sys.setprofile(record)
    except Exception as exc:
        st['pose_trace_status'] = 'profiler unavailable: %s' % type(exc).__name__
        return None
    st['pose_trace_active'] = True
    st['pose_trace_count'] = st.get('pose_trace_count', 0) + 1
    counts[bucket] = counts.get(bucket, 0) + 1
    st['pose_trace_status'] = 'captured'
    return request, record


def _pb_move_pose_trace_end(player, token):
    if token is None:
        return
    import sys
    st = _PB_MOVE_STATE
    request, profiler = token
    try:
        if sys.getprofile() is profiler:
            sys.setprofile(None)
    finally:
        st['pose_trace_active'] = False
    request['after'] = _pb_move_pose_snapshot(player)
    rows = st.setdefault('pose_requests', [])
    rows.append(request)
    del rows[:-6]
    # Ensure the next existing diagnostic poll includes the request immediately.
    st['last_diag'] = 0.0


def _pb_move_install_pose_hooks(player):
    if player is None:
        return
    st = _PB_MOVE_STATE
    hooks = st.setdefault('pose_hooks', {})
    for name in _PB_POSE_HOOK_METHODS + _PB_LOCK_SUPPRESS_METHODS:
        for cls in type(player).__mro__:
            if cls is object:
                continue
            cls_dict = getattr(cls, '__dict__', None)
            if not cls_dict or name not in cls_dict:
                continue
            orig = cls_dict[name]
            if not callable(orig) or getattr(orig, '_pb_move_pose_wrapped', False):
                break
            code = _pb_move_pose_code(orig)
            if code is not None:
                key = '%s:%s:%s' % (code.co_filename, code.co_firstlineno, code.co_name)
                codes = st.setdefault('pose_code', {})
                if key not in codes and len(codes) < 32:
                    try:
                        codes[key] = _pb_move_pose_describe(code)
                    except Exception as exc:
                        st['pose_trace_status'] = 'method metadata: %s' % type(exc).__name__
            def _make_wrapper(orig_fn, method_name):
                def _wrapped(self, *args, **kwargs):
                    active = _pb_move_pose_filter(self)
                    if active is not None and method_name in _PB_LOCK_SUPPRESS_METHODS:
                        log = _PB_MOVE_STATE.setdefault('pose_calls', [])
                        log.append((method_name + ':suppressed', repr(args)[:60], 'None'))
                        del log[:-12]
                        return None
                    trace = None
                    if self is _PB_MOVE_STATE.get('owner') and BigWorld.player() is self:
                        try:
                            trace = _pb_move_pose_trace_begin(self, orig_fn, method_name, args)
                        except Exception as exc:
                            _PB_MOVE_STATE['pose_trace_status'] = 'capture setup: %s' % type(exc).__name__
                    try:
                        # Preserve the engine's pose request, result and exceptions.
                        # Restoring the solid filter here blocks capsule expansion
                        # precisely when the player is overlapping a wall or prop.
                        res = orig_fn(self, *args, **kwargs)
                        if active is not None:
                            log = _PB_MOVE_STATE.setdefault('pose_calls', [])
                            log.append((method_name, repr(args)[:60], repr(res)[:60]))
                            if len(log) > 12:
                                del log[:-12]
                        return res
                    finally:
                        if trace is not None:
                            try:
                                _pb_move_pose_trace_end(self, trace)
                            except Exception as exc:
                                _PB_MOVE_STATE['pose_trace_status'] = 'capture finish: %s' % type(exc).__name__
                        # Pose code may recreate/reset controller collision settings.
                        # Never leave the solid filter enabled between callbacks.
                        if active is not None:
                            _pb_move_pose_filter(self)
                _wrapped._pb_move_pose_wrapped = True
                return _wrapped
            try:
                setattr(cls, name, _make_wrapper(orig, name))
                hooks[(cls, name)] = orig
            except Exception:
                pass
            break


def _pb_move_restore():
    st = _PB_MOVE_STATE
    cc = st['cc']
    _pb_move_remove_pose_hooks()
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
        cc = st['cc']
        on_ground = None
        can_jump = None
        cc_height = None
        if cc is not None:
            try:
                fn = getattr(cc, 'onGround', None)
                on_ground = bool(fn()) if callable(fn) else None
            except Exception:
                pass
            try:
                fn = getattr(cc, 'canJump', None)
                can_jump = bool(fn()) if callable(fn) else None
            except Exception:
                pass
            try:
                fn = getattr(cc, 'getHeight', None)
                cc_height = float(fn()) if callable(fn) else None
            except Exception:
                pass
        stance_diag = {}
        if owner is not None:
            try:
                go = getattr(owner, 'gameObject', None)
                cmap = getattr(go, '____componentMap__', None) if go is not None else None
                mu = cmap.get('MoveUnit') if isinstance(cmap, dict) else None
                pn = cmap.get('PlayerNormal') if isinstance(cmap, dict) else None
                targets = [
                    ('player', owner),
                    ('MoveUnit', mu),
                    ('playerCtrl', getattr(mu, '_playerCtrl', None) if mu is not None else None),
                    ('PlayerNormal', pn),
                    ('machine', getattr(pn, 'machine', None) if pn is not None else None),
                ]
                if targets[-1][1] is not None:
                    m = targets[-1][1]
                    for sn in ('curState', '_curState', 'currentState', 'activeState', 'cur_state'):
                        sv = getattr(m, sn, None)
                        if sv is not None:
                            targets.append(('curState', sv))
                            break
                keys = ('stand', 'squat', 'crouch', 'prone', 'pose', 'posture', 'lock', 'head', 'ceil', 'sweep', 'height', 'wall')
                for tname, obj in targets:
                    if obj is None:
                        continue
                    sub = {}
                    methods = []
                    for k in dir(obj):
                        if k.startswith('__'):
                            continue
                        lk = k.lower()
                        if any(t in lk for t in keys):
                            try:
                                v = getattr(obj, k, None)
                                if callable(v):
                                    methods.append(k)
                                else:
                                    sub[k] = repr(v)[:60]
                            except Exception:
                                pass
                    if methods:
                        sub['_methods'] = methods[:25]
                    if sub:
                        stance_diag[tname] = sub
            except Exception:
                pass
        data = dict(timestamp=now, speed_scale=speed, wall_requested=wall,
                    controller_path=st['path'], controller_found=cc is not None,
                    position_writes=st['writes'], error=st['error'],
                    terrain_mask=st.get('last_terrain_mask', 0),
                    orig_filter=st['saved'].get('filter'),
                    cc_filter=getattr(cc, 'filter', None) if cc is not None else None,
                    cc_group=getattr(cc, 'group', None) if cc is not None else None,
                    cc_ground_group=getattr(cc, 'groundGroup', None) if cc is not None else None,
                    cc_on_ground=on_ground, cc_can_jump=can_jump, cc_height=cc_height,
                    stance_diag=stance_diag,
                    pose_hooks_count=len(st.get('pose_hooks', {})),
                    pose_calls=st.get('pose_calls', []),
                    stance_debug=dict(status=st.get('pose_trace_status', 'waiting for pose request'),
                                      requests=st.get('pose_requests', []),
                                      code=st.get('pose_code', {})),
                    physics_groups=st.get('physics_groups', {}))
        data.update(revision='wall-stance-export-9', player_type=type(owner).__name__,
                    ticks=st.get('ticks', 0), velocity=st.get('velocity'),
                    before=st.get('before'), requested=st.get('requested'),
                    readback=st.get('readback'),
                    lookup_trace=st.get('lookup_trace', []) if cc is None else [],
                    player_attrs=p_attrs, go_attrs=go_attrs,
                    config_status=st.get('config_status', 'unknown'))
        with open(os.path.join(_POSEIDON_DIR, 'movement-state.json'), 'w') as f:
            json.dump(data, f)
    except Exception:
        pass


def _pb_move_fast_resolve(player, path):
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


def _pb_move_tick():
    st = _PB_MOVE_STATE
    st['ticks'] = st.get('ticks', 0) + 1
    speed, wall, fly_on, fly_vert = _pb_move_read_cfg()
    fly_vert_active = fly_on and abs(fly_vert) > 1e-3
    now = time.time()
    previous = st['last_tick']
    st['last_tick'] = now
    # Do not catch up suspended frames with a large teleport.
    dt = min(0.1, max(0.0, now - previous)) if previous is not None else 0.0
    try:
        active = wall or speed > 1.0
        player = BigWorld.player()
        if not active:
            if st['saved'] or st['anchor'] is not None:
                _pb_move_restore()
            if player is not st['owner']:
                _pb_move_remove_pose_hooks()
                st.update(owner=player, cc=None, path='', last_lookup=0.0)
            # Keep read-only stance tracing available for the successful OFF case.
            # The wrappers do not alter collision or suppress locks without wall mode.
            _pb_move_install_pose_hooks(player)
            st['error'] = ''
            return
        if player is None:
            if st['owner'] is not None or st['cc'] is not None:
                _pb_move_restore()
                if st['saved']:
                    raise RuntimeError('previous controller restore pending')
                st.update(owner=None, cc=None, path='', last_lookup=0.0)
            st['error'] = 'BigWorld.player() is None'
            return
        cc = None
        if player is st['owner'] and st['cc'] is not None:
            cc = _pb_move_fast_resolve(player, st['path'])
        if cc is None:
            if player is not st['owner'] or st['cc'] is not None or (now - st.get('last_lookup', 0.0)) >= 2.0:
                st['last_lookup'] = now
                cc = _pb_move_get_char_ctrl(player)
        if player is not st['owner'] or cc is not st['cc']:
            _pb_move_restore()
            if st['saved']:
                raise RuntimeError('previous controller restore pending')
            st.update(owner=player, cc=cc, path=st['path'] if cc is not None else '')
            dt = 0.0
        st['error'] = ''
        if cc is None:
            st['error'] = 'local Character with position/getWalkDirection unavailable'
            return
        if not wall and not fly_vert_active:
            _pb_move_restore()
        walk_obj = cc.getWalkDirection()
        velocity = _pb_move_xyz(walk_obj)
        st['velocity'] = velocity
        position = cc.position
        px, py, pz = _pb_move_xyz(position)
        vx, _, vz = velocity
        orig_filter = st['saved'].get('filter', getattr(cc, 'filter', 0)) if wall else 0
        terrain_mask = _pb_move_wall_filter(cc, orig_filter) if wall else 0
        st['last_terrain_mask'] = terrain_mask
        if wall and not fly_vert_active:
            _pb_move_install_pose_hooks(player)
            # Native PhysX terrain-only Wall Hack (0x00daa4e0):
            # Keep cc.group != 0 (so bit 16 of PxFilterData.word3 stays set) and clear
            # only wall/building/prop groups from cc.filter while preserving GROUP_TERRAIN
            # and all ground/engine bits so jumping, crouching, and terrain stay native.
            if hasattr(cc, 'filter'):
                if 'filter' not in st['saved']:
                    st['saved']['filter'] = getattr(cc, 'filter')
                if getattr(cc, 'filter') != terrain_mask:
                    setattr(cc, 'filter', terrain_mask)
            if hasattr(cc, 'group'):
                cur_grp = getattr(cc, 'group')
                if cur_grp == 0:
                    if 'group' not in st['saved']:
                        st['saved']['group'] = cur_grp
                    setattr(cc, 'group', 1)
        if wall and terrain_mask == 0:
            # Fallback only when GROUP_TERRAIN / groundGroup are both unavailable:
            # hold altitude on anchor so player does not fall through void.
            if st['anchor'] is None:
                st['anchor'] = (px, py, pz)
            ax, ay, az = st['anchor']
            tx = ax + vx * dt * speed
            tz = az + vz * dt * speed
            ty = py if fly_on else ay
            target = (tx, ty, tz)
            position.x, position.y, position.z = target
            st['before'] = (px, py, pz)
            st['requested'] = target
            cc.position = position
            st['readback'] = _pb_move_xyz(cc.position)
            st['anchor'] = target
            if not fly_on and hasattr(cc, 'verticalVelocity'):
                cc.verticalVelocity = 0.0
            st['writes'] += 1
        elif speed > 1.0 and not fly_on:
            # Smooth Speed Hack (works standalone AND combined with native terrain Wall Hack):
            # Advance excess horizontal distance. When Wall Hack is OFF, raycast ahead to
            # stop at walls. Preserve capsule-center foot_offset so the character never sinks
            # into the ground, while smoothly following uphill/downhill terrain slopes.
            dx = vx * dt * (speed - 1.0)
            dz = vz * dt * (speed - 1.0)
            dist = math.hypot(dx, dz)
            if dist < 1e-5:
                return
            tx = px + dx
            tz = pz + dz
            excl = st['saved'].get('group', getattr(cc, 'group', 0))
            if not wall and dist > 0.45:
                ux, uz = dx / dist, dz / dist
                wall_hit = _pb_move_ray(
                    px + ux * 0.45, py, pz + uz * 0.45,
                    tx, py, tz,
                    exclude_group=excl,
                )
                if wall_hit is not None:
                    hpt, hnrm, _ = wall_hit
                    if hnrm[1] < 0.55:
                        hx_dist = math.hypot(hpt[0] - px, hpt[2] - pz)
                        safe_dist = max(0.0, hx_dist - 0.45)
                        tx = px + ux * safe_dist
                        tz = pz + uz * safe_dist
            ty = py
            cur_gy = _pb_move_ground_y(px, py, pz, up_range=0.25, down_range=2.5, exclude_group=excl)
            foot_offset = (py - cur_gy) if (cur_gy is not None and 0.0 <= (py - cur_gy) <= 1.8) else None
            if foot_offset is not None:
                gy = _pb_move_ground_y(tx, py, tz, up_range=0.65, down_range=3.0, exclude_group=excl)
                if gy is not None:
                    desired_y = gy + foot_offset
                    if abs(desired_y - py) <= 0.45:
                        ty = desired_y
            target = (tx, ty, tz)
            position.x, position.y, position.z = target
            st['before'] = (px, py, pz)
            st['requested'] = target
            cc.position = position
            st['readback'] = _pb_move_xyz(cc.position)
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


_pb_move_remove_pose_hooks()
_pb_move_install()
)POSEIDON_MOVE"
