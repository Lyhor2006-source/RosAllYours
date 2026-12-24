# X-Ray during recording

X-Ray uses the original native body shader. Hide Overlay in Recordings applies
to the menu and ESP overlay only; it no longer disables or substitutes native
X-Ray during recording. Native X-Ray color is also visible in saved screenshots
and videos because it is part of the game's image.

The bone-based body silhouette has been removed. X-Ray no longer forces
Skeleton ESP data collection. The screenshot hooks that paused native X-Ray
have also been removed.

Config slot 68 follows X-Ray alone. Slots and the 100-value protocol remain
unchanged; the removed overlay path's slot 69 stays zero.

Run host checks with Python 3 and a C++17 compiler:

```sh
python -m unittest discover -s tests -p 'test_*.py' -v
python -m py_compile python/0xposeidon_hariki.py
```

All 28 host tests passed. The production C++ serializer is checked across every
X-Ray, Hide, and recording on/off combination. Python checks verify X-Ray sync
is not paused and screenshot functions are left alone. These checks do not
observe native shader execution or captures on an iOS device.

Regenerate the encrypted Python payload with the existing key, then rebuild
and install the dylib through `.github/workflows/build.yml`. This Windows host
has not built or run the updated iOS dylib.
