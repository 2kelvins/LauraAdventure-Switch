"""Embed the car and Grandpa's edited PNG poses, in scene order."""
from itertools import groupby
from pathlib import Path
import zipfile
from png_pixels import decode

poses = ["vovo/parado_01", "vovo/parado_02", "vovo/chamando_01",
         "vovo/chamando_02", "vovo/chamando_03", "vovo/abrindo_porta",
         "vovo/abaixando", "ka/fechado", "ka/porta_aberta", "ka/com_vovo"]

def emit(name, w, h, pixels):
    runs = []
    for pixel, group in groupby(pixels):
        rgba = int.from_bytes(bytes(pixel), "big")
        runs.append("{0x%08x,%d}" % (rgba, sum(1 for _ in group)))
    return ("static const TerrainRun travelRuns%s[]={%s};\n"
            "static const TerrainAsset %s={%d,%d,travelRuns%s,%d};"
            % (name, ",".join(runs), name, w, h, name, len(runs)))

lines = ["#pragma once"]
with zipfile.ZipFile("assets/embarque.zip") as archive:
    for i, path in enumerate(poses):
        w, h, pixels = decode(archive.read(path + ".png"))
        lines.append(emit("travel%d" % i, w, h, pixels))
    # Rotate only the hubcaps from the occupied Ka. The tires stay registered.
    for i, cx in enumerate((92, 307), len(poses)):
        wheel = [pixels[(166+y)*w+cx+x] if x*x+y*y <= 18*18 else (0,0,0,0)
                 for y in range(-18,19) for x in range(-18,19)]
        lines.append(emit("travel%d" % i, 37, 37, wheel))
lines.append("static const TerrainAsset* const travelAssets[]={" +
             ",".join("&travel%d" % i for i in range(len(poses)+2)) + "};")
Path("source/travel_generated.h").write_text("\n".join(lines))
