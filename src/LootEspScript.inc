R"POSEIDON_LOOT(
# -*- coding: utf-8 -*-
# ROS Hariki v155 DtsProp loot ESP. Work runs only when enabled.
import BigWorld
import math
import os
import sys
import time

_PB_LOOT_STATE = globals().setdefault('_PB_LOOT_STATE', {
    'error': '', 'scanned': 0, 'matched': 0, 'published': 0,
    'scan_ms': 0.0, 'max_scan_ms': 0.0, 'last_diag': 0.0})
_PB_LOOT_TYPES = {
    'PropTypeGun': 1, 'PropTypeWildModeGun': 1,
    'PropTypeBullet': 2,
    'PropTypeGunComponentAim': 3,
    'HormoneMedicine': 4, 'InstantMedicine': 4, 'GentleMedicine': 4,
    'AutoRoyaleInstantMedicine': 4, 'AutoRoyaleGentleMedicine': 4,
}
_PB_LOOT_CURATED = {
    # Guns (kind = 1)
    300: (1, 'Compound Bow'), 1001: (1, 'M4A1'), 1002: (1, 'AKM'), 1003: (1, 'M870'),
    1004: (1, 'M1887'), 1005: (1, 'AA12'), 1006: (1, 'AWM'), 1007: (1, 'Barrett'),
    1008: (1, 'M249'), 1009: (1, 'M14EBR'), 1010: (1, 'AR15'), 1011: (1, 'MP7'),
    1012: (1, 'PP19'), 1013: (1, 'Thompson'), 1014: (1, 'G18C'), 1015: (1, 'Desert Eagle'),
    1016: (1, 'AS VAL'), 1017: (1, 'Vector'), 1018: (1, 'P90'), 1019: (1, 'SAIGA-12'),
    1020: (1, 'WRO'), 1021: (1, 'SVD'), 1022: (1, 'M110'), 1023: (1, 'ACR'),
    1024: (1, 'AN94'), 1025: (1, 'MP5'), 1026: (1, 'AUG'), 1027: (1, 'QBU88'),
    1030: (1, 'Launcher'), 1031: (1, 'RPG'), 1036: (1, 'Kar98k'), 1040: (1, 'Crossbow'),
    1042: (1, 'QBZ'), 1044: (1, 'DSR-1'), 1050: (1, 'M134'), 1094: (1, 'M16A4'),
    90050: (1, 'Healer'),
    # Ammo (kind = 2)
    322: (2, 'RPG'), 325: (2, 'Grenade'), 1101: (2, 'SG Ammo'), 1102: (2, 'Rifle Ammo'),
    1103: (2, 'SR Ammo'), 1104: (2, 'SMG Ammo'), 1105: (2, 'Pistol Ammo'), 1106: (2, 'RPG'),
    1107: (2, 'Grenade'), 1108: (2, 'Vehicle-mounted Ammo'), 1109: (2, 'Bolts'),
    1120: (2, 'Storm Ammo'), 2502: (2, 'Rifle Ammo'), 3502: (2, 'Rocket Shell'),
    3504: (2, 'Launcher Ammo'), 3509: (2, 'Anti-tank missiles'), 3603: (2, 'Antiviral Napalm'),
    3902: (2, 'Train Cannon Shell'), 3903: (2, 'Train Machine Gun Ammo'), 90051: (2, 'Healer Ammo'),
    # Scopes (kind = 3)
    1270: (3, '4x Scope - Bolt'), 1271: (3, 'Red Dot Sight'), 1272: (3, 'Holo-sight'),
    1273: (3, '2x Scope'), 1274: (3, '4x Scope'), 1275: (3, '8x Scope'),
    1280: (3, 'Iron sight'), 1281: (3, 'Green 4x Scope'), 2503: (3, '2x Scope'),
    # Consumables / Medicine (kind = 4)
    101: (4, 'Bandage'), 102: (4, 'Med Kit'), 103: (4, 'First Aid Kit'),
    104: (4, 'Greater Aid Kit'), 105: (4, 'Sports Drink'), 106: (4, 'Cardio Tonic'),
    107: (4, 'Sports Drink Lv 3'), 108: (4, 'Painkiller'), 111: (4, 'Rose'),
    115: (4, 'Sports Drink'), 117: (4, 'Greater Bandage'), 119: (4, 'Super Drink'),
    120: (4, 'Super Aid'), 121: (4, 'Super Serum'), 122: (4, 'Healer used on self'),
    306: (4, 'Tool kit'), 307: (4, 'Adv. Tool Kit'), 2504: (4, 'Med Kit'),
}
_PB_LOOT_PATH = os.path.join(_POSEIDON_DIR, '.loot_data.txt')
_PB_LOOT_CATALOG_PATH = os.path.join(_POSEIDON_DIR, '.loot_catalog.txt')
_PB_LOOT_CATALOG = globals().setdefault('_PB_LOOT_CATALOG', {})
_PB_LOOT_KIND_CACHE = globals().setdefault('_PB_LOOT_KIND_CACHE', {})
_PB_LOOT_SEEDED = globals().setdefault('_PB_LOOT_SEEDED', [False])


