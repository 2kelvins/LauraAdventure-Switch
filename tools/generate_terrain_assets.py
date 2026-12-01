#!/usr/bin/env python3
"""Embed repeatable stage-one PNG textures into the NRO (no runtime files)."""
import zipfile
from pathlib import Path
from png_pixels import decode
names=["reboco_verde","reboco_areia","reboco_rosa","reboco_azul","telha_terracota","pedra_muro","calcada_lajotas","tijolo_aparente","concreto"]
out=['#pragma once','#include <cstdint>','struct TerrainRun {uint32_t rgba; uint32_t count;};','struct TerrainAsset {int w,h; const TerrainRun* runs; int count;};']
with zipfile.ZipFile("Laura_Adventure_Texturas_Fase1_V1.zip") as z:
    for idx,name in enumerate(names):
        matches=[p for p in z.namelist() if p.split("/")[-1].lower()==name+".png"]
        if len(matches)!=1: raise RuntimeError("Texture missing or ambiguous: "+name)
        w,h,pixels=decode(z.read(matches[0]))
        runs=[]
        for rgba in pixels:
            v=(rgba[0]<<24)|(rgba[1]<<16)|(rgba[2]<<8)|rgba[3]
            if runs and runs[-1][0]==v: runs[-1]=(v,runs[-1][1]+1)
            else: runs.append((v,1))
        out.append("static const TerrainRun terrain_runs_%d[]={%s};"%(idx,",".join("{0x%08x,%d}"%x for x in runs)))
        out.append("static const TerrainAsset terrain_asset_%d={%d,%d,terrain_runs_%d,%d};"%(idx,w,h,idx,len(runs)))
out.append("static const TerrainAsset* const terrain_assets[]={"+",".join("&terrain_asset_%d"%i for i in range(len(names)))+"};")
Path("source/terrain_assets_generated.h").write_text("\n".join(out)+"\n")
print("Generated",len(names),"terrain textures")
