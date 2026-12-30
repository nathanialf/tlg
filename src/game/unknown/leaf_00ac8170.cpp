/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before
 * their translation unit is known. */
#include <algorithm>
#include "tlg_game_direction.h"
#include "tlg_game_heading.h"
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_object016aa220.h"
#include "tlg_game_object016aa320.h"
#include "tlg_game_object00459a00.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_segment002a4840.h"
#include "tlg_game_sendtarget.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_soldiers00481ec0.h"

/* derived names: a soldier AI mode as its step at 0xac8170 reads it */
struct Mode00ac8170 { /* derived name */
    u8 unknown0[0x8];
    Handle00acd950 *holder; /* +0x8 */
    u8 unknown10[0x4];
    float unknown14; /* +0x14: compared with 0.5 (0xaca9dd) */
    bool unknown18;  /* +0x18: set once the motion is 0x582bdd4's (0xaca875) */
    u8 unknown19[0x3];
    float time; /* +0x1c: runs down by the step, never below 0 (0xac8720 to 0xac8762) */
    int way;    /* +0x20: what the soldier does, -1 without a target (0xac8456, 0xac864e) */
};

extern const Source00459a00 D_14f06c0[]; /* derived name: a source for each way, 0x2c bytes apart */
extern const Name D_57d5630;             /* derived name: a motion's name (0xac8774) */
extern const Name D_582bdd4;             /* derived name: a motion's name (0xaca866) */
extern const Name D_582bdd0;             /* derived name: a motion's name (0xac86e2) */

int FUN_00abfac0(Handle00acd950 *handle); /* derived name */
void FUN_0043c530(Float4A *point, SimpleSoldierAi2Ext *soldier,
                  bool isJointAsked); /* derived name */
void FUN_004553c0(Float4A *point, SimpleSoldierAi2Ext *soldier,
                  bool isJointAsked);                                 /* derived name */
void FUN_004560f0(Float4A *point, SimpleSoldierAi2Ext *soldier, int); /* derived name */

/* derived names: a mode's step. The owner's state refreshed as FUN_00ac7c90 does, then the way
 * chosen: 8 while the soldiers have a name at +0xe8 or its time is not up; else, by how far the
 * target stands and how high its two points are over the soldier, 2 or 3 where the soldiers grant
 * the claim, and 1 or 5 otherwise. Then a target sent by the way, and where none was, the
 * soldier's times and marks from 0xaca7d1 */
