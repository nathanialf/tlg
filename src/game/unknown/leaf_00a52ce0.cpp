/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2060.h"

Object016b2060::~Object016b2060()
{
    pool.shutdown();
    slot9();
}

/* derived names: the record at +0x78 of the object at 0x57c9390, as slot 11
 * reads it */
struct Mode00a52ec0 { /* derived name */
    u8 unknown0[0x9c];
    int unknown9c; /* +0x9c */
};

struct Game00a52ec0 { /* derived name */
    u8 unknown0[0x78];
    Mode00a52ec0 *unknown78; /* +0x78 */
};

extern Game00a52ec0 *D_57c9390;

/* derived name: the type at 0x5827d10 (leaf_00a45430.cpp: the type of the sound's objects) */
extern const Type00503fb0 *D_5827d10;

/* Slot 11: for an object with bit 0 of +0x24 set and a parent, when the
 * pool is held and the record at +0x78 of 0x57c9390 has its +0x9c set, the
 * pool's word at +0x48 reset, then the parent drawn for debugging when it
 * is of the type at 0x5827d10 (the draw empty in the retail build,
 * tlg_game_debug_draw.h: the base keeps the walk of the parent's types,
 * 0xa52f0a to 0xa52f2b) */
void Object016b2060::slot11()
{
    if ((unknown24 & 1) == 0 || !parent)
        return;
    Pool016b2060 *held = pool.get();
    if (!held)
        return;
    Mode00a52ec0 *mode = D_57c9390->unknown78;
    if (!mode || !mode->unknown9c)
        return;
    held->resetLayer();
    if (parent->isKindOfInLine(D_5827d10))
        debugDrawObject(parent);
}
