/* src/include/tlg_game_part016a9a38_388.h: the part at +0x388 of the soldier's
 * component (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PART016A9A38_388_H
#define TLG_GAME_PART016A9A38_388_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the object kept at +0x388 of Object016a9a38, 0x60 bytes
 * (`mov edi, 0x60` before operator new in FUN_0042dd90), set by that
 * constructor (an aligned 16-byte store of zero at +0x0, the floats from
 * +0x10 in one 32-byte store); freed by its destructor with operator delete
 * alone. FUN_00abfac0 reads it (0xabfb36 to 0xabfbc9): the time at +0x18
 * against a limit made of the one at +0x20 and the weight at +0x38, asked
 * while +0x40 is set or +0x3c counts, its answer kept at +0x44 */
struct Part016a9a38_388 { /* derived name */

    /* the fields set in the body in the base's order (the stores before
     * and after each run of zeros keep the runs apart: one 13-byte fill
     * from +0x48 and one 16-byte store at +0x0, the rest single stores) */
    Part016a9a38_388()
    {
        unknown42 = 0;
        unknown41 = false;
        unknown40 = false;
        unknown3c = 0;
        unknown30 = -HUGE_VALF;
        unknown34 = 0;
        unknown10 = -HUGE_VALF;
        unknown14 = HUGE_VALF;
        unknown18 = HUGE_VALF;
        unknown1c = 0.5f;
        unknown20 = 1.5f;
        unknown24 = 0.0f;
        unknown28 = 0.0f;
        unknown2c = 0.0f;
        unknown45 = 0;
        unknown43 = 0;
        unknown48 = 0;
        unknown4c = 0;
        unknown50 = 0;
        unknown54 = 0;
        unknown5c = -1;
        unknown38 = 0.0f;
        unknown44 = false;
        unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        unknown58 = -1;
    }

    Float4A unknown0; /* +0x0 */
    float unknown10;  /* +0x10 */
    float unknown14;  /* +0x14 */
    float unknown18;  /* +0x18 */
    float unknown1c;  /* +0x1c */
    float unknown20;  /* +0x20 */
    float unknown24;  /* +0x24 */
    float unknown28;  /* +0x28: lowered, to 0 at least (FUN_00ad0280) */
    float unknown2c;  /* +0x2c */
    float unknown30;  /* +0x30 */
    int unknown34;    /* +0x34 */
    float unknown38;  /* +0x38: read as a float (0xabfb8b) */
    int unknown3c;    /* +0x3c */
    bool unknown40;   /* +0x40: a byte (0xabfb3d); cleared with the next (0x42e2e3) */
    bool unknown41;   /* +0x41 */
    u8 unknown42;     /* +0x42 */
    u8 unknown43;     /* +0x43 */
    bool unknown44;   /* +0x44: a comparison's answer (0xabfbc6) */
    u8 unknown45;     /* +0x45 */
    int unknown48;    /* +0x48 */
    int unknown4c;    /* +0x4c */
    int unknown50;    /* +0x50 */
    u8 unknown54;     /* +0x54 */
    int unknown58;    /* +0x58 */
    int unknown5c;    /* +0x5c */
};

static_assert(sizeof(Part016a9a38_388) == 0x60, "Part016a9a38_388");

#endif
