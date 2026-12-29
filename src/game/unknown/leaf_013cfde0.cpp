/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_animation013cfde0.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_machine005888f0.h"
#include "tlg_game_object016c7fb0.h"
#include "tlg_game_object016cd4a0.h"
#include "tlg_game_string01331840.h"

/* derived names: the records of the types looked up below: Object016cd4a0's
 * (leaf_00995680.cpp) and the two kinds of animation found by name
 * (leaf_00be4a80.cpp leaves the first for a constructor) */
extern Type00503fb0 *D_5822310;
extern Type00503fb0 *D_58b6458;
extern Type00503fb0 *D_58b6450;

/* derived name: the animation a name names: an Object016cd4a0 of that name
 * gives its own name in its place and its float at +0x28; the animation is
 * the object named "<name>_packed_anim" of the type at 0x58b6458, else
 * "<name>_anim" of the type at 0x58b6450. With no name (empty index or
 * length) the clip's own animation (+0x60) and -1. */
// NONMATCHING: 114 of 216 instructions, 740 bytes against 790, in a module of 334 compared functions: the base keeps the
// name table's address in a register (0x13cfe26) where the build forms it again, and has the walk of the parents in line
// (0x13cfe84 to 0x13cfea4) where the build calls it
Animation013cfde0 FUN_013cfde0(const Joint013eb0a0 *joint, const AnimationClip *clip,
                               const unsigned &nameIndex) /* derived name */
{
    if (!clip)
        clip = joint->machine->clip;
    const unsigned *index = &nameIndex;
    const Object016cd4a0 *entry = 0;
    Object016c7fb0 *animation;
    if (*index == 0 || D_17ac870[*index].length14 == 0) {
        animation = clip->dataBind.get();
    } else {
        if (D_5822310) {
            Object016b9108 *object = static_cast<Object016b9108 *>(D_17ac870[*index].record18);
            if (object && ((object->flags16 & 4) || D_16dc098))
                entry = static_cast<Object016cd4a0 *>(kindOf(object, D_5822310));
        }
        if (entry)
            index = &entry->name24.index;
        String01331840 packed("%s_packed_anim", D_17ac870[*index].string0);
        animation = findNamedOf<Object016c7fb0>(Name(packed), D_58b6458);
        if (!animation) {
            String01331840 text("%s_anim", D_17ac870[*index].string0);
            animation = findNamedOf<Object016c7fb0>(Name(text), D_58b6450);
        }
    }
    Animation013cfde0 result;
    if (animation) {
        result.animation = animation;
        if (entry)
            result.frame = (int)entry->unknown28;
    }
    return result;
}
