#!/usr/bin/env python3
"""Writes src/data/tilesets/companion.h: the Hoenn maps' tilesets in FireRed's numbering.

Companion apps that redraw the map around the screen (PokeDaisy's EXPAND) know one kind of
layout per game, and this build has two: Kanto's have 640 metatiles in the primary tileset,
Hoenn's 512. For each pair of tilesets a Hoenn layout uses, this makes one table with both
halves back to back, and two tilesets that cut it at 640. The layouts point at them with
companionPrimary / companionSecondary; the game itself never reads them.

    make_companion_tilesets.py <layouts.json> <tilesets/headers.h> <tilesets/metatiles.h> <out>
"""
import json
import os
import re
import sys

METATILE_BYTES = 24     # three layers of 2x2 tiles, 16 bits each
EMERALD_PRIMARY = 512
FRLG_PRIMARY = 640


def main(layouts, headers, metatiles, out):
    pairs = set()
    for layout in json.load(open(layouts, encoding="utf-8"))["layouts"]:
        if layout and (layout.get("layout_version") or "frlg") == "frlg" and layout.get("layout_format") == "emerald" \
                and os.path.exists(layout["border_filepath"]):
            pairs.add((layout["primary_tileset"], layout["secondary_tileset"]))

    # The FireRed half of both files comes first, so the first definition is the one this build uses.
    tilesets, paths = {}, {}
    for m in re.finditer(r"const struct Tileset (\w+) =\s*\{(.*?)\n\};", open(headers, encoding="utf-8").read(), re.S):
        tilesets.setdefault(m[1], dict(re.findall(r"\.(\w+) = (\w+)", m[2])))
    for m in re.finditer(r'const u16 (\w+)\[\] = INCBIN_U16\("([^"]+)"\)', open(metatiles, encoding="utf-8").read()):
        paths.setdefault(m[1], m[2])

    text = ["// Made by tools/companion_tilesets/make_companion_tilesets.py. Don't edit it by hand.", "", "#if IS_FRLG", ""]
    for primary, secondary in sorted(pairs):
        for name in (primary, secondary):
            if name not in tilesets:
                sys.exit(f"make_companion_tilesets: no tileset {name} in {headers}")
        one, two = paths[tilesets[primary]["metatiles"]], paths[tilesets[secondary]["metatiles"]]
        size = os.path.getsize(one)
        if size > EMERALD_PRIMARY * METATILE_BYTES:
            sys.exit(f"make_companion_tilesets: {one} has more than {EMERALD_PRIMARY} metatiles")
        name = primary.replace("gTileset_", "") + "_" + secondary.replace("gTileset_", "")
        text += ["static const struct",
                 "{",
                 f"    u16 primary[{EMERALD_PRIMARY} * NUM_TILES_PER_METATILE];",
                 "    u16 secondary[];",
                 f"}} sCompanionMetatiles_{name} =",
                 "{",
                 f'    .primary = INCBIN_U16("{one}"),',
                 f'    .secondary = INCBIN_U16("{two}"),',
                 "};", ""]
        for half, source, start in (("Primary", tilesets[primary], "0"),
                                    ("Secondary", tilesets[secondary], f"{FRLG_PRIMARY} * NUM_TILES_PER_METATILE")):
            text += [f"const struct Tileset gCompanion{half}_{name} =",
                     "{",
                     f"    .isCompressed = {source['isCompressed']},",
                     f"    .isSecondary = {source['isSecondary']},",
                     f"    .tiles = {source['tiles']},",
                     f"    .palettes = {source['palettes']},",
                     f"    .metatiles = (const u16 *)&sCompanionMetatiles_{name} + {start},",
                     f"    .metatileAttributes = {source['metatileAttributes']},",
                     "};", ""]
    text += ["#endif // IS_FRLG", ""]
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(text))


if __name__ == "__main__":
    main(*sys.argv[1:])
