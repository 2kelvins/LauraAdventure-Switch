"""Embed the supplied, unmodified 149x168 dance frames (no Pillow dependency)."""
from itertools import groupby
from pathlib import Path
import zipfile
from png_pixels import decode
names=['espera_01','espera_02','errou']+[f'passo_{i:02}' for i in range(1,8)]+[f'abaixando_{i:02}' for i in range(1,6)]+[f'pose_{i:02}' for i in range(1,12) if i!=9]+['concluiu_01','concluiu_02']
lines=['#pragma once']
with zipfile.ZipFile('assets/dance.zip') as z:
 for i,name in enumerate(names):
  w,h,pixels=decode(z.read(name+'.png'))
  runs=['{0x%08x,%d}'%(int.from_bytes(bytes(p),'big'),sum(1 for _ in g)) for p,g in groupby(pixels)]
  lines += ['static const TerrainRun danceRuns%d[]={%s};'%(i,','.join(runs)), 'static const TerrainAsset danceAsset%d={%d,%d,danceRuns%d,%d};'%(i,w,h,i,len(runs))]
lines+=['static const TerrainAsset* const danceAssets[]={'+','.join('&danceAsset%d'%i for i in range(len(names)))+'};']
Path('source/dance_generated.h').write_text('\n'.join(lines))
