/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a table of 65 records of 0x38 bytes, each holding at +0x24
 * the inverse of a time shared by the whole table; two of them sit at
 * +0x41a0 and +0x4fd8 of Object016ab5d0, built by FUN_0135a170 and given
 * 0.15 and 0.2 by its constructor (0x54a1cd, 0x54a1dd). Only that field is
 * traced. */
struct Entry0057aea0 /* derived name */
{
    u8 unknown0[0x24];
    float inverse24; /* +0x24 */
    u8 unknown28[0x10];
};

struct Table0057aea0 /* derived name */
{
    Entry0057aea0 entries[65];

    void setTime(float time); /* derived name */
};

/* FUN_0057aea0: every record's inverse set to 1 / time, or 0 for a time of 0 */
// NONMATCHING: 0/72, 84 bytes vs 587: the base runs the last 13 records first as selects
// (`vcmpneqss; vandps`), then a loop of two blocks of 26 records with the test inside (16 stores
// per arm, 10 of the phi after); the build keeps one rolled loop. The constructor FUN_0135a170
// builds two 26-record blocks by a call (FUN_0135a690) and the 13 inline: the layout is likely
// two blocks of 26 and 13 records, not one array of 65 (round 1010B)
void Table0057aea0::setTime(float time)
{
    for (int i = 0; i < 65; ++i) {
        if (time != 0.0f)
            entries[i].inverse24 = 1.0f / time;
        else
            entries[i].inverse24 = 0.0f;
    }
}
