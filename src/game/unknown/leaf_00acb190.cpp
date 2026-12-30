/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include "tlg_game_direction.h"
#include "tlg_game_heading.h"
#include "tlg_game_name.h"
#include "tlg_game_object00459a00.h"
#include "tlg_game_object0092cba0.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_object016aa220.h"
#include "tlg_game_object016aa320.h"
#include "tlg_game_segment002a4840.h"
#include "tlg_game_sendtarget.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_soldiers00481ec0.h"
#include "tlg_game_vector.h"

/* The file's initializer FUN_00acb1a0 builds the vector constants of tlg_game_vector.h and the
 * file's names, below. FUN_00ac8170 reads four of the names and two of the constants
 * (VECTOR_ONE at 0x582bdc0, VECTOR_EPSILON at 0x582bdb0), FUN_00acb190 the fifth name; no
 * other function reads any of them. */
extern const char D_15a7e62[11];
extern const char D_15a7e6d[13];
extern const char D_15a7e7a[26];
extern const char D_15a7e94[19];
extern const char D_15a7ea7[19];

Name D_582bdd0(D_15a7e62, false);
Name D_582bdd4(D_15a7e6d, false);
Name D_582bdd8(D_15a7e7a, false);
Name D_582bda0(D_15a7e94, false);
Name D_582bda4(D_15a7ea7, false);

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
extern const Name D_57d85a8;             /* derived name: a name the target holds (0xaca742) */
extern const Name D_57d85ac;             /* derived name: a name the target holds (0xaca4dc) */

int FUN_00abfac0(Handle00acd950 *handle); /* derived name */
void FUN_0043c530(Float4A *point, SimpleSoldierAi2Ext *soldier,
                  bool isJointAsked); /* derived name */
void FUN_004553c0(Float4A *point, SimpleSoldierAi2Ext *soldier,
                  bool isJointAsked);                                 /* derived name */
void FUN_004560f0(Float4A *point, SimpleSoldierAi2Ext *soldier, int); /* derived name */

/* derived name: the arm at 0xac89b9 (the byte at +0x208 set), a target sent by the way; true when
 * one was. A function by its witness: owner and target are fetched again through `self` though
 * the caller holds them, the target's read in each arm (0xac89b9, 0xac8c3a) behind the test at
 * 0xac89b1. It has one site. */
