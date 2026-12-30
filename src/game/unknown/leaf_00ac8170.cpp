/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before
 * their translation unit is known. */
#include <algorithm>
#include "tlg_game_direction.h"
#include "tlg_game_heading.h"
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_object016aa220.h"
#include "tlg_game_object016aa320.h"
#include "tlg_game_object00459a00.h"
#include "tlg_game_sendtarget.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_soldiers00481ec0.h"

/* derived names: a soldier AI mode as its step at 0xac8170 reads it */
struct Mode00ac8170 { /* derived name */
    u8 unknown0[0x8];
    Handle00acd950 *holder; /* +0x8 */
    u8 unknown10[0xc];
    float time; /* +0x1c: runs down by the step, never below 0 (0xac8720 to 0xac8762) */
    int way;    /* +0x20: what the soldier does, -1 without a target (0xac8456, 0xac864e) */
};

extern const Source00459a00 D_14f06c0[]; /* derived name: a source for each way, 0x2c bytes apart */
extern const Name D_57d5630;             /* derived name: a motion's name (0xac8774) */
extern const Name D_582bdd0;             /* derived name: a motion's name (0xac86e2) */

int FUN_00abfac0(Handle00acd950 *handle); /* derived name */
void FUN_0043c530(Float4A *point, SimpleSoldierAi2Ext *soldier,
                  bool isJointAsked); /* derived name */
void FUN_004553c0(Float4A *point, SimpleSoldierAi2Ext *soldier,
                  bool isJointAsked);                                 /* derived name */
void FUN_004560f0(Float4A *point, SimpleSoldierAi2Ext *soldier, int); /* derived name */

/* derived names: a mode's step. Its first part: the owner's state refreshed as FUN_00ac7c90 does,
 * then the way chosen: 8 while the soldiers have a name at +0xe8 or its time is not up; else, by
 * how far the target stands and how high its two points are over the soldier, 2 or 3 where the
 * soldiers grant the claim, and 1 or 5 otherwise */
