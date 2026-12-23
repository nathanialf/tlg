/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_component0043c0c0.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object016aa1b0.h"
#include "tlg_game_object016b2d48.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_part016a9a38_388.h"
#include "tlg_game_segment002a4840.h"
#include "tlg_game_soldiers00481ec0.h"
#include "tlg_libc.h"
#include "tlg_math.h"

extern const Type00503fb0 *D_57d7b20; /* derived name: SoldierTargetCondor's type */

/* a kind and its name, as in func_004a0450.cpp's lists */
struct Valued004a0450 { /* derived name */
    int value;
    Name name; /* +0x4 */
};

extern Valued004a0450 D_57d6c20[]; /* derived name */
extern Name D_57d6b8c;             /* derived name */

void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */
void FUN_0045b650(const Object016b9108 *object);                             /* derived name */

/* the distance over the ground */
static inline float distanceXZ(const Float4A &a, const Float4A &b) /* derived name */
{
    const float x = a.x - b.x;
    const float z = a.z - b.z;
    return sqrtf(x * x + z * z);
}

static inline float distanceSquared(const Float4A &a, const Float4A &b) /* derived name */
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return x * x + y * y + z * z;
}

/* the kind of the target while it was taken, else -1 */
static inline int targetKind(const SoldierTargetInfo *info) /* derived name */
{
    const SoldierTarget *target = info->activeTarget();
    return target ? target->kind : -1;
}

/* 1 for a condor within 40 over the ground and from 4 below the soldier to 6 above, else -1 */
static inline int rangeState(float distance, float height) /* derived name */
{
    int state = 1;
    if (distance > 40.0f)
        state = -1;
    if (height < -4.0f)
        state = -1;
    if (height > 6.0f)
        state = -1;
    return state;
}

/* the state (+0x48) to go to: in the modes other than 7 only 3, once the time at +0x2c is above
 * 4 */
static inline int nextState(const Part016a9a38_388 *part, const Component0043c0c0 *soldier,
                            bool noticed) /* derived name */
{
    const State00abf750 *mode = soldier->modes->mode;
    if (!mode || mode->kind != 7)
        return part->unknown2c > 4.0f ? 3 : 0;
    if (soldier->unknown368 == 9)
        return 0;
    if (part->unknown2c > 4.0f)
        return 3;
    if (soldier->unknown499)
        return 1;
    if (soldier->state390 && soldier->state390->unknown3a)
        return 1;
    if (soldier->unknown368 != 10 && noticed)
        return 1;
    switch (part->unknown48) {
    case 3:
        return 0;
    case 1:
        if (part->unknown24 < 0.0f || part->unknown50 > 8.0f)
            return 0;
        return 1;
    case 0:
        if (part->unknown24 > 4.0f)
            return 1;
        return part->unknown28 <= 7.0f ? 0 : 2;
    default:
        return part->unknown28 > 2.0f ? part->unknown48 : 0;
    }
}

/* the soldier's part at +0x388 brought up to date, a frame long: while the manager's target at
 * +0x48 is the condor, the condor's nearest point and its distance, whether the soldier may come
 * at it, the two limits it keeps between, and the state at +0x48 with its time; once it is not, the
 * part is made as new. One caller, FUN_004477a0 (0x447ecd). */
