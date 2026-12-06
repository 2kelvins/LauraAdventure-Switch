"""Compile reviewed collision surfaces, independent of decorative image pixels.
Coordinates are native map pixels, sampled every 8 pixels. Edit the JSON to
change terrain. Foliage never participates in collision detection.
"""
import json
from pathlib import Path
columns=json.loads(Path('assets/reference/stage4-collision.json').read_text())
assert len(columns)==1280 and all(len(c)<=6 for c in columns)
Path('source/reference_geometry.h').write_text('#pragma once\nstatic const short referenceFloors[1280][7]={\n'+',\n'.join('{'+','.join(map(str,[len(c)]+c+[0]*(6-len(c))))+'}' for c in columns)+'\n};\n')
