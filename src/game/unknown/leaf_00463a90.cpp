/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_component0043c0c0.h"
#include "tlg_game_direction.h"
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

/* from one limit to another by the square of a weight from 0 to 1: 1 to 2 (0x4642e2)
 * and 6 to 10 (0x464acb) here, 4 to 22 in FUN_00abfac0 (0xabfba4) */
static inline float easeIn(float from, float to, float weight) /* derived name */
{
    return from + (to - from) * weight * weight;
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
    return distance <= 40.0f && height >= -4.0f && height <= 6.0f ? 1 : -1;
}

/* the soldier's part at +0x388 brought up to date, a frame long: while the manager's target at
 * +0x48 is the condor, the condor's nearest point and its distance, whether the soldier may come
 * at it, the two limits it keeps between, and the state at +0x48 with its time; once it is not, the
 * part is made as new. One caller, FUN_004477a0 (0x447ecd). */
// NONMATCHING: every instruction is the base's (884 of 884, 4186 bytes) but r14 and r15 change
// places: `info` is in r15 in the base, in r14 here. The allocator gives `tail` the
// register of the lighter of soldier and condor, and here soldier is 0.27 percent the heavier.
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

    const Float4A toCondor = condor->position - soldier->pos;
    const bool away = distanceXZ(soldier->pos, condor->position) > 50.0f || toCondor.y > 10.0f ||
                      toCondor.y < -5.0f;
    SoldierTargetCondor::Nearest004b3310 nearest;
    condor->FUN_004b3310(soldier->pos.x, soldier->pos.z, &nearest);
    part->unknown0 = nearest.point;
    part->unknown14 = nearest.distance;
    part->unknown18 = distanceXZ(soldier->pos, part->unknown0);
    part->unknown38 = nearest.along;

    int state = info->shown() ? rangeState(part->unknown18, toCondor.y) : -1;

    const Game057c9390 *world = D_57c9390;
    if (part->unknown30 + 8.0f < world->world38->soldiers900->time44)
        part->unknown2c = 0.0f;

    if (!away) {
        Float4A onNeck;
        Float4A onBack;
        const Float4Data &at = soldier->pos;
        Float4A point(at.x, at.y + 1.5f, at.z, at.w);
        const Float4A &head = condor->entries[0].point;
        const Float4A &shoulder = condor->entries[13].point;
        const Float4A &tail = condor->entries[11].point;
        const float neck = FUN_002a4840(point, head, shoulder, &onNeck);
        const float back = FUN_002a4840(point, shoulder, tail, &onBack);
        if (std::min(neck, back) <= 1.0f || condor->chainsApart(point, 0.5f, 0.25f))
            part->unknown10 = world->world38->soldiers900->time44 + 0.1f;
    }

    float near = 0.5f;
    float far = 1.25f;
    const int mode = soldier->modes->mode ? soldier->modes->mode->kind : -1;
    const SoldierTargetInfo *other = soldier->targetInfo->target50;
    bool climbing = false;
    if (other)
        climbing = targetKind(other) == 11;
    bool engaged = mode == 3;
    engaged |= climbing;
    const Object016b2d48 *interest = static_cast<const Object016b2d48 *>(condor->held648.get());
    const bool noticed = interest && (interest->recognitionFlags & 0x1000);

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
            const float along = nearest.along;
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
                if (toCondor.y > 2.5f && engaged && !(info->recognitionFlags & 0x40)) {
                    far = easeIn(1.0f, 2.0f, weight);
                } else {
                    bool steady = true;
                    if (mode != 3 && soldier->state390) {
                        steady = soldier->state390->unknown30 == 0;
                        steady |= climbing;
                    }
                    if (steady)
                        far = easeIn(1.0f, 2.0f, weight);
                    else
                        far = easeIn(6.0f, 10.0f, weight);
                }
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
                if (nearest.along > 0.1f && part->unknown18 <= 12.0f) {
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
                if (nearest.along < 0.1f && part->unknown18 <= 6.0f) {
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
                if (nearest.along > 0.1f && part->unknown18 <= 6.5f) {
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
        if (part->unknown42 && soldier->unknown368 != 9 && other == info && toCondor.y >= 0.0f) {
            if (toCondor.y >= 3.0f) {
                const float base = toCondor.y + 4.0f;
                const float extra = soldier->unknown368 == 10 ? 10.0f : 4.0f;
                near = std::max(near, extra + base);
                far = std::max(far, extra + base * 1.5f);
            } else if (info->unknown78 >= 16) {
                const float base = toCondor.y + 4.0f;
                near = std::max(near, base * 1.5f);
                far = std::max(far, base * 2.0f);
            } else if (toCondor.y > 1.5f && soldier->unknown495) {
                const float base = toCondor.y + 2.0f;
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

    const int next = soldier->nextCondorState(part, noticed);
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
        FUN_004a6bf0(D_57d6c20[1 - distant].name, D_57d6b8c, soldier->node->name);
        part->unknown54 = distant;
    }
}
