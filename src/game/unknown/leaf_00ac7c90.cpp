/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object004b63a0.h"
#include "tlg_game_object00459a00.h"

/* derived names: the soldier AI mode of kind 2, whose vtable is at 0x16b3780
 * (tlg_game_states00abf490.h's Object016b3780), as its slot 6 reads it: the
 * modes' record at +0x8 and a time at +0x18 */
struct Mode00ac7c90 {         /* derived name */
    u8 unknown0[8];           /* +0x0: the vtable pointer */
    Handle00acd950 *unknown8; /* +0x8 */
    u8 unknown10[0x8];
    float time; /* +0x18 */
};

/* derived names: the world as seen from here (leaf_00acd950.cpp's view) */
struct Member00ac7c90_900 { /* derived name */
    u8 unknown0[0x1e6];
    bool unknown1e6; /* +0x1e6: leaf_00481010.cpp's */
};

struct Member00ac7c90_38 { /* derived name */
    u8 unknown0[0x900];
    Member00ac7c90_900 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name: the object, seen from here */
    u8 unknown0[0x38];
    Member00ac7c90_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;
extern const Type00503fb0
    *D_57d8258; /* derived name: SoldierTargetItem's type (leaf_004b60b0.cpp) */
extern const Source00459a00 D_14f084c;

int FUN_00abfac0(Handle00acd950 *handle); /* derived name */

/* derived name: whether the soldier can be sent a target: in a mode but the
 * first and the last kinds, neither flag at +0x486 set, its state at rest
 * (0xac7d96 to 0xac7dfd; the same run at 0xac0276 to 0xac02e5 of
 * FUN_00ac0230) */
static inline bool isFree(const SimpleSoldierAi2Ext *soldier) /* derived name */
{
    const State00abf750 *mode = soldier->modes->mode;
    if (mode && (mode->kind == 0 || mode->kind == 13))
        return false;
    if (soldier->unknown487 || soldier->unknown486)
        return false;
    const Machines00ad5370 *state = soldier->unknown380;
    return state->current == -1 && state->target8 != 3 && state->currentc == -1 &&
           !state->unknown14;
}

/* derived name: the soldier's second target sent to its list under a key,
 * unless the soldier or the world holds it back (0xac7e8b and 0xac7ed4; the
 * same at 0xac0cb8 of FUN_00ac0230) */
static inline void sendTarget(const Mode00ac7c90 *self, int key) /* derived name */
{
    const SimpleSoldierAi2Ext *soldier = self->unknown8->owner;
    if (soldier->suspend == 0 && !D_57c9390->unknown38->unknown900->unknown1e6)
        FUN_00abc5b0(soldier->list, key, soldier->targetInfo->target50);
}

/* derived names: slot 6 of the vtable at 0x16b3780: the owner's state
 * refreshed as FUN_00acd950 does and its source set; with a second target, a
 * target of 6 or more whose model is one of the two the soldier climbs for is
 * marked when the mesh finds where the soldier stands; the time runs up or
 * down by the step, and past 1 the target is marked while the soldier's
 * motion is past its half; then, the soldier free, the target is sent under
 * its model's kind: a target below 4 of a soldier in the way 1, or the
 * model's own check */
// NONMATCHING: 162/164 aligned, 672/672 bytes, every target right (rounds 2184C and 2186C, 3
// compiles). One cause left: the base tests the way against 1 (0xac7d2f) before the time against 0
// (0xac7d38), the build after it.
void FUN_00ac7c90(Mode00ac7c90 *self, float step) /* derived name */
{
    SimpleSoldierAi2Ext *owner = self->unknown8->owner;
    int value = FUN_00abfac0(self->unknown8);
    Machines00ad5370 *state = owner->unknown380;
    state->current = state->target == value ? -1 : value;
    owner->source = &D_14f084c;
    SoldierTargetInfo *target = owner->targetInfo->target50;
    if (!target)
        return;
    if (target->unknown78 >= 6) {
        const SoldierTarget *model = target->activeTarget();
        if (model && (model->kind == 9 || model->kind == 10) && FUN_00441580(owner, owner->pos))
            target->aiRecognitionFlags |= 1;
    }
    const float time = self->time;
    if (owner->unknown468 == 0)
        self->time = time + step;
    else if (owner->unknown468 == 1 && time > 0.0f)
        self->time = time - step;
    if (owner->motion340->unknownf8 > 0.5f && self->time > 1.0f)
        target->aiRecognitionFlags |= 1;
    const Part0043c0c0_348 *part = owner->unknown348;
    if (part->unknown58 != 2 || part->unknownd0 != 0 || !isFree(owner) || owner->weapon)
        return;
    bool ready = self->unknown8->owner->unknown468 == 1 && target->unknown78 < 4;
    SoldierTarget *model = target->activeTarget();
    if (model && isA(model, D_57d8258))
        ready = FUN_004b63e0(static_cast<SoldierTargetItem *>(model));
    if (!ready)
        return;
    if (const SoldierTarget *sent = target->activeTarget()) {
        if (sent->kind == 9)
            sendTarget(self, 9);
        else if (sent->kind == 10)
            sendTarget(self, 10);
    }
}
