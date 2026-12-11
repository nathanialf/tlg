/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa1b0.h"

/* slot 11 of 0x16aa1b0 (its pointer at 0x16aa218): the two vectors of the
 * object held at +0x60 (at its +0x50 and +0x70), the first replaced, while
 * the flag at +0x68 is set, by the object's own thirteenth point with the
 * held vector's second component. The vectors' meaning is not traced. */
// NONMATCHING: 82 bytes for 75 (round 1708E, 1 compile + 1 IR dump): every instruction the
// base's but the held object's address. The own point read through a Float4 (four-byte aligned
// lanes) gives the base's three dword loads (read as the aligned Float4A, GVN widens z and w
// into one 64-bit load) and keeps the held pointer's load in each arm. Left: this build forms
// `this + 0x60` in each arm (`add rdi, 0x60`) and loads through it at the join where the base
// loads `[rdi + 0x60]` three times: Ref00503fb0 holds the counted base, so get()'s cast
// becomes a cast of the reference's address, which GVN's PRE turns into a phi at the join; a
// plain pointer to the held class at +0x60 has no such cast.
void Object016aa1b0::slot11(Float4A *first, Float4A *second) const
{
    if (unknown68) {
        const Float4 own(entries[12].point);
        first->set(own.x, held60.get()->unknown50.y, own.z, own.w);
    } else {
        *first = held60.get()->unknown50;
    }
    *second = held60.get()->unknown70;
}