def _pb_loot_load_catalog():
    if _PB_LOOT_CATALOG:
        return
    rewrote = False
    try:
        with open(_PB_LOOT_CATALOG_PATH) as stream:
            for line in stream:
                if len(_PB_LOOT_CATALOG) >= 2048:
                    break
                fields = line.strip().split('|', 1)
                if len(fields) != 2:
                    continue
                kind, prop_id = [int(value) for value in fields[0].split()]
                if kind in (1, 2, 3, 4) and prop_id in _PB_LOOT_CURATED:
                    cleaned = _pb_loot_clean_name(fields[1])
                    if cleaned != fields[1]:
                        rewrote = True
                    _PB_LOOT_CATALOG[prop_id] = (kind, cleaned)
                else:
                    rewrote = True
    except (IOError, OSError):
        pass
    if rewrote:
        _PB_LOOT_STATE['catalog_dirty'] = True
        _pb_loot_write_catalog()


def _pb_loot_clean_name(raw):
    if not raw:
        return ''
    try:
        if hasattr(raw, 'encode'):
            raw = raw.encode('ascii', 'ignore')
        if not isinstance(raw, str):
            raw = raw.decode('ascii', 'ignore')
        # Strip ROS rich-text color tags like #ce38c3d / #ca976ef and #n.
        cleaned = ''
        i = 0
        n = len(raw)
        while i < n:
            ch = raw[i]
            if ch == '#' and i + 1 < n:
                nxt = raw[i + 1]
                if nxt in ('c', 'C') and i + 8 <= n:
                    i += 8
                    continue
                if nxt in ('n', 'N', 'r', 'R'):
                    i += 2
                    continue
            if 32 <= ord(ch) < 127 and ch != '|':
                cleaned += ch
            i += 1
        return ' '.join(cleaned.split())[:40].strip()
    except Exception:
        return ''


def _pb_loot_name(prop_id, kind, data=None):
    fallback = ('Gun', 'Ammo', 'Scope', 'Healer')[kind - 1] + ' #' + str(prop_id)
    try:
        import dts_appearance_utils
        cleaned = _pb_loot_clean_name(dts_appearance_utils.getDtsPropName(prop_id))
        if cleaned:
            return cleaned
    except Exception:
        pass
    if data is not None:
        try:
            cleaned = _pb_loot_clean_name(getattr(data, 'NAME', ''))
            if cleaned:
                return cleaned
        except Exception:
            pass
    return fallback


def _pb_loot_type_name(data):
    pt = getattr(data, 'PROP_TYPE', None)
    if pt is None:
        return ''
    if isinstance(pt, str):
        return pt
    return getattr(pt, '__name__', '') or pt.__class__.__name__


def _pb_loot_classify_data(data, prop_id=0):
    if prop_id > 0:
        cached = _PB_LOOT_KIND_CACHE.get(prop_id)
        if cached is not None:
            return cached
    pt_name = _pb_loot_type_name(data)
    res = 0
    if pt_name:
        res = _PB_LOOT_TYPES.get(pt_name, 0)
        if not res:
            low = pt_name.lower()
            if 'bullet' in low or 'ammo' in low:
                res = 2
            elif ('gun' in low and 'component' not in low) or 'pistol' in low:
                res = 1
            elif ('medicine' in low or 'heal' in low or 'cure' in low or
                    'revive' in low or 'stim' in low or 'syringe' in low or
                    'inject' in low or 'aid' in low or 'treat' in low):
                res = 4
    if not res and prop_id > 0:
        curated = _PB_LOOT_CURATED.get(prop_id)
        if curated is not None:
            res = curated[0]
    if prop_id > 0:
        _PB_LOOT_KIND_CACHE[prop_id] = res
    return res


