/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object00abc3b0.h"

/* derived names: the part at +0x340 of the owner: a name at +0x24 (as
 * leaf_00ad11a0.cpp's Part057d4a68_340) */
struct Part00abcc10_340 { /* derived name */
    u8 unknown0[0x24];
    Name name24; /* +0x24 */
};

/* derived names: the owner of the slots (Object00abc3b0's owner) as
 * FUN_00abcc10 reads it */
struct Owner00abcc10 { /* derived name */
    u8 unknown0[0x340];
    Part00abcc10_340 *part340; /* +0x340 */
    u8 unknown348[0x680];
    Name name9c8; /* +0x9c8 */
};

/* derived names: what a slot runs, 0x50 bytes, in the table at 0x16b2e70:
 * the names that end it, the names that end it instead when there are any,
 * the test that lets it start and the two functions called when it ends */
struct SlotKind00abc3b0 { /* derived name */
    u8 unknown0[0x8];
    const Name *endNames;   /* +0x8 */
    const Name *matchNames; /* +0x10 */
    u8 unknown18[0x8];
    bool (*starting)(Owner00abcc10 *owner, int index, float time); /* +0x20 */
    u8 unknown28[0x10];
    void (*ended)(Owner00abcc10 *owner, int index, float time); /* +0x38 */
    u8 unknown40[0x8];
    void (*after)(Owner00abcc10 *owner, int index, float time); /* +0x48 */
};

extern const SlotKind00abc3b0 D_16b2e70[2]; /* func_00abd0f0.cpp's table */
extern const Name D_582accc;                /* func_00abd0f0.cpp's */

/* derived name: whether a slot of this kind is over for the owner: one of
 * its match names is the part's name; else (the first two kinds aside, the
 * first over when the owner's name at +0x9c8 is empty, the second never)
 * none of its end names is the part's name or the name at 0x582accc */
static bool isOver(const SlotKind00abc3b0 *kind, Owner00abcc10 *owner)
{
    if (kind->matchNames) {
        for (const Name *name = kind->matchNames; name->index; ++name)
            if (owner->part340->name24 == *name)
                return true;
        return false;
    }
    if (kind == &D_16b2e70[0])
        return owner->name9c8.index == 0;
    if (kind == &D_16b2e70[1])
        return false;
    for (const Name *name = kind->endNames; name->index; ++name)
        if (owner->part340->name24 == *name || D_582accc == *name)
            return false;
    return true;
}

/* derived name: a slot's step: a running slot (state 1) has its kind's
 * start test tried until it fails, then is emptied; a slot in state 2 that
 * is over is emptied and its kind's two functions called with its index
 * and time (the second as a tail call, esi and xmm0 kept across the first) */
void FUN_00abcc10(Slot00abc3b0 *slot, Owner00abcc10 *owner)
{
    if (slot->state24 == 1) {
        if (slot->unknown20)
            slot->reset();
        else if (!slot->kind->starting || !slot->kind->starting(owner, slot->index, slot->time18))
            slot->unknown20 = true;
    } else if (slot->state24 == 2) {
        const SlotKind00abc3b0 *kind = slot->kind;
        if (isOver(kind, owner)) {
            const int index = slot->index;
            const float time = slot->time18;
            slot->reset();
            if (kind->ended)
                kind->ended(owner, index, time);
            if (kind->after)
                kind->after(owner, index, time);
        }
    }
}
