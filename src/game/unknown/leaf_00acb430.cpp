/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_direction.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object016aa220.h"
#include "tlg_game_object00459a00.h"
#include "tlg_game_object00abf490.h"
#include "tlg_game_part016a9a38_388.h"
#include "tlg_game_soldiers00481ec0.h"

/* derived names: the soldier AI mode "AIMODE_SOL_PlayerCondor" (its slot 3,
 * leaf_00acb930.cpp), whose vtable is at 0x16b3820, as its slot 6 reads it: the
 * modes' record at +0x8 */
struct Mode00acb430 {         /* derived name */
    u8 unknown0[8];           /* +0x0: the vtable pointer */
    Handle00acd950 *unknown8; /* +0x8 */
};

/* derived names: the world as seen from here */
struct World00acb430 { /* derived name */
    u8 unknown0[0x900];
    Object00481ec0 *soldiers900; /* +0x900 */
};

struct Object057c9390 { /* derived name: the object, seen from here */
    u8 unknown0[0x38];
    World00acb430 *world38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;
extern const Name D_57d5630;
extern const Source00459a00 D_14f0a88;
extern const Source00459a00 D_14f0ab4;

int FUN_00abfac0(Handle00acd950 *handle); /* derived name */

static inline float distanceXZ(const Float4A &a, const Float4A &b) /* derived name */
{
    const float x = a.x - b.x;
    const float z = a.z - b.z;
    return sqrtf(x * x + z * z);
}

/* derived name: the first machine asked for a state, none where it is in it */
static inline void ask(Machines00ad5370 *state, int value) /* derived name */
{
    state->current = state->target == value ? -1 : value;
}

/* derived name: whether no other soldier stands within 1 of this one in the
 * half before it (0xacb70f to 0xacb7a5) */
static inline bool isAlone(const Object00481ec0 *holder,
                           SimpleSoldierAi2Ext *soldier) /* derived name */
{
    for (const Ref00503fb0<SimpleSoldierAi2Ext> *it = holder->soldiers.begin(),
                                                *end = holder->soldiers.end();
         it != end; ++it) {
        const SimpleSoldierAi2Ext *other = it->get();
        if (other == soldier)
            continue;
        const Float4A to = other->pos - soldier->pos;
        if (to.x * to.x + to.y * to.y + to.z * to.z <= 1.0f && FUN_00441cd0(soldier, to) <= 90.0f)
            return false;
    }
    return true;
}

/* derived names: slot 6 of the vtable at 0x16b3820: the owner's state
 * refreshed as FUN_00ac7c90 does and its source set; a soldier with the motion
 * D_57d5630, or with four or more counted, is asked for the state 0 and, its
 * time past 1, sends its target under the key 14; one nearer than 2 to its
 * target is given the code 44. One not asked for the state 0 calls (the code
 * 91) between 3.5 and 8 from the target when no other stands before it and the
 * claim is its own, or sends the target under the key 12 */
/* NONMATCHING: 1263 of 1263 bytes, 280 of 282 instructions aligned, 263 in place. Open: in isAlone()
 * the base stores the count at 0xacb786 and reads it back at 0xacb797, both beside the call; ours
 * stores it at 0xacb73d and reads it back behind the branch. FUN_00441cd0 is only declared in the
 * measuring link. */
void FUN_00acb430(Mode00acb430 *self, float) /* derived name */
{
    SimpleSoldierAi2Ext *owner = self->unknown8->owner;
    const int value = FUN_00abfac0(self->unknown8);
    ask(owner->unknown380, value);
    SimpleSoldierAi2Ext *soldier = self->unknown8->owner;
    soldier->source = &D_14f0ab4;
    const bool still = soldier->motion340->name24 == D_57d5630;
    const int count = FUN_004593b0(soldier);
    bool settled = false;
    if (count != 0) {
        if (still || count >= 4) {
            const float time = soldier->time520;
            const float rest = soldier->unknown5ac;
            if (!(time <= 1.0f || rest > 0.0f)) {
                soldier->source = &D_14f0a88;
                if (!still && soldier->unknown368 == -1 && soldier->unknown380->target8 == 0 &&
                    soldier->suspend == 0 && !D_57c9390->world38->soldiers900->unknown1e6)
                    FUN_00abc5b0(soldier->list, 14, soldier->targetInfo->target50);
            }
            settled = true;
        }
    } else if (still) {
        soldier->source = &D_14f0a88;
        settled = true;
    }
    if (settled)
        ask(soldier->unknown380, 0);

    const SoldierTargetInfo *target = soldier->targetInfo->target50;
    float length = HUGE_VALF;
    if (target) {
        length = distanceXZ(soldier->pos, target->worldPosition());
        if (length < 2.0f)
            FUN_0043c0c0(soldier, 44);
    }

    if (!settled) {
        const int weapon = soldier->unknown368;
        if (soldier->isFree()) {
            Object00481ec0 *holder = D_57c9390->world38->soldiers900;
            if (weapon != 10 && soldier->time4a4 < holder->time44 && !soldier->part388->unknown40 &&
                soldier->part388->unknown3c <= 1) {
                const bool inReach = length > 3.5f && length <= 8.0f;
                if (inReach && (target->recognitionFlags & 2) && isAlone(holder, soldier) &&
                    holder->FUN_00488d80(soldier)) {
                    Part0043c0c0_348 *part = soldier->unknown348;
                    part->time38 = D_57c9390->world38->soldiers900->time44;
                    FUN_0043c0c0(soldier, 91);
                    settled = true;
                }
            }
        }
    }
    if (!settled) {
        SoldierTargetInfo *seen = soldier->targetInfo->target50;
        if (seen && !(seen->recognitionFlags & 0x80)) {
            const int weapon = soldier->unknown368;
            if (soldier->isFree() && soldier->unknown348->unknown58 == 2) {
                const int running = soldier->unknown348->unknownd0;
                if (weapon == 10 && running == 0 && soldier->suspend == 0 &&
                    !D_57c9390->world38->soldiers900->unknown1e6)
                    FUN_00abc5b0(soldier->list, 12, seen);
            }
        }
    }

    SimpleSoldierAi2Ext *last = self->unknown8->owner;
    if (last->unknown530 <= 2) {
        if (last->unknown530 > 0)
            last->unknown53c = 3;
        else
            last->unknown53c = 2;
    } else {
        last->unknown53c = 7;
    }
}
