"""Embed all ten supplied jetski poses without changing their pixels."""
from itertools import groupby
from pathlib import Path
import zipfile
from png_pixels import decode
lines=['#pragma once']
with zipfile.ZipFile('assets/jetski.zip') as z:
 names=sorted(n for n in z.namelist() if n.endswith('.png'))
 assert len(names)==10
 for i,name in enumerate(names):
  w,h,pixels=decode(z.read(name))
  runs=['{0x%08x,%d}'%(int.from_bytes(bytes(p),'big'),sum(1 for _ in g)) for p,g in groupby(pixels)]
  lines+=['static const TerrainRun jetskiRuns%d[]={%s};'%(i,','.join(runs)), 'static const TerrainAsset jetskiAsset%d={%d,%d,jetskiRuns%d,%d};'%(i,w,h,i,len(runs))]
lines+=['static const TerrainAsset* const jetskiAssets[]={'+','.join('&jetskiAsset%d'%i for i in range(10))+'};']
Path('source/jetski_generated.h').write_text('\n'.join(lines))
