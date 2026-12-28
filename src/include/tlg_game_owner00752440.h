/* src/include/tlg_game_owner00752440.h: a record of the character's (game
 * region; docs/TARGETS.md). */
#ifndef TLG_GAME_OWNER00752440_H
#define TLG_GAME_OWNER00752440_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the record the callers (FUN_00733dc0, FUN_0073ea20,
 * FUN_0076cec0) hand from +0x2010 of their object: the point at +0x610 a
 * joint that is not found gives, four plain floats. INFERRED: FUN_007525d0's
 * first argument is the same record (its float at +0x18d0 is then the one
 * registered at +0x38e0 of the character) */
struct Owner00752440 { /* derived name */
    u8 unknown0[0x610];
    Float4Data point610; /* +0x610 */
    u8 unknown620[0x12b0];
    float GeneralSensor_SameSpaceAcceptInputAngle; /* +0x18d0: the registered name */
};

#endif
