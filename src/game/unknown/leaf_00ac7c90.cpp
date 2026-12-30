/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object004b63a0.h"
#include "tlg_game_object00459a00.h"
#include "tlg_game_sendtarget.h"

/* derived names: the soldier AI mode of kind 2, whose vtable is at 0x16b3780
 * (tlg_game_states00abf490.h's Object016b3780), as its slot 6 reads it: the
 * modes' record at +0x8 and a time at +0x18 */
struct Mode00ac7c90 {         /* derived name */
    u8 unknown0[8];           /* +0x0: the vtable pointer */
    Handle00acd950 *unknown8; /* +0x8 */
    u8 unknown10[0x8];
    float time; /* +0x18 */
};

extern const Type00503fb0
    *D_57d8258; /* derived name: SoldierTargetItem's type (leaf_004b60b0.cpp) */
extern const Source00459a00 D_14f084c;

int FUN_00abfac0(Handle00acd950 *handle); /* derived name */

/* derived names: slot 6 of the vtable at 0x16b3780: the owner's state
 * refreshed as FUN_00acd950 does and its source set; with a second target, a
 * target of 6 or more whose model is one of the two the soldier climbs for is
 * marked when the mesh finds where the soldier stands; the time runs up or
 * down by the step, and past 1 the target is marked while the soldier's
 * motion is past its half; then, the soldier free, the target is sent under
 * its model's kind: a target below 4 of a soldier in the way 1, or the
 * model's own check */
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
    const int way = owner->unknown468;
    const float time = self->time;
    if (way == 0)
        self->time = time + step;
    else if (way == 1 && time > 0.0f)
        self->time = time - step;
    if (owner->motion340->unknownf8 > 0.5f && self->time > 1.0f)
        target->aiRecognitionFlags |= 1;
    const Part0043c0c0_348 *part = owner->unknown348;
    if (part->unknown58 != 2 || part->unknownd0 != 0 || !owner->isFree() || owner->weapon)
        return;
    bool ready = self->unknown8->owner->unknown468 == 1 && target->unknown78 < 4;
    SoldierTarget *model = target->activeTarget();
    if (model && isA(model, D_57d8258))
        ready = FUN_004b63e0(static_cast<SoldierTargetItem *>(model));
    if (!ready)
        return;
    if (const SoldierTarget *sent = target->activeTarget()) {
        if (sent->kind == 9)
            sendTarget(self->unknown8->owner, 9);
        else if (sent->kind == 10)
            sendTarget(self->unknown8->owner, 10);
    }
}
