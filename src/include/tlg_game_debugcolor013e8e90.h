/* src/include/tlg_game_debugcolor013e8e90.h: the debug palette, one table
 * shared by the units that draw with it (0x5acf4a0, its guard 0x5acf5c0:
 * FUN_013e8e90 and FUN_0147f270 make and test the same two objects). */
#ifndef TLG_GAME_DEBUGCOLOR013E8E90_H
#define TLG_GAME_DEBUGCOLOR013E8E90_H

#include "tlg_game_axis01353470.h"
#include "tlg_math.h"

/* derived name: one of the 18 colours (red, green, blue, alpha), made at the
 * first use (0x13e8ed2..0x13e8f8f). The callers whose drawing remains read
 * an entry of their own: 0 (0x101a87e), 2 (0x101a725), 4 (0x111958d),
 * 8 (0x115a1c0), 9 (0x112220d) */
inline const Float4A &debugColor(int index) /* derived name */
{
    static const Float4A D_5acf4a0[18] = {
        Float4A(0.75f, 0.0f, 0.22f, 1.0f),  Float4A(0.5f, 0.16f, 0.25f, 0.75f),
        Float4A(0.0f, 0.62f, 0.92f, 1.0f),  Float4A(0.0f, 0.0f, 0.85f, 0.75f),
        Float4A(0.5f, 1.0f, 0.65f, 1.0f),   Float4A(0.0f, 0.85f, 0.0f, 0.75f),
        Float4A(0.95f, 0.47f, 0.12f, 1.0f), Float4A(0.85f, 1.0f, 0.25f, 1.0f),
        Float4A(0.0f, 0.62f, 0.82f, 1.0f),  Float4A(0.6f, 0.2f, 1.0f, 1.0f),
        Float4A(0.5f, 0.0f, 0.25f, 1.0f),   Float4A(0.0f, 0.5f, 1.0f, 1.0f),
        Float4A(0.67f, 0.81f, 0.32f, 1.0f), Float4A(0.0f, 0.62f, 0.75f, 1.0f),
        Float4A(0.25f, 0.25f, 0.25f, 1.0f), Float4A(0.5f, 0.5f, 0.5f, 1.0f),
        Float4A(0.65f, 0.65f, 0.65f, 1.0f), Float4A(0.75f, 0.75f, 0.75f, 1.0f),
    };
    return D_5acf4a0[index];
}

/* derived names: what a joint's debug drawing shows */
struct JointDraw013e8e90 { /* derived name */
    void *vptr;
    int shown;      /* +0x8: nothing is drawn without it */
    int firstLimit; /* +0xc */
    int lastLimit;  /* +0x10 */
    u8 unknown14[0x1c];
    Float4A rotation; /* +0x30 */
    u8 unknown40[0x20];
    int firstState; /* +0x60: compared with 1 to pick the colour */
    int lastState;  /* +0x64 */
};

/* derived name: an axis drawn in a colour: nothing in this build (the getter
 * is still called for its argument, 0x13e8ec3, 0x13e8f9b, 0x13e9073) */
static inline void drawAxis(const AxisValue01353470 &, const Float4A &) {}

/* derived name: a colour drawn solid, its own alpha left out (0x1039773 to 0x103978c, 0x103991e to
 * 0x1039937; 0x1122214 to 0x1122233) */
static inline Float4A solid(const Float4A &colour)
{
    return Float4A(colour.x, colour.y, colour.z, 1.0f);
}

#endif
