/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa1b0.h"

/* slot 11 of 0x16aa1b0 (its pointer at 0x16aa218): the two vectors of the
 * object held at +0x60 (at its +0x50 and +0x70), the first replaced, while
 * the flag at +0x68 is set, by the object's own thirteenth point with the
 * held vector's second component. The vectors' meaning is not traced. Each
 * way hands back both vectors: the last three instructions and the `ret`
 * stand once (0x4b32fd to 0x4b330a, reached by the first way's jump at
 * 0x4b32ee), the held pointer read again in them. */
void SoldierTargetCondor::slot11(Float4A *first, Float4A *second)
{
    if (unknown68) {
        const Float4 own(entries[12].point);
        first->set(own.x, condor()->pos.y, own.z, own.w);
        *second = condor()->dirXZ;
    } else {
        *first = condor()->pos;
        *second = condor()->dirXZ;
    }
}
