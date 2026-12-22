/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_multibase.h"

/* derived names: slot 6 of the vtable at 0x16b59a0 and, through the thunk
 * 0xb3e260 (this - 0x28), the one slot of the base at +0x28: the int at
 * +0x20 joined (or) with the answer of the object at +0x40 for the mask
 * without its bit 1 (asked only when the bit is set and the object is
 * there) and with each child's answer for the mask (the counted references
 * at +0x58, their count read once); each child is held by a reference of
 * its own during its call. Object016b1468's (leaf_0096a170.cpp) is the same
 * without the object at +0x40. */
int TricoParticleSwingSetNormal::FUN_00004340(int mask) const
{
    int result = flags;
    if ((mask & 2) && linked)
        result |= linked->FUN_00004340(mask & ~2);
    unsigned count = swings.size();
    for (unsigned i = 0; i < count; ++i) {
        Ref00503fb0<Object016b9108> child(swings.at(i));
        if (child.get())
            result |= static_cast<Class137ba70 *>(child.get())->FUN_00004340(mask);
    }
    return result;
}

/* derived names: slot 5 of the vtable at 0x16b59a0 and, through the thunk
 * 0xb3e360 (this - 0x30), slot 1 of the base at +0x30: bits 4 and 5 of the
 * int at +0x20 cleared, then slot 5 of each child, each held by a reference
 * of its own during its call. */
void TricoParticleSwingSetNormal::FUN_0137ba50()
{
    flags &= ~0x30;
    unsigned count = swings.size();
    for (unsigned i = 0; i < count; ++i) {
        Ref00503fb0<Object016b9108> child(swings.at(i));
        if (child.get())
            static_cast<Class137ba70 *>(child.get())->FUN_0137ba50();
    }
}