// NONMATCHING: a part only: 536 instructions against the base's 2,047 (a mini). To 0xac8c3a, 551 of
// the base's, 390 align by mnemonic and operand kinds and 164 are the same text. Written: 0xac8170
// to 0xac89b9 with the source set at 0xac8a2a and the turn at 0xac8a46, then of the way without
// the soldiers' byte at +0x208 what stands from 0xac8df5 to 0xac8e36 and from 0xac8fb3 to
// 0xac9061. The base makes the test at 0xac87d6 one value and reads it twice (0xac8801, 0xac8a22),
// ours branches on it. Not written: the ways 1 and 3, the way with the byte set (0xac89b9) and the
// end from 0xaca7d1 with the answer it takes. Of the callees written FUN_00488f70, FUN_004560f0
// and FUN_004593b0 have no row
void FUN_00ac8170(Mode00ac8170 *self, float step) /* derived name */
{
    SimpleSoldierAi2Ext *owner = self->holder->owner;
    const int value = FUN_00abfac0(self->holder);
    Machines00ad5370 *state = owner->unknown380;
    state->current = state->target == value ? -1 : value;

    int way = 8;
    const Object00481ec0 *soldiers = D_57c9390->unknown38->unknown900;
    const int last = self->way;
    if (soldiers->unknown208) {
        if (soldiers->namee8.index == 0 &&
            soldiers->time44 - soldiers->timef0 >= (soldiers->unknown8 ? 4.0f : 2.0f)) {
            const SoldierTargetInfo *target = self->holder->owner->targetInfo->target40;
            if (!target) {
                self->way = -1;
                return;
            }
            if (target->recognitionFlags & 0x80) {
                way = last != -1 ? last : 5;
            } else {
                const SoldierTarget *model = target->soldierTarget.get();
                const SimpleSoldierAi2Ext *soldier = self->holder->owner;
                const float x = model->position.x - soldier->pos.x;
                const float z = model->position.z - soldier->pos.z;
                const float distance = sqrtf(x * x + z * z);
                way = 5;
                if (distance <= 4.0f) {
                    Float4A lower;
                    Float4A upper;
                    FUN_004560f0(&lower, self->holder->owner, 0);
                    FUN_004553c0(&upper, self->holder->owner, false);
                    const float rise = lower.y - soldier->pos.y;
                    const float reach = upper.y - soldier->pos.y;
                    float ground = -0.15f;
                    float upperLimit;
                    float lowerLimit;
                    if (last == 3) {
                        upperLimit = 1.0f;
                        lowerLimit = 1.4f;
                    } else {
                        upperLimit = 1.1f;
                        lowerLimit = 1.6f;
                        if (last == 2)
                            ground = -0.025f;
                    }
                    if (rise <= ground && D_57c9390->unknown38->unknown900->FUN_00488f70(
                                              self->holder->owner, distance))
                        way = 2;
                    else if (rise >= lowerLimit && reach >= upperLimit &&
                             D_57c9390->unknown38->unknown900->FUN_00488f70(self->holder->owner,
                                                                            distance))
                        way = 3;
                }
            }
        }
    } else if (soldiers->namee8.index == 0 && soldiers->time44 - soldiers->timef0 >= 2.0f) {
        const SoldierTargetInfo *target = self->holder->owner->targetInfo->target40;
        if (!target) {
            self->way = -1;
            return;
        }
        if (target->recognitionFlags & 0x80) {
            way = last != -1 ? last : 1;
        } else {
            const SoldierTarget *model = target->soldierTarget.get();
            const SimpleSoldierAi2Ext *soldier = self->holder->owner;
            const float x = model->position.x - soldier->pos.x;
            const float z = model->position.z - soldier->pos.z;
            const float distance = sqrtf(x * x + z * z);
            way = 1;
            if (distance <= 4.0f) {
                Float4A lower;
                Float4A upper;
                FUN_0043c530(&lower, self->holder->owner, false);
                FUN_004553c0(&upper, self->holder->owner, false);
                const float rise = lower.y - soldier->pos.y;
                const float reach = upper.y - soldier->pos.y;
                float ground = -0.15f;
                float upperLimit;
                if (last == 3) {
                    upperLimit = 1.0f;
                } else {
                    upperLimit = 1.25f;
                    if (last == 2)
                        ground = -0.025f;
                }
                if (rise <= ground &&
                    D_57c9390->unknown38->unknown900->FUN_00488f70(self->holder->owner, distance))
                    way = 2;
                else if ((rise >= 1.5f ? reach >= upperLimit - 0.3f : reach >= upperLimit) &&
                         D_57c9390->unknown38->unknown900->FUN_00488f70(self->holder->owner,
                                                                        distance))
                    way = 3;
            }
        }
    }
    self->way = way;
    SimpleSoldierAi2Ext *soldier = self->holder->owner;
    const SoldierTargetInfo *target = soldier->targetInfo->target40;
    SoldierTarget *active = target->activeTarget();
    const SoldierTargetPlayer *player =
        active && isA(active, D_57d84e0) ? static_cast<SoldierTargetPlayer *>(active) : 0;
    soldier->source = &D_14f06c0[way];
    bool isRunning = true;
    if (!soldier->unknown48c) {
        if (soldier->motion340->name24.index == D_582bdd0.index || soldier->unknown470 < 0.0f ||
            soldier->time520 - soldier->unknown470 > 5.0f) {
            soldier->unknown48c = true;
        } else if ((target->recognitionFlags & 1) && target->value64 <= 0.0f) {
            const Float4A direction = directionXZ(soldier->pos, target->worldPosition());
            Part0043c0c0_348 *part = soldier->unknown348;
            if (dotProductXYZ(direction, soldier->dirXZ) > 0.1f ||
                (part->unknown58 == 2 && part->unknownd0 == 0)) {
                part->time38 = D_57c9390->unknown38->unknown900->time44;
                FUN_0043c0c0(soldier, 0x6a);
                isRunning = false;
            }
        }
    }
    const float time = self->time;
    self->time = std::max(time - step, 0.0f);
    if (!isRunning)
        return;
    const bool isResting = soldier->motion340->name24.index == D_57d5630.index;
    const int count = FUN_004593b0(soldier);
    if (count == 0) {
        if (isResting) {
            soldier->source = &D_14f06c0[22];
            return;
        }
    } else if (count >= (time <= 0.0f ? 4 : 1) || isResting) {
        if (soldier->unknown5ac > 0.0f || soldier->time520 <= 1.0f)
            return;
        if (!isResting && soldier->unknown368 == -1 && soldier->unknown380->target8 == 0) {
            sendTarget(soldier, 14);
            self->time = 0.5f;
        }
        soldier->source = &D_14f06c0[22];
        return;
    }
    const Object00481ec0 *game = D_57c9390->unknown38->unknown900;
    if (game->namee8.index == 0 &&
        game->time44 - game->timef0 >= (game->unknown208 ? 1.0f : 4.0f) && soldier->unknown48c &&
        !(target->recognitionFlags & 0x80) && soldier->unknown468 == 1 && target->unknown78 <= 3 &&
        self->holder->owner->isFree() && player && player->unknown5a1 && !game->unknown208) {
        const SimpleSoldierAi2Ext *mover = self->holder->owner;
        Float4A lower;
        FUN_0043c530(&lower, self->holder->owner, false);
        const float rise = lower.y - mover->pos.y;
        const Part0043c0c0_348 *part = mover->unknown348;
        if (part->unknown58 == 2 && part->unknownd0 == 0 && last == way && way == 2 &&
            rise >= -0.5f && rise <= 0.0f)
            sendTarget(mover, 4);
    }
}