def _pb_loot_is_skin_prop(prop_id, data=None):
    # Only allow the curated v155 base guns/ammo/scopes/consumables (never gun skins).
    if prop_id in _PB_LOOT_CURATED:
        return False
    if prop_id >= 5000:
        return True
    if data is not None:
        if getattr(data, 'SKIN_ID', 0) or getattr(data, 'IS_SKIN', False):
            return True
    return False


def _pb_loot_register(prop_id, kind, data=None):
    if prop_id in _PB_LOOT_CATALOG or len(_PB_LOOT_CATALOG) >= 2048:
        return
    if _pb_loot_is_skin_prop(prop_id, data):
        return
    _PB_LOOT_CATALOG[prop_id] = (kind, _pb_loot_name(prop_id, kind, data))
    _PB_LOOT_STATE['catalog_dirty'] = True


def _pb_loot_find_prop_iter():
    # v155 dts_utils imports `from shared import properties, legacyProperties`.
    for mod_name in ('shared.properties', 'shared.legacyProperties',
                     'common.shared.properties', 'common.shared.legacyProperties',
                     'properties', 'legacyProperties'):
        mod = sys.modules.get(mod_name)
        if mod is None:
            try:
                mod = __import__(mod_name, fromlist=['iterBattleGroundPropData'])
            except Exception:
                mod = None
        if mod is not None:
            it = getattr(mod, 'iterBattleGroundPropData', None)
            if callable(it):
                return mod_name, it
    for mod_name, mod in list(sys.modules.items()):
        if mod is None:
            continue
        it = getattr(mod, 'iterBattleGroundPropData', None)
        if callable(it):
            return mod_name, it
        for attr in ('properties', 'legacyProperties'):
            sub = getattr(mod, attr, None)
            it = getattr(sub, 'iterBattleGroundPropData', None) if sub is not None else None
            if callable(it):
                return mod_name + '.' + attr, it
    return '', None


def _pb_loot_seed_catalog():
    if _PB_LOOT_SEEDED[0]:
        return
    source_name, it = _pb_loot_find_prop_iter()
    if not callable(it):
        return
    # Replace catalog with the exact curated v155 base items (zero gun skins).
    _PB_LOOT_CATALOG.clear()
    for prop_id, entry in _PB_LOOT_CURATED.items():
        _PB_LOOT_CATALOG[prop_id] = entry
    _PB_LOOT_SEEDED[0] = True
    _PB_LOOT_STATE['seeded_from'] = source_name
    _PB_LOOT_STATE['catalog_count'] = len(_PB_LOOT_CATALOG)
    _PB_LOOT_STATE['catalog_dirty'] = True
    _pb_loot_write_catalog()


def _pb_loot_write_catalog():
    path = _PB_LOOT_CATALOG_PATH + '.new'
    with open(path, 'w') as stream:
        for prop_id, (kind, name) in sorted(_PB_LOOT_CATALOG.items(),
                                            key=lambda row: (row[1][0], row[1][1], row[0])):
            stream.write('%d %d|%s\n' % (kind, prop_id, name))
    try:
        os.rename(path, _PB_LOOT_CATALOG_PATH)
    except OSError:
        os.remove(_PB_LOOT_CATALOG_PATH)
        os.rename(path, _PB_LOOT_CATALOG_PATH)
    _PB_LOOT_STATE['catalog_dirty'] = False


def _pb_loot_selection():
    try:
        with open(os.path.join(_POSEIDON_DIR, '.loot_select.txt')) as stream:
            return set(int(value) for value in stream.read().split()[:1024]
                       if int(value) > 0)
    except Exception:
        return set()


