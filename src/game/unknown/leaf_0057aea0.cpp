/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a table of 65 records of 0x38 bytes, each holding at +0x24
 * the inverse of a time shared by the whole table; two of them sit at
 * +0x41a0 and +0x4fd8 of Object016ab5d0, built by FUN_0135a170 and given
 * 0.15 and 0.2 by its constructor (0x54a1cd, 0x54a1dd). The records come in
 * two blocks of 26, each made by an out-of-line constructor (FUN_0135a690),
 * and one of 13 made in line. A record's constructor clears every word but
 * +0x4 and sets the four at +0x10 to -1, in the order the base stores them
 * (+0x0, +0x2c, +0x34, +0x8, ...): the zeros apart from one another, so no
 * run of them becomes a memset. Only +0x24 is traced. */
struct Entry0057aea0 /* derived name */
{
    Entry0057aea0()
    {
        unknown0 = 0;
        unknown2c = 0;
        unknown34 = 0;
        unknown8 = 0;
        unknownc = 0;
        unknown10[0] = -1;
        unknown10[1] = -1;
        unknown10[2] = -1;
        unknown10[3] = -1;
        unknown20 = 0;
        unknown28 = 0;
        inverse24 = 0.0f;
        unknown30 = 0;
    }

    int unknown0;     /* +0x0 */
    int unknown4;     /* +0x4: not set by the constructor */
    int unknown8;     /* +0x8 */
    int unknownc;     /* +0xc */
    int unknown10[4]; /* +0x10 */
    int unknown20;    /* +0x20 */
    float inverse24;  /* +0x24 */
    int unknown28;    /* +0x28 */
    int unknown2c;    /* +0x2c */
    int unknown30;    /* +0x30 */
    int unknown34;    /* +0x34 */
};

/* derived names: two rows of 13 records, made out of line (FUN_0135a690,
 * each row's loop unrolled in it) */
struct EntryPair0057aea0 /* derived name */
{
    Entry0057aea0 first[13];  /* +0x0 */
    Entry0057aea0 second[13]; /* +0x2d8 */
};

struct Table0057aea0 /* derived name */
{
    Table0057aea0();

    void setTime(float time); /* derived name */

    EntryPair0057aea0 pairs[2]; /* +0x0 */
    Entry0057aea0 last[13];     /* +0xb60 */
};

/* FUN_0135a170 */
// NONMATCHING: 1372 bytes for 1311 (round 1435S, single unit): the two calls (the pair's constructor,
// FUN_0135a690, not inlined) and the 13 records in line are the base's, each record's stores in the
// base's order. Left: the four -1 words are one memset here (MemCpyOpt; a non-zero memset lowers to two
// qword stores) where the base stores one `vmovdqu` of all-ones (the SLP vectorizer's), and +0x8/+0xc
// merge into one qword (the base keeps every zero a dword). Measured: with +0xc a float and the first -1
// stored before it, the -1 words become the base's vector store but the rows' loops no longer unroll
// before the inliner (the pair's constructor is inlined, 2272 bytes): the source of the vector is open.
// The pair's constructor would need FUN_0135a690's row renamed to its symbol.
Table0057aea0::Table0057aea0() {}

/* FUN_0057aea0: every record's inverse set to 1 / time, or 0 for a time of 0 */
// NONMATCHING: 0/72, 84 bytes vs 587: the base runs the last 13 records first as selects
// (`vcmpneqss; vandps`), then a loop of two blocks of 26 records with the test inside (16 stores
// per arm, 10 of the phi after); the build kept one rolled loop over an array of 65 (round 1010B).
// Round 1435S gave the table the constructor's layout (two pairs of 13-record rows, then 13 records);
// this body follows it and is not compiled against the base since.
void Table0057aea0::setTime(float time)
{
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
    for (int i = 0; i < 13; ++i) {
        if (time != 0.0f)
            last[i].inverse24 = 1.0f / time;
        else
            last[i].inverse24 = 0.0f;
    }
}
