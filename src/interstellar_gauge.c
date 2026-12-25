#include "global.h"
#include "event_data.h"
#include "interstellar_gauge.h"
#include "constants/flags.h"
#include "constants/vars.h"

// Both the bag and field message windows hold two lines of FONT_NORMAL.
static const u8 sText_Oak[] = _("The needle is still.\nFind PROF. OAK in his PALLET lab.{PAUSE_UNTIL_PRESS}");
static const u8 sText_Brock[] = _("The needle points north.\nFind BROCK beyond VIRIDIAN FOREST.{PAUSE_UNTIL_PRESS}");
static const u8 sText_Misty[] = _("Head east through MT. MOON.\nFind MISTY's gym in CERULEAN.{PAUSE_UNTIL_PRESS}");
static const u8 sText_Steven[] = _("Two badges. Find STEVEN on\nCERULEAN's west bank for passage.{PAUSE_UNTIL_PRESS}");
static const u8 sText_KantoGate[] = _("A passage to HOENN is open.\nEnter the RIFT CHAMBER portal.{PAUSE_UNTIL_PRESS}");
static const u8 sText_Birch[] = _("Home. Find PROF. BIRCH beside\nthe rift in SLATEPORT.{PAUSE_UNTIL_PRESS}");
static const u8 sText_Wattson[] = _("Something drinks MAUVILLE's power.\nFind WATTSON, up ROUTE 110.{PAUSE_UNTIL_PRESS}");
static const u8 sText_NewMauville[] = _("Lift in MAUVILLE GYM, then follow\nthe cable in NEW MAUVILLE.{PAUSE_UNTIL_PRESS}");
static const u8 sText_Pass[] = _("Ride ROUTE 112's CABLE CAR up.\nFind FLANNERY on MT. CHIMNEY.{PAUSE_UNTIL_PRESS}");
static const u8 sText_Chimney[] = _("Find FLANNERY at MT. CHIMNEY's\nwest overlook.{PAUSE_UNTIL_PRESS}");
static const u8 sText_Flannery[] = _("FLANNERY is back in LAVARIDGE GYM.\nChallenge her for badge four.{PAUSE_UNTIL_PRESS}");
static const u8 sText_PillarRival[] = _("SLATEPORT's harbor launch sails\nto your rival at SKY PILLAR.{PAUSE_UNTIL_PRESS}");
static const u8 sText_Rayquaza[] = _("Climb SKY PILLAR. Catch or defeat\nRAYQUAZA to still the storm.{PAUSE_UNTIL_PRESS}");
static const u8 sText_Act2Complete[] = _("Act 2 is complete. Save your journey.\nYour save will carry into Act 3.{PAUSE_UNTIL_PRESS}");
static const u8 sText_RayquazaRematch[] = _("Act 2 is complete. RAYQUAZA awaits\nat SKY PILLAR for an optional catch.{PAUSE_UNTIL_PRESS}");

const u8 *Interstellar_GetRiftGaugeHint(void)
{
    u32 state = VarGet(VAR_INTERSTELLAR_STATE);

    // Cleansing by KO also completes an act. Never require a Vault catch
    // to point onward, and never change story progress when reading a hint.
    if (state >= 15)
        return FlagGet(FLAG_INTERSTELLAR_RAYQUAZA_CAUGHT) ? sText_Act2Complete : sText_RayquazaRematch;
    if (state >= 14)
        return FlagGet(FLAG_INTERSTELLAR_RIVAL_SKYPILLAR_DONE) ? sText_Rayquaza : sText_PillarRival;
    if (state >= 13)
        return sText_Flannery;
    if (state >= 12)
        return FlagGet(FLAG_INTERSTELLAR_WRONG_RIVAL_DONE) ? sText_Chimney : sText_Pass;
    if (state >= 10)
        return sText_NewMauville;
    if (state >= 9)
        return sText_Wattson;
    if (state == 8)
        return sText_Birch;
    if (state == 7)
        return sText_KantoGate;
    if (state < 6)
        return sText_Oak;
    if (!FlagGet(FLAG_BADGE01_GET))
        return sText_Brock;
    if (!FlagGet(FLAG_BADGE02_GET))
        return sText_Misty;
    return sText_Steven;
}
