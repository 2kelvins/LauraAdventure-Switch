"""Embed the 14 original and one supplied crouching hoverboard poses and align their wheel contact points."""
from itertools import groupby
from pathlib import Path
from zipfile import ZipFile
from png_pixels import decode

lines = ['#pragma once']
pivots = []
hubs = [(105,185),(105,185),(85,185),(66,185),(137,185),(142,184),(90,185),(77,185),(75,185),(75,185),(92,181),(56,182),(106,181),(94,181),(83,185)]
with ZipFile('assets/hoverboard.zip') as archive:
    names = sorted(n for n in archive.namelist() if n.endswith('.png'))
    assert [n[:2] for n in names] == [f'{i:02}' for i in range(1, 15)]
    names.append("15_abaixada.png")
    for i, name in enumerate(names):
        width, height, pixels = decode(archive.read(name) if i<14 else Path("assets/hoverboard_crouch.png").read_bytes())
        assert (width, height) == (190, 200)
        bottom = max(j // width for j, p in enumerate(pixels) if p[3] > 127) + 1
        wheels = [j % width for j in range((bottom - 19) * width, bottom * width)
                  if pixels[j][3] > 127]
        pivots.append(f'{{{(min(wheels) + max(wheels) + 1) // 2},{bottom}}}')
        hx, hy = hubs[i]
        wheel = [pixels[(hy-10+y)*width+hx-10+x] if (x-9.5)**2+(y-9.5)**2<90 else (0,0,0,0)
                 for y in range(20) for x in range(20)]
        wheel_runs = ('{0x%08x,%d}' % (int.from_bytes(bytes(rgba), 'big'), sum(1 for _ in group))
                      for rgba, group in groupby(wheel))
        lines.append('static const TerrainRun wheelRuns%d[]={%s};' % (i, ','.join(wheel_runs)))
        lines.append('static const TerrainAsset wheelAsset%d={20,20,wheelRuns%d,int(sizeof(wheelRuns%d)/sizeof(TerrainRun))};' % (i,i,i))
        runs = ('{0x%08x,%d}' % (int.from_bytes(bytes(rgba), 'big'), sum(1 for _ in group))
                for rgba, group in groupby(pixels))
        lines.append('static const TerrainRun hoverRuns%d[]={%s};' % (i, ','.join(runs)))
        lines.append('static const TerrainAsset hoverAsset%d={%d,%d,hoverRuns%d,int(sizeof(hoverRuns%d)/sizeof(TerrainRun))};'
                     % (i, width, height, i, i))
lines.append('static const TerrainAsset* const hoverAssets[]={%s};'
             % ','.join(f'&hoverAsset{i}' for i in range(15)))
lines.append('static constexpr int hoverPivot[][2]={%s};' % ','.join(pivots))
lines.append('static const TerrainAsset* const hoverWheelAssets[]={%s};' % ','.join(f'&wheelAsset{i}' for i in range(15)))
lines.append('static constexpr int hoverHub[][2]={%s};' % ','.join('{%d,%d}' % h for h in hubs))
Path('source/hoverboard_generated.h').write_text('\n'.join(lines) + '\n')