// NONMATCHING: 0.93 aligned. Left, in the base's order: 0x463ddb (the join of `away` before the
// world is loaded, so the world keeps a register), 0x463e37 (the point's z and w one 8-byte load
// here, two of 4 in the base), 0x4642b5 (`engaged` tested alone), the arms at 0x4642e2, 0x464687,
// 0x46489c (+0x48 read again), nextState()'s ladder at 0x46491a, 0x4649d9, 0x464a2d.
void FUN_00463a90(Part016a9a38_388 *part, Component0043c0c0 *soldier,
                  float elapsed) /* derived name */
{
    const SoldierTargetInfo *info = soldier->targetInfo->target48;
    if (!(info && info->taken87 && info->soldierTarget.get() &&
          isA(info->soldierTarget.get(), D_57d7b20))) {
        if (part->unknown41)
            part->reset();
        return;
    }
    const SoldierTargetCondor *condor =
        static_cast<const SoldierTargetCondor *>(info->soldierTarget.get());
    part->unknown41 = true;
    part->unknown42 = info->shown();

    const float height = condor->position.y - soldier->pos.y;
    const bool away =
        distanceXZ(soldier->pos, condor->position) > 50.0f || height > 10.0f || height < -5.0f;
    SoldierTargetCondor::Nearest004b3310 nearest;
    condor->FUN_004b3310(soldier->pos.x, soldier->pos.z, &nearest);
    part->unknown0 = nearest.point;
    part->unknown14 = nearest.distance;
    part->unknown18 = distanceXZ(soldier->pos, part->unknown0);
    part->unknown38 = nearest.along;

    int state = info->shown() ? rangeState(part->unknown18, height) : -1;

    const Game057c9390 *world = D_57c9390;
    if (part->unknown30 + 8.0f < world->world38->soldiers900->time44)
        part->unknown2c = 0.0f;

    if (!away) {
        Float4A onNeck;
        Float4A onBack;
        Float4A point(soldier->pos.x, soldier->pos.y + 1.5f, soldier->pos.z, soldier->pos.w);
        const float neck =
            FUN_002a4840(point, condor->entries[0].point, condor->entries[13].point, &onNeck);
        const float back =
            FUN_002a4840(point, condor->entries[13].point, condor->entries[11].point, &onBack);
        if (std::min(neck, back) <= 1.0f || condor->chainsApart(point, 0.5f, 0.25f))
            part->unknown10 = world->world38->soldiers900->time44 + 0.1f;
    }

    float near = 0.5f;
    float far = 1.25f;
    const int mode = soldier->modes->mode ? soldier->modes->mode->kind : -1;
    const SoldierTargetInfo *other = soldier->targetInfo->target50;
    const bool climbing = other && targetKind(other) == 11;
    const bool engaged = mode == 3 || climbing;
    const Object016b2d48 *interest = static_cast<const Object016b2d48 *>(condor->held648.get());
    const bool noticed = interest && (interest->recognitionFlags & 0x1000);

    const float along = nearest.along;

    const bool inside =
        world->world38->soldiers900->time134 >= world->world38->soldiers900->time44 &&
        info->shown() && part->unknown18 <= (part->unknown43 ? 21.0f : 16.0f);
    if (inside) {
        if (part->unknown4c == 0)
            part->unknown4c = 1;
        part->unknown45 = part->unknown4c == 1 && !engaged;
    } else {
        if (part->unknown4c == 1)
            part->unknown4c = 2;
        part->unknown45 = false;
    }

    if (part->unknown45) {
        near = 6.0f;
        far = 16.0f;
    } else if (state > 0) {
        if (!(soldier->unknown368 == 10 || noticed) && soldier->unknown348->unknownd0 == 0 &&
            !soldier->targetInfo->unknown80 && !soldier->targetInfo->unknown78) {
            const bool own = interest && soldier->node == interest->held28.get();
            if (own || along >= 0.5f) {
                if (part->unknown24 >= 0.0f)
                    part->unknown24 = -elapsed;
                else
                    part->unknown24 -= elapsed;
            } else {
                if (part->unknown24 >= 0.0f)
                    part->unknown24 += elapsed;
                else
                    part->unknown24 = 0.0f;
            }
            if (own)
                part->unknown28 += elapsed;

            const bool close =
                climbing && distanceSquared(soldier->targetInfo->target50->worldPosition(),
                                            soldier->pos) <= 16.0f;
            if (part->unknown48 == 0 && !close) {
                const float weight = own ? 1.0f : std::max(std::min(1.0f, along + 0.5f), 0.0f);
                if (!(height > 2.5f && engaged && !(info->recognitionFlags & 0x40)) &&
                    soldier->state390 && mode != 3 && soldier->state390->unknown30 && !climbing)
                    far = weight * weight * 4.0f + 6.0f;
                else
                    far = weight * weight + 1.0f;
                near = far * 0.5f;
            }
        }
        if (near > far) {
            const float limit = near;
            near = far;
            far = limit;
        }
    }

    bool reachable = false;
    if (soldier->unknown348->unknownd0 == 0) {
        if (state > 0) {
            /* what the condor is at (+0x6f0): 1 and 2 by the place along the neck, 3 by the
             * entry 4 too */
            switch (condor->unknown6f0) {
            case 0:
                break;
            case 1:
                if (along > 0.1f && part->unknown18 <= 12.0f) {
                    if (mode == 3) {
                        if (condor->unknown6f4 > 0.25f) {
                            near = std::max(near, 4.0f);
                            far = std::max(far, 6.0f);
                        }
                    } else {
                        near = std::max(near, 6.0f);
                        far = std::max(far, 8.0f);
                    }
                    reachable = true;
                }
                break;
            case 2:
                if (along < 0.1f && part->unknown18 <= 6.0f) {
                    if (mode == 3) {
                        if (condor->unknown6f4 > 0.25f) {
                            near = std::max(near, 4.0f);
                            far = std::max(far, 6.0f);
                        }
                    } else {
                        near = std::max(near, 6.0f);
                        far = std::max(far, 8.0f);
                    }
                    reachable = true;
                }
                break;
            case 3:
                if (along > 0.1f && part->unknown18 <= 6.5f) {
                    near = std::max(near, 4.0f);
                    far = std::max(far, 7.0f);
                    reachable = true;
                } else if (distanceXZ(soldier->pos, condor->entries[4].point) <= 4.0f) {
                    near = std::max(near, 6.0f);
                    far = std::max(far, 12.0f);
                    reachable = true;
                }
                break;
            default:
                reachable = part->unknown18 <= 12.0f;
                break;
            }
            if (part->unknown18 <= far) {
                state = part->unknown18 <= near ? 3 : 2;
                reachable = reachable || part->unknown18 <= std::max(near - 1.5f, 0.5f);
            }
        }
        if (part->unknown42 && soldier->unknown368 != 9 && height >= 0.0f && other == info) {
            if (height >= 3.0f) {
                const float base = height + 4.0f;
                const float extra = soldier->unknown368 == 10 ? 10.0f : 4.0f;
                near = std::max(near, extra + base);
                far = std::max(far, extra + base * 1.5f);
            } else if (info->unknown78 >= 16) {
                const float base = height + 4.0f;
                near = std::max(near, base * 1.5f);
                far = std::max(far, base * 2.0f);
            } else if (height > 1.5f && soldier->unknown495) {
                const float base = height + 2.0f;
                near = std::max(near, base * 1.5f);
                far = std::max(far, base * 2.0f);
            }
        }
    }

    if (part->unknown48 == 3) {
        near = 0.25f;
        far = 0.5f;
    } else if (part->unknown43) {
        const float extra = std::max((far - near) * 0.5f, 1.0f);
        near += extra;
        far += extra;
    }
    part->unknown1c = near;
    part->unknown20 = far;
    part->unknown3c = state;
    part->unknown40 = reachable;
    part->unknown43 = part->unknown18 <= far;

    const int next = nextState(part, soldier, noticed);
    if (part->unknown48 == next) {
        part->unknown50 += elapsed;
    } else if (next != 0) {
        const int last = part->unknown48;
        part->unknown48 = next;
        part->unknown50 = 0.0f;
        if (last == 0)
            FUN_0045b650(soldier->node);
    } else {
        if (part->unknown24 > 0.0f)
            part->unknown24 = 0.0f;
        part->unknown48 = 0;
        part->unknown50 = 0.0f;
    }

    const bool distant = far >= 1.5f;
    if (part->unknown54 != distant) {
        FUN_004a6bf0(D_57d6c20[!distant].name, D_57d6b8c, soldier->node->name);
        part->unknown54 = distant;
    }
}
