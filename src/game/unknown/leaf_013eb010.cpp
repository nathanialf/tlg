/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_element01225c30.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_object016d5140.h"

/* derived names: slot 6 of the joint classes whose vtables are at 0x16d4e10,
 * 0x16d5050 and 0x16d7510 (one body, the object not read): gives the fade
 * entry of the bone's index the frame's position, then its rotation, each a
 * block copy kept in the frame (the entries' block is read again after it,
 * as in func_01225a30.cpp's slot 4), setting the entry's flag 2, then 1, and
 * the fade's word at +0x6c after each. The fade is this unit's copy
 * (tlg_game_object016d5140.h, the unit of the joint slots beside it,
 * func_01000ba0.cpp). */
struct Bone013eb010 { /* derived name */
    u8 unknown0[0x18];
    int index; /* +0x18: the fade entry it sets */
};

void FUN_013eb010(void *, Object016d5140 *fade, const Bone013eb010 *bone,
                  const JointFrame013eb0a0 *frame) /* derived name */
{
    const int index = bone->index;
    const Rotation01225c30 position = reinterpret_cast<const Rotation01225c30 &>(frame->position);
    reinterpret_cast<Rotation01225c30 &>(fade->entries.at(index).unknown0.unknown0) = position;
    fade->entries.at(index).unknown40 |= 2;
    fade->unknown6c = 1;
    const Rotation01225c30 rotation = reinterpret_cast<const Rotation01225c30 &>(frame->rotation);
    reinterpret_cast<Rotation01225c30 &>(fade->entries.at(index).unknown0.unknown10) = rotation;
    fade->entries.at(index).unknown40 |= 1;
    fade->unknown6c = 1;
}