static bool sendNew(Mode00ac8170 *self, const Object00481ec0 *game, int way, int last)
{
    bool isSent = false;
    SimpleSoldierAi2Ext *mover = self->holder->owner;
    const SoldierTargetInfoManager *info = mover->targetInfo;
    SoldierTarget *aim = info->target40->activeTarget();
    const SoldierTargetPlayer *runner =
        aim && isA(aim, D_57d84e0) ? static_cast<SoldierTargetPlayer *>(aim) : 0;
    int kind = 0;
    const Object0092cba0 *object =
        mover->name9c8.index ? static_cast<const Object0092cba0 *>(usableNamed(mover->name9c8)) : 0;
    if (object) {
        const int key = static_cast<const Value0092cba0 *>(object->unknown260.get())->unknown28;
        for (const Entry0043c7b0 *entry = game->buckets78[key & 0xf]; entry; entry = entry->next) {
            if (entry->key == key) {
                kind = entry->value;
                break;
            }
        }
    }
    const SoldierTargetInfo *shown = kind == 0x14 || mover->unknown492 ? info->shownTarget() : 0;
    SoldierTarget *seen = shown ? shown->activeTarget() : 0;
    const SoldierTargetPlayer *marked =
        seen && isA(seen, D_57d84e0) ? static_cast<SoldierTargetPlayer *>(seen) : 0;
    if (!(marked &&
          (marked->names508.indexOf(D_582bda0) >= 0 || marked->names508.indexOf(D_582bda4) >= 0))) {
        Float4A lower;
        FUN_004560f0(&lower, mover, 0);
        const float rise = lower.y - mover->pos.y;
        const Part0043c0c0_348 *part = mover->unknown348;
        if (part->unknown58 == 2 && part->unknownd0 == 0) {
            if (last == way) {
                const Machines00ad5370 *machines = mover->unknown380;
                switch (way) {
                case 1:
                case 5:
                    if (machines->target8 == 2 && machines->currentc == -1 &&
                        D_57c9390->unknown38->unknown900->time44 - machines->time10 >= 0.1f) {
                        bool isFlagged;
                        if (FUN_00455740(mover, runner->position, true, 0, &isFlagged))
                            sendTarget(self->holder->owner, isFlagged ? 8 : 7);
                    }
                    break;
                case 2:
                    if (!(machines->target8 == 2 && machines->currentc == -1 &&
                          D_57c9390->unknown38->unknown900->time44 - machines->time10 >= -1.0f)) {
                        Float4A foot;
                        FUN_004560f0(&foot, mover, 0);
                        const float height = foot.y - mover->pos.y;
                        if (height >= -0.5f && height <= 0.0f &&
                            (runner->names538.indexOf(D_57d85ac) >= 0 ||
                             runner->names538.indexOf(D_57d85a8) >= 0)) {
                            sendTarget(mover, 4);
                            isSent = true;
                        }
                    }
                    break;
                case 3:
                    if (!(machines->target8 == 2 && machines->currentc == -1 &&
                          D_57c9390->unknown38->unknown900->time44 - machines->time10 >= -1.0f)) {
                        Float4A top;
                        FUN_004553c0(&top, mover, false);
                        const float height = top.y - mover->pos.y;
                        if (height > 1.0f && height < 1.8f && mover->motion340->unknownd4 > 1.5f) {
                            sendTarget(mover, 5);
                            isSent = true;
                        }
                    }
                    break;
                }
            }
        } else if (rise >= 0.1f && way == 5 && rise <= 1.0f) {
            const Float4A ahead = FUN_004ba640(runner, 0.16666667f, 0.5f);
            const Float4A drift = mover->moves.mean(1.0f);
            const float turn = FUN_00441cd0(mover, drift);
            const float speed = sqrtf(drift.x * drift.x + drift.y * drift.y + drift.z * drift.z);
            Float4A goal;
            float distance;
            float limit;
            if (degreesBetweenXYZ(directionXZ(runner->position, mover->pos), runner->direction) >
                90.0f) {
                goal = ahead;
                const float x = goal.x - mover->pos.x;
                const float z = goal.z - mover->pos.z;
                distance = sqrtf(x * x + z * z);
                limit = 45.0f;
            } else {
                distance = FUN_002a4840(mover->pos, runner->position, ahead, &goal);
                limit = 60.0f;
            }
            const Float4A direction = directionXZ(mover->pos, goal);
            bool isClear = false;
            if (mover->mesh) {
                Object016c7368 request(
                    mover->pos, Float4A(mover->pos.x + direction.x, mover->pos.y + direction.y,
                                        mover->pos.z + direction.z, mover->pos.w));
                request.unknown30 = &mover->point110;
                FUN_00912740(mover->mesh, &request);
                isClear = request.found == 0;
            }
            if (speed >= 1.1f && turn <= 90.0f && distance <= 1.35f) {
                const float angle = FUN_00441cd0(mover, goal - mover->pos);
                if (angle <= 90.0f && isClear) {
                    Float4A nearest;
                    const float aside = FUN_002a4840(
                        goal, mover->pos,
                        Float4A(mover->pos.x + mover->dirXZ.x, mover->pos.y + mover->dirXZ.y,
                                mover->pos.z + mover->dirXZ.z, mover->pos.w),
                        &nearest);
                    if (!(angle > 60.0f && aside > 0.3f) &&
                        runner->position.y - mover->pos.y < 0.4f) {
                        sendTarget(mover, 6);
                        isSent = true;
                    }
                }
            }
            if (speed <= (isClear ? 2.0f : 4.0f) && !isSent &&
                distance <= (mover->motion340->unknownb0 <= 0.2f ? 0.75f : 0.55f) &&
                FUN_00441cd0(mover, goal - mover->pos) <= limit) {
                sendTarget(mover, 7);
                isSent = true;
            }
        }
    }
    return isSent;
}

/* derived name: the arm at 0xac8c3a (that byte clear), a target sent by the way; true when one
 * was. A function by the witness sendNew() names: owner and target are fetched again here, behind
 * the test at 0xac89b1. It has one site. */