// NONMATCHING: a part only: 1,155 instructions against the base's 2,047 (a mini); 844 align by
// mnemonic and operand kinds and 254 are the same text. Written: 0xac8170 to 0xac89b9 with the
// source set at 0xac8a2a and the turn at 0xac8a46, 0xac8c3a to 0xac96df (without the byte at
// +0x208) and the end from 0xaca7d1. Not written: the way with that byte set (0xac89b9), and
// without it the ways the base goes on with at 0xac96df and 0xac977e: ours goes to the end there.
// The base makes the tests at 0xac87d6 one value and reads it twice (0xac8801, 0xac8a22), ours
// branches on them. Of the callees FUN_002a4840, FUN_00488f70, FUN_004560f0, FUN_004593b0,
// FUN_004ba640 and FUN_00912740 have no row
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
    bool isHeld = false;
    if (isRunning) {
        const bool isResting = soldier->motion340->name24.index == D_57d5630.index;
        const int count = FUN_004593b0(soldier);
        if (count != 0 && (count >= (time <= 0.0f ? 4 : 1) || isResting)) {
            if (!(soldier->unknown5ac > 0.0f || soldier->time520 <= 1.0f)) {
                if (!isResting && soldier->unknown368 == -1 && soldier->unknown380->target8 == 0) {
                    sendTarget(soldier, 14);
                    self->time = 0.5f;
                }
                soldier->source = &D_14f06c0[22];
                isHeld = true;
            }
        } else if (count == 0 && isResting) {
            soldier->source = &D_14f06c0[22];
            isHeld = true;
        } else {
            bool isSent = false;
            const Object00481ec0 *game = D_57c9390->unknown38->unknown900;
            if (game->namee8.index == 0 &&
                game->time44 - game->timef0 >= (game->unknown208 ? 1.0f : 4.0f) &&
                soldier->unknown48c && !(target->recognitionFlags & 0x80) &&
                soldier->unknown468 == 1 && target->unknown78 <= 3 &&
                self->holder->owner->isFree() && player && player->unknown5a1 &&
                !game->unknown208) {
                SimpleSoldierAi2Ext *mover = self->holder->owner;
                SoldierTarget *aim = mover->targetInfo->target40->activeTarget();
                const SoldierTargetPlayer *runner =
                    aim && isA(aim, D_57d84e0) ? static_cast<SoldierTargetPlayer *>(aim) : 0;
                Float4A lower;
                FUN_0043c530(&lower, mover, false);
                const float rise = lower.y - mover->pos.y;
                const Part0043c0c0_348 *part = mover->unknown348;
                if (part->unknown58 == 2 && part->unknownd0 == 0) {
                    if (last == way && way == 2 && rise >= -0.5f && rise <= 0.0f) {
                        sendTarget(mover, 4);
                        isSent = true;
                    }
                } else if (rise <= 2.0f && way == 1 && rise >= 0.0f) {
                    const Motion0043c0c0 *motion = mover->motion340;
                    const bool isSteady = motion->unknownb0 <= 1.0f;
                    const float side = isSteady ? motion->unknownac : 0.0f;
                    if (!isSteady || (side < 0.3f && side > -0.3f)) {
                        const Float4A drift = mover->moves.mean(1.0f);
                        const float turn = FUN_00441cd0(mover, drift);
                        const float speed =
                            sqrtf(drift.x * drift.x + drift.y * drift.y + drift.z * drift.z);
                        if (rise > 0.65f && turn <= 90.0f && speed >= 1.1f) {
                            const Float4A ahead = FUN_004ba640(runner, 0.6f, 0.5f);
                            const Float4A path = ahead - runner->position;
                            const bool isMoving =
                                sqrtf(path.x * path.x + path.z * path.z) >= 1.0f &&
                                mover->unknown538 <= 3;
                            Float4A goal;
                            if (isMoving &&
                                FUN_00441a50(path, mover->pos - runner->position) <= 60.0f)
                                FUN_002a4840(mover->pos, runner->position, ahead, &goal);
                            else
                                goal = ahead;
                            const float x = mover->pos.x - goal.x;
                            const float z = mover->pos.z - goal.z;
                            const float distance = sqrtf(x * x + z * z);
                            if (distance > (isMoving ? 1.3f - 0.8f : 1.3f) + speed * 0.1f &&
                                distance < (isMoving ? 1.55f : 1.45f) + speed * 0.1f) {
                                const Float4A toGoal = goal - mover->pos;
                                if (FUN_00441cd0(mover, toGoal) <= (isMoving ? 90.0f : 60.0f) &&
                                    mover->mesh) {
                                    const float scale = 1.0f / distance;
                                    Object016c7368 request(
                                        mover->pos, Float4A(toGoal.x * 1.5f * scale + mover->pos.x,
                                                            mover->pos.y,
                                                            toGoal.z * 1.5f * scale + mover->pos.z,
                                                            mover->pos.w));
                                    request.unknown30 = &mover->point110;
                                    FUN_00912740(mover->mesh, &request);
                                    if (request.found == 0) {
                                        sendTarget(mover, 3);
                                        isSent = true;
                                    }
                                }
                            }
                        }
                        if (!isSent && speed <= 2.0f && mover->unknown380->target >= 0 &&
                            mover->unknown380->target <= 7) {
                            const Float4A ahead = FUN_004ba640(runner, 0.73333335f, 0.5f);
                            const float x = mover->pos.x - ahead.x;
                            const float z = mover->pos.z - ahead.z;
                            const float distance = sqrtf(x * x + z * z);
                            if (distance >= 0.5f && distance <= 0.65f) {
                                SimpleSoldierAi2Ext *sender = self->holder->owner;
                                if (FUN_00441cd0(sender, ahead - mover->pos) <= 45.0f) {
                                    sendTarget(sender, 0);
                                    isSent = true;
                                }
                            }
                        }
                    }
                }
            }
            if (!isSent) {
                const bool isSeen = !(target->recognitionFlags & 1) || target->value64 > 0.0f;
                const Part0043c0c0_348 *part = soldier->unknown348;
                if (part->unknown58 != 0) {
                    if (isSeen && !self->unknown18) {
                        if (soldier->motion340->name24.index == D_582bdd4.index)
                            self->unknown18 = true;
                        else
                            FUN_0043c0c0(soldier, 0x56);
                    } else {
                        const Object00481ec0 *world = D_57c9390->unknown38->unknown900;
                        if (soldier->unknown538 == 2 &&
                            !(world->namee8.index == 0 &&
                              world->time44 - world->timef0 >= (world->unknown208 ? 1.0f : 4.0f)) &&
                            !soldier->unknown489 && !soldier->unknown48a) {
                            const float now = soldier->time520;
                            if (now - soldier->time4f8 > 0.1f || now - soldier->time4f4 <= 0.0f)
                                soldier->time4f4 = now;
                            soldier->time4f8 = now;
                        }
                        bool isTurning = false;
                        if (soldier->unknown468 == 0) {
                            const Motion0043c0c0 *motion = soldier->motion340;
                            const bool isSteady = motion->unknownb0 <= 1.0f;
                            const float side = isSteady ? motion->unknownac : 0.0f;
                            isTurning = !isSteady || side < -1.0f || side > 1.25f;
                        }
                        const State004590c0 *state390 = soldier->state390;
                        if (part->unknown60 &&
                            (part->unknown60->unknown4 == 1 || part->unknown60->unknown4 == 2) &&
                            !(state390 && state390->unknown39)) {
                            SoldierTarget *aim = target->activeTarget();
                            const SoldierTargetPlayer *runner =
                                aim && isA(aim, D_57d84e0) ? static_cast<SoldierTargetPlayer *>(aim)
                                                           : 0;
                            if (!(runner && runner->unknown5a2 == 1) && self->unknown14 > 0.5f &&
                                (isTurning || target->unknown78 > 15 ||
                                 (soldier->time520 - soldier->time4f8 <= 0.1f &&
                                  soldier->time520 - soldier->time4f4 > 1.0f)) &&
                                !(state390 && (state390->unknown39 || state390->unknown37)) &&
                                soldier->time520 >= 4.0f) {
                                const float gap = soldier->time520 - soldier->time4dc;
                                soldier->time4dc = soldier->time520;
                                soldier->time4d8 = gap > 0.5f ? 0.0f : gap + soldier->time4d8;
                                if (part->unknownd0 == 0) {
                                    soldier->unknown48e = true;
                                    FUN_00430580(soldier);
                                } else {
                                    soldier->unknown48e = false;
                                }
                            } else {
                                soldier->unknown48e = false;
                            }
                        } else {
                            soldier->unknown48e = false;
                        }
                    }
                }
            }
        }
    }
    if (soldier->unknowncb8 != 1)
        soldier->unknown53c = 12;
    else if (isHeld)
        soldier->unknown53c = 8;
    else if (soldier->unknown530 > 2)
        soldier->unknown53c = 7;
    else if (soldier->unknown530 > 0)
        soldier->unknown53c = 3;
    else
        soldier->unknown53c = 2;
}
