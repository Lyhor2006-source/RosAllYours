"""Host smoke check for v155 Gun Scale runtime integration."""

from pathlib import Path
import json
import sys
import tempfile
import time
import types
import unittest
from unittest.mock import patch


SCRIPT = Path(__file__).resolve().parents[1] / 'src' / 'GunScaleScript.inc'


class Vector3:
    def __init__(self, x, y, z):
        self.x, self.y, self.z = x, y, z


class GunScaleTests(unittest.TestCase):
    def test_local_gun_only_and_restore(self):
        source = SCRIPT.read_text(encoding='utf-8')
        source = source.split('R"POSEIDON_GUN(\n', 1)[1].rsplit('\n)POSEIDON_GUN"', 1)[0]
        callbacks = []
        local = object()
        enemy = object()
        bigworld = types.ModuleType('BigWorld')
        bigworld.player = lambda: local
        bigworld.callback = lambda delay, fn: callbacks.append(fn)
        dts_const = types.ModuleType('dts_const')
        dts_const.DtsWeaponType = types.SimpleNamespace(Gun=1)
        globals_module = types.ModuleType('Globals')
        globals_module.player = None

        def appearance_class(name):
            class Appearance:
                def __init__(self, owner, weapon_type):
                    self.gameObject = types.SimpleNamespace(
                        entity=owner, transform=types.SimpleNamespace(localScale=Vector3(2, 3, 4)))
                    self._gunData = types.SimpleNamespace(weaponType=weapon_type)

                def Awake(self):
                    return 'awake'

                def onLoadModel(self):
                    return 'loaded'

                def doSetRail(self):
                    return 'rail'

            Appearance.__name__ = name
            return Appearance

        modules = {}
        for name in ('WeaponFPAppear', 'WeaponTPAppear', 'WeaponFPPAppear'):
            module = types.ModuleType('weapon.appearance.' + name)
            setattr(module, name, appearance_class(name))
            modules[module.__name__] = module
        modules.update(BigWorld=bigworld, dts_const=dts_const, Globals=globals_module)

        with tempfile.TemporaryDirectory() as directory, patch.dict(sys.modules, modules):
            cfg = Path(directory) / 'aim_cfg.txt'

            def config(factor, age=0):
                values = ['0'] * 100
                values[42] = str(time.time() - age)
                values[73] = str(factor)
                cfg.write_text(' '.join(values), encoding='ascii')

            config(2)
            scope = {'_POSEIDON_DIR': directory}
            exec(compile(source, str(SCRIPT), 'exec'), scope)
            self.assertEqual(len(callbacks), 1)
            gun_class = modules['weapon.appearance.WeaponFPPAppear'].WeaponFPPAppear
            own_gun = gun_class(local, 1)
            enemy_gun = gun_class(enemy, 1)
            own_grenade = gun_class(local, 2)
            for item in (own_gun, enemy_gun, own_grenade):
                self.assertEqual(item.Awake(), 'awake')
            callbacks.pop(0)()
            self.assertEqual((own_gun.gameObject.transform.localScale.x,
                              own_gun.gameObject.transform.localScale.y,
                              own_gun.gameObject.transform.localScale.z), (4, 6, 8))
            self.assertEqual(enemy_gun.gameObject.transform.localScale.x, 2)
            self.assertEqual(own_grenade.gameObject.transform.localScale.x, 2)
            callbacks.pop(0)()
            self.assertEqual(own_gun.gameObject.transform.localScale.x, 4)
            config(0.5)
            callbacks.pop(0)()
            self.assertEqual(own_gun.gameObject.transform.localScale.x, 1)
            config(1)
            callbacks.pop(0)()
            self.assertEqual(own_gun.gameObject.transform.localScale.x, 2)
            config(2, age=10)
            callbacks.pop(0)()
            self.assertEqual(own_gun.gameObject.transform.localScale.x, 2)
            state = json.loads((Path(directory) / 'gun-scale-state.json').read_text())
            self.assertGreaterEqual(state['hooked_methods'], 3)


if __name__ == '__main__':
    unittest.main()