static bool sendOld(Mode00ac8170 *self, const Object00481ec0 *game, int way, int last)
{
    bool isSent = false;
    SimpleSoldierAi2Ext *mover = self->holder->owner;
    SoldierTarget *aim = mover->targetInfo->target40->activeTarget();
    const SoldierTargetPlayer *runner =
        aim && isA(aim, D_57d84e0) ? static_cast<SoldierTargetPlayer *>(aim) : 0;
    Float4A lower;
    FUN_0043c530(&lower, mover, false);
    const float rise = lower.y - mover->pos.y;
    const Part0043c0c0_348 *part = mover->unknown348;
    if (part->unknown58 == 2 && part->unknownd0 == 0) {
        if (last == way) {
            switch (way) {
            case 3:
                if (rise > 1.5f && rise < 1.9f) {
                    sendTarget(mover, 1);
                    isSent = true;
                } else {
                    Float4A top;
                    FUN_004553c0(&top, mover, false);
                    const float height = top.y - mover->pos.y;
                    if (height > 1.0f && height < 1.8f && mover->motion340->unknownd4 > 1.5f) {
                        sendTarget(mover, 5);
                        isSent = true;
                    }
                }
                break;
            case 2:
                if (rise >= -0.5f && rise <= 0.0f) {
                    sendTarget(mover, 4);
                    isSent = true;
                }
                break;
            case 1:
                if (rise >= 0.05f && rise <= 2.0f) {
                    if (rise > 0.65f) {
                        if (rise >= 1.5f)
                            sendTarget(mover, 1);
                        else
                            sendTarget(mover, 0);
                    } else {
                        sendTarget(mover, 2);
                    }
                    isSent = true;
                }
                break;
            }
        }
    } else if (rise >= 0.0f && way == 1 && rise <= 2.0f) {
        const Motion0043c0c0 *motion = mover->motion340;
        const float side = motion->unknownb0 <= 1.0f ? motion->unknownac : 0.0f;
        if (motion->unknownb0 > 1.0f || (!(side >= 0.3f) && side > -0.3f)) {
            const Float4A drift = mover->moves.mean(1.0f);
            const float turn = FUN_00441cd0(mover, drift);
            const float speed = sqrtf(drift.x * drift.x + drift.y * drift.y + drift.z * drift.z);
            if (rise > 0.65f && turn <= 90.0f && speed >= 1.1f) {
                const Float4A ahead = FUN_004ba640(runner, 0.6f, 0.5f);
                const float aheadX = ahead.x - runner->position.x;
                const float aheadZ = ahead.z - runner->position.z;
                const bool isMoving =
                    sqrtf(aheadX * aheadX + aheadZ * aheadZ) >= 1.0f && mover->unknown538 <= 3;
                Float4A goal;
                if (isMoving &&
                    FUN_00441a50(ahead - runner->position, mover->pos - runner->position) <= 60.0f)
                    FUN_002a4840(mover->pos, runner->position, ahead, &goal);
                else
                    goal = ahead;
                const float x = mover->pos.x - goal.x;
                const float z = mover->pos.z - goal.z;
                const float distance = sqrtf(x * x + z * z);
                const float limit = isMoving ? 90.0f : 60.0f;
                if (distance > (isMoving ? 1.3f - 0.8f : 1.3f) + speed * 0.1f &&
                    distance < (isMoving ? 1.55f : 1.45f) + speed * 0.1f) {
                    const Float4A toGoal = goal - mover->pos;
                    if (FUN_00441cd0(mover, toGoal) <= limit && mover->mesh) {
                        const float scale = 1.0f / distance;
                        Object016c7368 request(
                            mover->pos,
                            Float4A(toGoal.x * 1.5f * scale + mover->pos.x, mover->pos.y,
                                    toGoal.z * 1.5f * scale + mover->pos.z, mover->pos.w));
                        request.unknown30 = &mover->point110;
                        FUN_00912740(mover->mesh, &request);
                        if (request.found == 0) {
                            sendTarget(mover, 3);
                            return true;
                        }
                    }
                }
            }
            if (speed <= 2.0f && mover->unknown380->target >= 0 && mover->unknown380->target <= 7) {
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
    return isSent;
}

/* derived names: a mode's step. The owner's state refreshed as FUN_00ac7c90 does, then the way
 * chosen: 8 while the soldiers have a name at +0xe8 or its time is not up; else, by how far the
 * target stands and how high its two points are over the soldier, 2 or 3 where the soldiers grant
 * the claim, and 1 or 5 otherwise. Then a target sent by the way, and where none was, the
 * soldier's times and marks from 0xaca7d1 */
// NONMATCHING, the figures of the run before this text: 2,045 instructions against the base's
// 2,048 (a mini); 1,827 pair in a sequence match over mnemonic and operand kinds, a read by rip
// being one kind, and 929 of those are the same text, the offset by rip left out. 0xac93dc to
// 0xac96df pairs 91 of 129, 0xac97d7 to 0xac980b 0 of 13, 0xac980b to 0xac9915 16 of 46,
// 0xac9f1a to 0xaca065 40 of 54, 0xaca065 to 0xaca146 21 of 41. Of the callees named by
// their addresses FUN_002a4840, FUN_00455740, FUN_00488f70, FUN_004560f0, FUN_004593b0,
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
        if (soldiers->namee8.index == 0) {
            const float elapsed = soldiers->time44 - soldiers->timef0;
            if (soldiers->unknown8 ? elapsed >= 4.0f : elapsed >= 2.0f) {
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
                    if (distance <= 4.0f) {
                        Float4A lower;
                        Float4A upper;
                        FUN_004560f0(&lower, self->holder->owner, 0);
                        FUN_004553c0(&upper, self->holder->owner, false);
                        const float rise = lower.y - soldier->pos.y;
                        const float reach = upper.y - soldier->pos.y;
                        float ground = -0.15f;
                        float upperLimit = 1.1f;
                        float lowerLimit = 1.6f;
                        switch (last) {
                        case 2:
                            ground = -0.025f;
                            break;
                        case 3:
                            upperLimit = 1.0f;
                            lowerLimit = 1.4f;
                            break;
                        }
                        if (rise <= ground && D_57c9390->unknown38->unknown900->FUN_00488f70(
                                                  self->holder->owner, distance))
                            way = 2;
                        else if (rise >= lowerLimit && reach >= upperLimit &&
                                 D_57c9390->unknown38->unknown900->FUN_00488f70(self->holder->owner,
                                                                                distance))
                            way = 3;
                        else
                            way = 5;
                    } else {
                        way = 5;
                    }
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
            if (distance <= 4.0f) {
                Float4A lower;
                Float4A upper;
                FUN_0043c530(&lower, self->holder->owner, false);
                FUN_004553c0(&upper, self->holder->owner, false);
                const float rise = lower.y - soldier->pos.y;
                const float reach = upper.y - soldier->pos.y;
                float ground = -0.15f;
                float upperLimit = 1.25f;
                switch (last) {
                case 2:
                    ground = -0.025f;
                    break;
                case 3:
                    upperLimit = 1.0f;
                    break;
                }
                if (rise <= ground &&
                    D_57c9390->unknown38->unknown900->FUN_00488f70(self->holder->owner, distance))
                    way = 2;
                else if ((rise >= 1.5f ? reach >= upperLimit - 0.3f : reach >= upperLimit) &&
                         D_57c9390->unknown38->unknown900->FUN_00488f70(self->holder->owner,
                                                                        distance))
                    way = 3;
                else
                    way = 1;
            } else {
                way = 1;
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
        const int limit = time <= 0.0f ? 4 : 1; /* derived name */
        bool isBusy = true;                     /* derived name */
        if (count != 0 && !(!isResting && count < limit)) {
            isBusy = soldier->unknown5ac > 0.0f;
            isBusy |= soldier->time520 <= 1.0f;
            if (!isResting && !isBusy && soldier->unknown368 == -1 &&
                soldier->unknown380->target8 == 0) {
                sendTarget(soldier, 14);
                self->time = 0.5f;
            }
        } else if (count == 0 && isResting) {
            isBusy = false;
        } else {
            bool isSent = false;
            const Object00481ec0 *game = D_57c9390->unknown38->unknown900;
            if (game->namee8.index == 0 &&
                game->time44 - game->timef0 >= (game->unknown208 ? 1.0f : 4.0f) &&
                soldier->unknown48c && !(target->recognitionFlags & 0x80) &&
                soldier->unknown468 == 1 && target->unknown78 <= 3 &&
                self->holder->owner->isFree() && player && player->unknown5a1) {
                isSent = game->unknown208 ? sendNew(self, game, way, last)
                                          : sendOld(self, game, way, last);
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
                        bool isTurning = soldier->unknown468 == 0;
                        if (isTurning) {
                            const Motion0043c0c0 *motion = soldier->motion340;
                            float side = 0.0f;
                            bool isSteady = false;
                            if (motion->unknownb0 <= 1.0f) {
                                side = motion->unknownac;
                                isSteady = true;
                            }
                            if (isSteady && side >= -1.0f && side <= 1.25f)
                                isTurning = false;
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
        if (!isBusy) {
            soldier->source = &D_14f06c0[22];
            isHeld = true;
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

/* derived names: slot 3 of the vtable at 0x16b37d0 (its pointer at 0x16b37f8),
 * the vtable stored by FUN_00abf490, returns the address of the object at
 * 0x582bdd8: the int there holds the result of FUN_013baad0 for the string
 * "AIMODE_SOL_PlayerInterest" (its hash from FUN_013bad90), stored by the
 * file's initializer at 0xacb382, which registers Name's destructor (0x1331800) for it
 * with __cxa_atexit: a Name (tlg_game_name.h), interned as a copy
 * (`xor ecx, ecx`). The file's initializer FUN_00acb1a0 builds the vector
 * constants of tlg_game_vector.h and the file's names, below. Class and method
 * unknown. */
struct Object00acb190;

const Name *FUN_00acb190(const Object00acb190 *self) /* derived name */
{
    return &D_582bdd8;
}
