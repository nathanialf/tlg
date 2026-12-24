/* src/include/tlg_game_environment05938c40.h: the world's registered
 * "Environment" (+0x2e0 of tlg_game_object01388080.h's World05938c40) as the
 * cameras write it (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_ENVIRONMENT05938C40_H
#define TLG_GAME_ENVIRONMENT05938C40_H

#include "tlg_types.h"

/* derived names: the record at +0x2b0 of the world's object at +0x2e0: a
 * float at +0x268 the cameras' blur scale goes to (AnimationCamera's +0x198,
 * 0xafcf47; the manager's "sysBlurScale", 0x61214f) */
struct Record05938c40_2b0 { /* derived name */
    u8 unknown0[0x24c];
    int unknown24c; /* +0x24c: 0 at the start's end (0x1db86b); its type is inferred */
    u8 unknown250[0x18];
    float unknown268; /* +0x268 */
};

struct World05938c40_2e0 { /* derived name */

    void setUnknown268(float value) /* derived name */
    {
        record2b0->unknown268 = value;
    }

    u8 unknown0[0x2b0];
    Record05938c40_2b0 *record2b0; /* +0x2b0 */
};

#endif