def _pb_loot_config():
    try:
        with open(os.path.join(_POSEIDON_DIR, 'aim_cfg.txt')) as stream:
            cfg = stream.read().split()
        if len(cfg) < 76 or not 0.0 <= time.time() - float(cfg[42]) <= 5.0:
            return False, 600.0
        distance = float(cfg[75])
        if math.isnan(distance) or math.isinf(distance):
            distance = 600.0
        return float(cfg[74]) >= 0.5, min(600.0, max(50.0, distance))
    except Exception as exc:
        _PB_LOOT_STATE['error'] = 'Config: %s' % str(exc)[:100]
        return False, 600.0


def _pb_loot_publish(lines):
    path = _PB_LOOT_PATH + '.new'
    with open(path, 'w') as stream:
        stream.write('\n'.join(lines) + '\n')
    try:
        os.rename(path, _PB_LOOT_PATH)
    except OSError:
        # os.rename cannot replace an existing target on Windows host tests.
        os.remove(_PB_LOOT_PATH)
        os.rename(path, _PB_LOOT_PATH)
    _PB_LOOT_STATE['published'] = len(lines) - 1


def _pb_loot_kind(entity):
    # v155 DtsProp.propData comes from getBattleGroundPropData(propID).
    if not any(cls.__name__ in ('DtsProp', 'DtsPropDisplay')
               for cls in type(entity).__mro__):
        return 0
    data = entity.propData
    return _pb_loot_classify_data(data, int(getattr(entity, 'propID', 0) or 0))


def _pb_loot_scan(max_distance, selected):
    local = BigWorld.player()
    if local is None:
        return ['0']
    world_to_screen = globals().get('_pb_w2s_get')
    if not callable(world_to_screen):
        _PB_LOOT_STATE['error'] = 'World-to-screen resolver unavailable'
        return ['0']
    mode, project = world_to_screen()
    if mode < 1 or not callable(project):
        return ['0']
    origin = local.position
    limit_sq = (max_distance * 10.0) ** 2
    candidates = []
    scanned = 0
    matched = 0
    entities = BigWorld.entities
    iterator = entities.itervalues() if hasattr(entities, 'itervalues') else iter(entities.values())
    for entity in iterator:
        if scanned >= 1024:
            break
        scanned += 1
        try:
            raw_pid = getattr(entity, 'propID', None)
            if raw_pid is None:
                continue
            prop_id = int(raw_pid)
            if prop_id <= 0:
                continue
            kind = _PB_LOOT_KIND_CACHE.get(prop_id)
            if kind is None:
                kind = _pb_loot_kind(entity)
                if kind and prop_id not in _PB_LOOT_CATALOG:
                    _pb_loot_register(prop_id, kind, entity.propData)
            if not kind or prop_id not in selected:
                continue
            position = entity.position
            dx = position.x - origin.x
            dy = position.y - origin.y
            dz = position.z - origin.z
            distance_sq = dx * dx + dy * dy + dz * dz
            if not 0.0 <= distance_sq <= limit_sq:
                continue
            matched += 1
            candidates.append((distance_sq, kind, entity))
        except Exception:
            continue
    _PB_LOOT_STATE['scanned'] = scanned
    _PB_LOOT_STATE['matched'] = matched
    candidates.sort(key=lambda row: row[0])
    del _PB_LOOT_CACHE[:]
    for _, kind, entity in candidates[:80]:
        _PB_LOOT_CACHE.append((kind, entity))
    return _pb_loot_project_candidates(candidates, mode, project)


_PB_LOOT_CACHE = []
_PB_LOOT_CACHE_META = [0.0, None, None]  # [last_scan_ts, max_distance, selected_len]


def _pb_loot_project_candidates(candidates, mode, project):
    rows = []
    for distance_sq, kind, entity in candidates[:80]:
        if len(rows) >= 48:
            break
        try:
            position = entity.position
            point = project(position)
            if point is None:
                continue
            x, y = float(point[0]), float(point[1])
            if not all(not math.isnan(v) and not math.isinf(v) and abs(v) < 100000.0
                       for v in (x, y)):
                continue
            prop_id = int(entity.propID)
            distance = distance_sq ** 0.5 * 0.1
            name = _PB_LOOT_CATALOG[prop_id][1]
            rows.append('%d %.4f %.4f %.2f %d|%s' %
                        (kind, x, y, distance, prop_id, name))
        except Exception:
            continue
    return [str(int(mode))] + rows


