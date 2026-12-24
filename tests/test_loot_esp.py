"""Host smoke check for v155 DtsProp loot classification and scan budget."""

from pathlib import Path
import sys
import tempfile
import time
import types
import unittest
from unittest.mock import patch


SCRIPT = Path(__file__).resolve().parents[1] / 'src' / 'LootEspScript.inc'


class Position:
    def __init__(self, x, y, z):
        self.x, self.y, self.z = x, y, z


class DtsProp:
    def __init__(self, prop_id, kind, x):
        self.propID = prop_id
        self.propData = types.SimpleNamespace(PROP_TYPE=type(kind, (), {})())
        self.position = Position(x, 0, 0)


class OtherEntity:
    def __init__(self):
        self.position = Position(0, 0, 0)


class LootEspTests(unittest.TestCase):
    def test_categories_distance_and_disabled_scan(self):
        source = SCRIPT.read_text(encoding='utf-8')
        source = source.split('R"POSEIDON_LOOT(\n', 1)[1].rsplit('\n)POSEIDON_LOOT"', 1)[0]
        callbacks = []
        bigworld = types.ModuleType('BigWorld')
        bigworld.player = lambda: types.SimpleNamespace(position=Position(0, 0, 0))
        bigworld.entities = {
            1: DtsProp(101, 'PropTypeGun', 10),
            2: DtsProp(102, 'PropTypeBullet', 20),
            3: DtsProp(103, 'PropTypeGunComponentAim', 30),
            4: DtsProp(104, 'PropTypeGunComponentNumeric', 40),
            5: DtsProp(105, 'PropTypeGun', 2000),
            6: OtherEntity(),
        }
        bigworld.callback = lambda delay, fn: callbacks.append((delay, fn))
        names = types.ModuleType('dts_appearance_utils')
        names.getDtsPropName = lambda prop_id: {101: 'AK-47', 102: 'Rifle ammo',
                                                103: '4x Scope'}.get(prop_id, '')
        with tempfile.TemporaryDirectory() as directory, patch.dict(
                sys.modules, {'BigWorld': bigworld, 'dts_appearance_utils': names}):
            cfg = Path(directory) / 'aim_cfg.txt'
            selection = Path(directory) / '.loot_select.txt'
            selection.write_text('101\n103\n', encoding='ascii')

            def config(enabled):
                values = ['0'] * 100
                values[42] = str(time.time())
                values[74] = '1' if enabled else '0'
                values[75] = '100'
                cfg.write_text(' '.join(values), encoding='ascii')

            config(True)
            scope = {'_POSEIDON_DIR': directory,
                     '_pb_w2s_get': lambda: (1, lambda pos: (pos.x / 100, 0.5))}
            exec(compile(source, str(SCRIPT), 'exec'), scope)
            self.assertEqual(callbacks[0][0], 0.016)
            rows = (Path(directory) / '.loot_data.txt').read_text().splitlines()
            self.assertEqual(rows[0], '1')
            self.assertEqual([int(row.split()[0]) for row in rows[1:]], [1, 3])
            self.assertEqual([int(row.split('|')[0].split()[-1]) for row in rows[1:]], [101, 103])
            self.assertEqual([row.split('|')[1] for row in rows[1:]], ['AK-47', '4x Scope'])
            catalog = (Path(directory) / '.loot_catalog.txt').read_text()
            self.assertIn('2 102|Rifle ammo', catalog)
            selection.write_text('102\n', encoding='ascii')
            callbacks.pop(0)[1]()
            rows = (Path(directory) / '.loot_data.txt').read_text().splitlines()
            self.assertEqual(len(rows), 2)
            self.assertIn('102|Rifle ammo', rows[1])
            config(False)
            callbacks.pop(0)[1]()
            self.assertEqual((Path(directory) / '.loot_data.txt').read_text().strip(), '0')
            self.assertEqual(callbacks[0][0], 0.5)
            self.assertEqual(scope['_PB_LOOT_STATE']['scanned'], 0)

    def test_scan_caps_entities_and_labels(self):
        source = SCRIPT.read_text(encoding='utf-8')
        source = source.split('R"POSEIDON_LOOT(\n', 1)[1].rsplit('\n)POSEIDON_LOOT"', 1)[0]
        bigworld = types.ModuleType('BigWorld')
        bigworld.player = lambda: types.SimpleNamespace(position=Position(0, 0, 0))
        bigworld.entities = {i: DtsProp(i, 'PropTypeGun', float(i))
                             for i in range(1500)}
        bigworld.callback = lambda delay, fn: None
        with tempfile.TemporaryDirectory() as directory, patch.dict(sys.modules, {'BigWorld': bigworld}):
            values = ['0'] * 100
            values[42] = str(time.time())
            values[74] = '1'
            values[75] = '600'
            (Path(directory) / 'aim_cfg.txt').write_text(' '.join(values), encoding='ascii')
            (Path(directory) / '.loot_select.txt').write_text(
                '\n'.join(str(i) for i in range(1, 1025)), encoding='ascii')
            projections = []
            def project(position):
                projections.append(position)
                return 0.5, 0.5
            scope = {'_POSEIDON_DIR': directory,
                     '_pb_w2s_get': lambda: (1, project)}
            exec(compile(source, str(SCRIPT), 'exec'), scope)
            self.assertEqual(scope['_PB_LOOT_STATE']['scanned'], 1024)
            self.assertLessEqual(len(projections), 80)
            self.assertEqual(len((Path(directory) / '.loot_data.txt').read_text().splitlines()), 49)

    def test_healers_and_catalog_seeding(self):
        source = SCRIPT.read_text(encoding='utf-8')
        source = source.split('R"POSEIDON_LOOT(\n', 1)[1].rsplit('\n)POSEIDON_LOOT"', 1)[0]
        bigworld = types.ModuleType('BigWorld')
        bigworld.player = lambda: types.SimpleNamespace(position=Position(0, 0, 0))
        bigworld.entities = {
            1: DtsProp(201, 'HormoneMedicine', 10),
            2: DtsProp(202, 'InstantMedicine', 20),
            3: DtsProp(203, 'PropTypeBullet', 30),
        }
        bigworld.callback = lambda delay, fn: None
        shared_pkg = types.ModuleType('shared')
        props = types.ModuleType('shared.properties')
        props.iterBattleGroundPropData = lambda: [
            (200, types.SimpleNamespace(PROP_TYPE=type('PropTypeGun', (), {})(), NAME='Healer')),
            (201, types.SimpleNamespace(PROP_TYPE=type('HormoneMedicine', (), {})(), NAME='Hormone Gun')),
            (202, types.SimpleNamespace(PROP_TYPE=type('InstantMedicine', (), {})(), NAME='Medkit')),
            (203, types.SimpleNamespace(PROP_TYPE=type('PropTypeBullet', (), {})(), NAME='Healer Ammo')),
            (204, types.SimpleNamespace(PROP_TYPE=type('GentleMedicine', (), {})(), NAME='Sports Drink')),
        ]
        shared_pkg.properties = props
        with tempfile.TemporaryDirectory() as directory, patch.dict(
                sys.modules, {'BigWorld': bigworld, 'shared': shared_pkg, 'shared.properties': props}):
            values = ['0'] * 100
            values[42] = str(time.time())
            values[74] = '1'
            values[75] = '100'
            (Path(directory) / 'aim_cfg.txt').write_text(' '.join(values), encoding='ascii')
            (Path(directory) / '.loot_select.txt').write_text('201\n202\n203\n', encoding='ascii')
            scope = {'_POSEIDON_DIR': directory,
                     '_pb_w2s_get': lambda: (1, lambda pos: (pos.x / 100, 0.5))}
            exec(compile(source, str(SCRIPT), 'exec'), scope)
            catalog = (Path(directory) / '.loot_catalog.txt').read_text()
            self.assertIn('1 200|Healer', catalog)
            self.assertIn('4 201|Hormone Gun', catalog)
            self.assertIn('4 202|Medkit', catalog)
            self.assertIn('2 203|Healer Ammo', catalog)
            self.assertIn('4 204|Sports Drink', catalog)
            rows = (Path(directory) / '.loot_data.txt').read_text().splitlines()
            self.assertEqual([int(r.split()[0]) for r in rows[1:]], [4, 4, 2])


if __name__ == '__main__':
    unittest.main()
