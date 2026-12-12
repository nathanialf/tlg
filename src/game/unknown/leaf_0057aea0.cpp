/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_entry0057aea0.h"

/* derived names: a table of 65 records of 0x38 bytes (tlg_game_entry0057aea0.h), each holding
 * at +0x24 the inverse of a time shared by the whole table; two of them sit at
 * +0x41a0 and +0x4fd8 of Object016ab5d0, built by FUN_0135a170 and given
 * 0.15 and 0.2 by its constructor (0x54a1cd, 0x54a1dd). The records come in
 * two blocks of 26, each made by an out-of-line constructor (FUN_0135a690),
 * and one of 13 made in line (leaf_0135a170.cpp). */

/* The record's constructor, in the order the base stores the words (+0x0, +0x2c, +0x34, +0x8,
 * ...): the zeros apart from one another, so no run of them becomes a memset. */
Entry0057aea0::Entry0057aea0(float value)
{
    unknown0 = value;
    unknown2c = 0.0f;
    unknown34 = 0.0f;
    unknown8 = 0;
    unknown10[0] = -1;
    unknownc = 0.0f;
    unknown10[1] = -1;
    unknown10[2] = -1;
    unknown10[3] = -1;
    unknown20 = 0;
    unknown28 = 0;
    inverse24 = 0.0f;
    unknown30 = 0;
}

/* FUN_0057aea0: every record's inverse set to 1 / time, or 0 for a time of 0 */
// NONMATCHING: 1184 bytes for 587 (round 1764C, single unit, 2 compiles): the base stores the last
// 13 records first, each the select (`vcmpneqss; vandps` of 1 / time), then one loop of two passes
// 0x5b0 apart with the test inside it (`vucomiss; je` at 0x57af30): 16 stores in each arm, then 10 of
// the select. Here the last 13 come first too (this order), but the test is hoisted out of everything:
// two straight copies of all 65 stores. With the pairs first (the order before this round) 711 bytes.
// Lead: what keeps the test inside the pair's loop for 16 of its 26 records (a loop of 26 over one
// pair whose first 16 stores keep the branch: the conversion to selects stops at a count).
void Table0057aea0::setTime(float time)
{
    for (int i = 0; i < 13; ++i) {
        if (time != 0.0f)
            last[i].inverse24 = 1.0f / time;
        else
            last[i].inverse24 = 0.0f;
    }
    for (int b = 0; b < 2; ++b) {
        for (int i = 0; i < 13; ++i) {
            if (time != 0.0f)
                pairs[b].first[i].inverse24 = 1.0f / time;
            else
                pairs[b].first[i].inverse24 = 0.0f;
        }
        for (int i = 0; i < 13; ++i) {
            if (time != 0.0f)
                pairs[b].second[i].inverse24 = 1.0f / time;
            else
                pairs[b].second[i].inverse24 = 0.0f;
        }
    }
}