def _pb_loot_reproject(max_distance):
    local = BigWorld.player()
    if local is None or not _PB_LOOT_CACHE:
        return ['0']
    world_to_screen = globals().get('_pb_w2s_get')
    if not callable(world_to_screen):
        return ['0']
    mode, project = world_to_screen()
    if mode < 1 or not callable(project):
        return ['0']
    origin = local.position
    limit_sq = (max_distance * 10.0) ** 2
    fresh = []
    for kind, entity in _PB_LOOT_CACHE:
        try:
            position = entity.position
            dx = position.x - origin.x
            dy = position.y - origin.y
            dz = position.z - origin.z
            distance_sq = dx * dx + dy * dy + dz * dz
            if 0.0 <= distance_sq <= limit_sq:
                fresh.append((distance_sq, kind, entity))
        except Exception:
            continue
    return _pb_loot_project_candidates(fresh, mode, project)


def _pb_loot_diagnostics(now):
    if now - _PB_LOOT_STATE['last_diag'] < 2.0:
        return
    _PB_LOOT_STATE['last_diag'] = now
    try:
        import json
        path = os.path.join(_POSEIDON_DIR, 'loot-esp-state.json')
        with open(path + '.new', 'w') as stream:
            json.dump(dict(_PB_LOOT_STATE, updated=now), stream)
        os.rename(path + '.new', path)
    except Exception:
        pass


def _pb_loot_tick():
    delay = 1.0
    try:
        enabled, max_distance = _pb_loot_config()
        if not _PB_LOOT_SEEDED[0]:
            _pb_loot_seed_catalog()
        if enabled:
            started = time.time()
            selected = _pb_loot_selection()
            need_rescan = (
                started - _PB_LOOT_CACHE_META[0] >= 0.40 or
                _PB_LOOT_CACHE_META[1] != max_distance or
                _PB_LOOT_CACHE_META[2] != len(selected) or
                not _PB_LOOT_CACHE
            )
            if need_rescan:
                rows = _pb_loot_scan(max_distance, selected)
                _PB_LOOT_CACHE_META[0] = started
                _PB_LOOT_CACHE_META[1] = max_distance
                _PB_LOOT_CACHE_META[2] = len(selected)
                if _PB_LOOT_STATE.get('catalog_dirty'):
                    _pb_loot_write_catalog()
                _PB_LOOT_STATE['catalog_count'] = len(_PB_LOOT_CATALOG)
                _PB_LOOT_STATE['selected_count'] = len(selected)
            else:
                rows = _pb_loot_reproject(max_distance)
            elapsed_ms = (time.time() - started) * 1000.0
            _PB_LOOT_STATE['scan_ms'] = round(elapsed_ms, 3)
            _PB_LOOT_STATE['max_scan_ms'] = max(_PB_LOOT_STATE['max_scan_ms'], elapsed_ms)
            delay = 0.033 if elapsed_ms > 6.0 else 0.016
            _pb_loot_publish(rows)
        else:
            del _PB_LOOT_CACHE[:]
            _PB_LOOT_CACHE_META[0] = 0.0
            _PB_LOOT_STATE['scanned'] = 0
            _PB_LOOT_STATE['matched'] = 0
            _PB_LOOT_STATE['scan_ms'] = 0.0
            delay = 0.5
            if _PB_LOOT_STATE['published']:
                _pb_loot_publish(['0'])
        _pb_loot_diagnostics(time.time())
    except Exception as exc:
        _PB_LOOT_STATE['error'] = 'Tick: %s' % str(exc)[:100]
    try:
        BigWorld.callback(delay, _pb_loot_tick)
    except Exception as exc:
        _PB_LOOT_STATE['error'] = 'Schedule: %s' % str(exc)[:100]
        globals()['_PB_LOOT_LOOP'] = False


if not globals().get('_PB_LOOT_LOOP', False):
    _pb_loot_load_catalog()
    globals()['_PB_LOOT_LOOP'] = True
    _pb_loot_tick()
)POSEIDON_LOOT"
