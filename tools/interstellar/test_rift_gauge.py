#!/usr/bin/env python3
"""Run the real Gauge selector on the host with an in-memory flag/var store.

Uses the game's actual constants in both build modes; no emulator is needed.
UI rendering and the handout scripts still need an in-emulator smoke test.
Run from any directory: python3 tools/interstellar/test_rift_gauge.py
"""
from pathlib import Path
import subprocess
import tempfile
import ast
import re

ROOT = Path(__file__).resolve().parents[2]

GLOBAL = r'''
#ifndef TEST_GLOBAL_H
#define TEST_GLOBAL_H
#include <stdint.h>
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint32_t bool32;
#define TRUE 1
#define FALSE 0
#define _(text) text
#endif
'''

HARNESS = r'''
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "global.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/items.h"
#include "interstellar_gauge.h"

static u16 storyState;
static u8 flags[0x1000];
static unsigned cases;

u16 VarGet(u16 id)
{
    assert(id == VAR_INTERSTELLAR_STATE);
    return storyState;
}

bool32 FlagGet(u16 id)
{
    assert(id > 0 && id < sizeof(flags));
    return flags[id];
}

static void Check(u16 state, const char *expected)
{
    u8 savedFlags[sizeof(flags)];
    storyState = state;
    memcpy(savedFlags, flags, sizeof(flags));
    const char *hint = (const char *)Interstellar_GetRiftGaugeHint();
    if (strstr(hint, expected) == NULL)
    {
        fprintf(stderr, "State %u: expected '%s', got '%s'\n", state, expected, hint);
        assert(0);
    }
    assert(storyState == state);
    assert(memcmp(savedFlags, flags, sizeof(flags)) == 0);
    assert(strstr(hint, "{PAUSE_UNTIL_PRESS}") != NULL);
    cases++;
}

int main(void)
{
    // Appending the Gauge must not increase the save block's item flag array.
    _Static_assert(ITEM_RIFT_GAUGE == 874, "Existing item ids must not shift");
    _Static_assert((ITEMS_COUNT + 7) / 8 == (ITEM_RIFT_GAUGE + 7) / 8,
                   "Gauge changed the saved item flag array size");

    Check(0, "PROF. OAK");
    Check(5, "PROF. OAK");
    Check(6, "BROCK");
    flags[FLAG_BADGE01_GET] = TRUE;
    Check(6, "MISTY");
    flags[FLAG_BADGE02_GET] = TRUE;
    Check(6, "STEVEN");

    // Catch and KO both lead forward; neither is a mandatory collection gate.
    for (unsigned caught = 0; caught < 2; caught++)
    {
        flags[FLAG_INTERSTELLAR_MEWTWO_CAUGHT] = caught;
        Check(7, "passage to HOENN is open");
        Check(8, "PROF. BIRCH");
        Check(9, "Find WATTSON");
    }

    Check(10, "Lift in MAUVILLE GYM");
    Check(11, "NEW MAUVILLE");
    Check(12, "CABLE CAR up");
    flags[FLAG_INTERSTELLAR_WRONG_RIVAL_DONE] = TRUE;
    Check(12, "west overlook");
    Check(13, "LAVARIDGE GYM");

    // The cable car permits the crater scene before the optional pass rival.
    flags[FLAG_INTERSTELLAR_WRONG_RIVAL_DONE] = FALSE;
    Check(13, "LAVARIDGE GYM");
    Check(14, "harbor launch");
    flags[FLAG_INTERSTELLAR_RIVAL_SKYPILLAR_DONE] = TRUE;
    Check(14, "Catch or defeat");
    Check(15, "Act 2 is complete");
    Check(15, "optional catch");
    flags[FLAG_INTERSTELLAR_RAYQUAZA_CAUGHT] = TRUE;
    Check(15, "will carry into Act 3");

    printf("Rift Gauge: %u progression/read-only/save-layout checks passed\n", cases);
}
'''


def main():
    # Measure every message using the game's real character map/font widths.
    widths_source = (ROOT / "src/fonts.c").read_text()
    widths_body = widths_source.split("gFontNormalLatinGlyphWidths[] = {", 1)[1].split("}", 1)[0]
    widths = [int(value) for value in re.findall(r"\d+", widths_body)]
    charmap = {}
    for line in (ROOT / "charmap.txt").read_text().splitlines():
        match = re.match(r"'((?:\\.|[^'])*)'\s*=\s*([0-9A-Fa-f]{2})\s*$", line)
        if match:
            charmap[ast.literal_eval("'" + match[1] + "'")] = int(match[2], 16)
    messages = re.findall(r'static const u8 (sText_\w+)\[\] = _\(("(?:[^"\\]|\\.)*")\);',
                          (ROOT / "src/interstellar_gauge.c").read_text())
    assert len(messages) == 15
    for name, literal in messages:
        lines = ast.literal_eval(literal).removesuffix("{PAUSE_UNTIL_PRESS}").split("\n")
        assert len(lines) <= 2, f"{name}: more than two lines"
        for line in lines:
            pixels = sum(widths[charmap[char]] for char in line)
            assert pixels <= 208, f"{name}: {pixels}px exceeds the message window"
    print(f"Layout: {len(messages)} messages fit two lines and 208 pixels")
    with tempfile.TemporaryDirectory(prefix="interstellar-gauge-") as directory:
        temp = Path(directory)
        (temp / "global.h").write_text(GLOBAL)
        (temp / "event_data.h").write_text(
            '#include "global.h"\nu16 VarGet(u16 id);\nbool32 FlagGet(u16 id);\n'
        )
        (temp / "harness.c").write_text(HARNESS)
        for game, is_frlg in (("FIRERED", 1), ("EMERALD", 0)):
            binary = temp / game.lower()
            subprocess.run([
                "cc", "-std=gnu17", "-Wall", "-Wextra", "-Werror",
                f"-D{game}", f"-DIS_FRLG={is_frlg}",
                "-iquote", str(temp), "-iquote", str(ROOT / "include"),
                str(ROOT / "src/interstellar_gauge.c"), str(temp / "harness.c"),
                "-o", str(binary),
            ], check=True)
            print(f"{game}: ", end="", flush=True)
            subprocess.run([str(binary)], check=True)


if __name__ == "__main__":
    main()
