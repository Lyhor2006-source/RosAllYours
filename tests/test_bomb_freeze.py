"""Host smoke check for the v155 thrown-bomb runtime script."""

from pathlib import Path
import sys
import tempfile
import time
import types
import unittest
from unittest.mock import patch


SCRIPT = Path(__file__).resolve().parents[1] / 'src' / 'BombFreezeScript.inc'


class BombFreezeTests(unittest.TestCase):
    def test_spawn_freeze_effect_suppression_and_disable(self):
        source = SCRIPT.read_text(encoding='utf-8')
        source = source.split('R"POSEIDON_BOMB(\n', 1)[1].rsplit('\n)POSEIDON_BOMB"', 1)[0]

        class Vector3:
            def __init__(self, x, y, z):
                self.x, self.y, self.z = x, y, z

        calls = []

        class iDtsExplode:
            def doExplode(self):
                calls.append('base-doExplode')

            def onExploded(self):
                calls.append('base-onExploded')

            def damageCheck(self):
                calls.append('base-damageCheck')

            def stopEffect(self):
                calls.append('base-stopEffect')

        class iDtsMultipleExplode:
            def doExplode(self):
                calls.append('multiple-doExplode')

            def stopEffect(self):
                calls.append('multiple-stopEffect')

        class DtsBombSummonEntity(iDtsExplode):
            def __init__(self):
                self.throwPos = Vector3(3, 4, 5)
                self.gameObject = types.SimpleNamespace(
                    transform=types.SimpleNamespace(position=Vector3(0, 0, 0)))
                self._motor = None

        for method in ('initMotor', 'onMotorHit', 'onMotorTimeOut',
                       'onMotorTouchGround', 'onMotorTouchBreakElement',
                       'doExploedAndNotifyServer', 'doExplode', 'onExploded',
                       'damageFlowControl', 'damageCheck', 'loadSfx',
                       'loadFlashSfx', 'bindBombEffect'):
            def original(self, *args, _method=method, **kwargs):
                calls.append(_method)
            setattr(DtsBombSummonEntity, method, original)

        class DtsBombCarrierSummonEntity(DtsBombSummonEntity):
            def initMotor(self):
                calls.append('carrier-initMotor')

            def _delayExplode(self):
                calls.append('carrier-delay')

        callbacks = []
        bigworld = types.ModuleType('BigWorld')
        bigworld.entities = {}
        bigworld.callback = lambda delay, fn: callbacks.append(fn)
        libclaudia = types.ModuleType('libclaudia')
        libclaudia.Vector3 = Vector3
        bomb_module = types.ModuleType('entities.DtsBombSummonEntity')
        bomb_module.DtsBombSummonEntity = DtsBombSummonEntity
        carrier_module = types.ModuleType('entities.DtsBombCarrierSummonEntity')
        carrier_module.DtsBombCarrierSummonEntity = DtsBombCarrierSummonEntity
        explode_module = types.ModuleType('entities.iDtsExplode')
        explode_module.iDtsExplode = iDtsExplode
        multiple_module = types.ModuleType('entities.iDtsMultipleExplode')
        multiple_module.iDtsMultipleExplode = iDtsMultipleExplode

        with tempfile.TemporaryDirectory() as directory:
            config = Path(directory) / 'aim_cfg.txt'

            def write_config(enabled, timestamp=None):
                values = [0.] * 100
                values[42] = time.time() if timestamp is None else timestamp
                values[72] = float(enabled)
                config.write_text(' '.join(str(v) for v in values), encoding='ascii')

            write_config(False)
            modules = {'BigWorld': bigworld, 'libclaudia': libclaudia,
                       bomb_module.__name__: bomb_module,
                       carrier_module.__name__: carrier_module,
                       explode_module.__name__: explode_module,
                       multiple_module.__name__: multiple_module}
            namespace = {'_POSEIDON_DIR': directory}
            with patch.dict(sys.modules, modules):
                exec(compile(source, str(SCRIPT), 'exec'), namespace)
                bomb = DtsBombSummonEntity()
                bomb.initMotor()
                self.assertEqual(calls, ['initMotor'])

                explosion = iDtsExplode()
                explosion.explodeSfx = types.SimpleNamespace(Stop=lambda: calls.append('sfx-stop'))
                explosion.explodeSubSfx = []
                bigworld.entities[2] = explosion

                write_config(True)
                callbacks.pop(0)()
                self.assertEqual(namespace['_PB_BOMB_STATE']['enabled'], True)
                self.assertIn('sfx-stop', calls)
                self.assertIn('base-stopEffect', calls)
                self.assertEqual(len(namespace['_PB_BOMB_STATE']['classes']), 4)
                self.assertEqual(namespace['_PB_BOMB_STATE']['visible_effects'], 1)
                calls[:] = ['initMotor']
                explosion.doExplode()
                iDtsMultipleExplode().doExplode()
                self.assertEqual(calls, ['initMotor'])
                bomb.initMotor()
                self.assertEqual((bomb.gameObject.transform.position.x,
                                  bomb.gameObject.transform.position.y,
                                  bomb.gameObject.transform.position.z), (3, 4, 5))
                for method in ('onMotorHit', 'onMotorTimeOut', 'onMotorTouchGround',
                               'doExploedAndNotifyServer', 'doExplode', 'onExploded',
                               'damageCheck', 'loadSfx', 'loadFlashSfx',
                               'bindBombEffect'):
                    getattr(bomb, method)()
                self.assertEqual(calls, ['initMotor'])

                carrier = DtsBombCarrierSummonEntity()
                carrier.initMotor()
                carrier._delayExplode()
                self.assertEqual(calls, ['initMotor'])

                class Motor:
                    stopped = 0
                    def Stop(self):
                        self.stopped += 1

                moving = DtsBombSummonEntity()
                moving._motor = Motor()
                bigworld.entities[1] = moving
                callbacks.pop(0)()
                callbacks.pop(0)()
                self.assertEqual(moving._motor.stopped, 1)

                write_config(False)
                callbacks.pop(0)()
                bomb.onMotorHit()
                carrier.initMotor()
                explosion.doExplode()
                self.assertEqual(calls, ['initMotor', 'onMotorHit', 'carrier-initMotor',
                                         'base-doExplode'])

                write_config(True, time.time() - 10)
                callbacks.pop(0)()
                self.assertFalse(namespace['_PB_BOMB_STATE']['enabled'])


if __name__ == '__main__':
    unittest.main()
