/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object00abc3b0.h"
#include "tlg_game_simplesoldierai2ext.h"

/* derived names: what a slot runs, 0x50 bytes, in the table at 0x16b2e70:
 * the names that end it, the names that end it instead when there are any,
 * the test that lets it start and the two functions called when it ends */
struct SlotKind00abc3b0 { /* derived name */
    u8 unknown0[0x8];
    const Name *endNames;   /* +0x8 */
    const Name *matchNames; /* +0x10 */
    u8 unknown18[0x8];
    bool (*starting)(SimpleSoldierAi2Ext *owner, int index, float time); /* +0x20 */
    u8 unknown28[0x10];
    void (*ended)(SimpleSoldierAi2Ext *owner, int index, float time); /* +0x38 */
    u8 unknown40[0x8];
    void (*after)(SimpleSoldierAi2Ext *owner, int index, float time); /* +0x48 */
};

extern const SlotKind00abc3b0 D_16b2e70[2]; /* func_00abd0f0.cpp's table */
extern const Name D_582accc;                /* func_00abd0f0.cpp's */

/* derived name: whether a slot of this kind is over for the owner: one of
 * its match names is the part's name; else (the first two kinds aside, the
 * first over when the owner's name at +0x9c8 is empty, the second never)
 * none of its end names is the part's name or the name at 0x582accc */
static bool isOver(const SlotKind00abc3b0 *kind, SimpleSoldierAi2Ext *owner)
{
    if (kind->matchNames) {
        for (const Name *name = kind->matchNames; name->index; ++name)
            if (owner->motion340->name24 == *name)
                return true;
        return false;
    }
    if (kind == &D_16b2e70[0])
        return owner->name9c8.index == 0;
    if (kind == &D_16b2e70[1])
        return false;
    for (const Name *name = kind->endNames; name->index; ++name)
        if (owner->motion340->name24 == *name || D_582accc == *name)
            return false;
    return true;
}

/* derived name: a slot's step: a running slot (state 1) has its kind's
 * start test tried until it fails, then is emptied; a slot in state 2 that
 * is over is emptied and its kind's two functions called with its index
 * and time (the second as a tail call, esi and xmm0 kept across the first) */
void FUN_00abcc10(Slot00abc3b0 *slot, SimpleSoldierAi2Ext *owner)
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
