/* src/include/tlg_game_tail003690c0.h: the object at +0x8f8 of the global
 * 0x57c9390's member (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_TAIL003690C0_H
#define TLG_GAME_TAIL003690C0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* derived names: the object at +0x8f8 of the global 0x57c9390's member
 * (leaf_00369260.cpp: the trico's tail): two arrays of names, each with its
 * own lock: the joints' at +0x30 (FUN_003690c0, lock at +0x44) and a second
 * at +0x50 (FUN_00369370, lock at +0x64: `lock cmpxchg [r12+0x64]` at
 * 0x369419, the count at +0x58, the block at +0x50). The rest is not
 * traced. */
struct Tail003690c0 { /* derived name */
    u8 unknown0[0x30];
    Array01343a80<Name> joints30; /* +0x30 */
    u8 unknown48[0x8];
    Array01343a80<Name> names50; /* +0x50 */
};

/* derived name: the name a weight along the tail picks from one of its
 * arrays, under that array's lock: the weight held between 0 and 1, times
 * the last index, rounded (half added, to an int and back), the empty name
 * when the array is empty. Its body is in the base twice: FUN_003690c0 over
 * the joints (out of line), FUN_00369370 over the second array (in line,
 * the weight read before the lock at 0x3693f0 and clamped after it). */
inline Name pickName(Array01343a80<Name> &names, float value)
{
    names.lock.lock();
    const float weight = value < 0.0f ? 0.0f : (value < 1.0f ? value : 1.0f);
    Name name = names.size()
                    ? names.at(unsigned(float(int(float(names.size() - 1) * weight + 0.5f))))
                    : Name();
    names.lock.unlock();
    return name;
}

#endif
