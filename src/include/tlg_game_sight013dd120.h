#ifndef TLG_GAME_SIGHT013DD120_H
#define TLG_GAME_SIGHT013DD120_H

#include "tlg_types.h"

#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_frame.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: a target as it is seen: its place in the holder's frame, and its two angles in degrees and
 * its distance in the viewing frame */
struct Sight013dd120 {
    u8 unknown0[0x20];
    Float4A target; /* +0x20 */
    Float4 place;   /* +0x30 */
    float pitch;    /* +0x40 */
    float yaw;      /* +0x44 */
    float distance; /* +0x48 */
    int measured;   /* +0x4c: 1 once the values above are written */
    int mirrored;   /* +0x50: not zero: the z axis is read the other way round */
};

#endif
