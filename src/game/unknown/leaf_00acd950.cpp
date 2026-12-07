/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_component0043c0c0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the function at 0x16b39a0 (a vtable slot; its vtable without
 * a row): through the pointer at +0x8 to the record whose first field points
 * to the owner, stores what FUN_00abfac0 returns for that record at +0x4 of
 * the owner's state at +0x380, or -1 when it equals the state's int at +0x0,
 * then points the owner's field at +0x430 to the object at 0x14f0820. Class
 * and method unknown; the types beyond their widths are not traced. */
struct Handle00acd950 {       /* derived name */
    Component0043c0c0 *owner; /* +0x0 */
};

struct Object00acd950 {       /* derived name */
    u8 unknown0[8];           /* +0x0: the vtable pointer */
    Handle00acd950 *unknown8; /* +0x8 */
};

extern const u8 D_14f0820[]; /* the type is not traced */

int FUN_00abfac0(Handle00acd950 *handle); /* derived name */

void FUN_00acd950(Object00acd950 *self) /* derived name */
{
    Component0043c0c0 *owner = self->unknown8->owner;
    int value = FUN_00abfac0(self->unknown8);
    State00acd950 *state = owner->unknown380;
    state->unknown4 = state->unknown0 == value ? -1 : value;
    self->unknown8->owner->unknown430 = D_14f0820;
}

/* derived names: the world as seen from here: the record at +0x900 of the
 * record at +0x38 of the object at 0x57c9390 holds the time at +0x44
 * (leaf_00ad11a0.cpp's view) and, at +0x18 of its member at +0x50, the
 * object whose pointer at +0x5b8 FUN_00ad1cc0 compares by name */
struct Holder00acd5b0 { /* derived name */
    u8 unknown0[0x5b8];
    Object016b9108 *unknown5b8; /* +0x5b8 */
};

struct Member00acd5b0_50 { /* derived name */
    u8 unknown0[0x18];
    Holder00acd5b0 *unknown18; /* +0x18 */
};

struct Member00acd5b0_900 { /* derived name */
    u8 unknown0[0x44];
    float time44; /* +0x44 */
    u8 unknown48[0x8];
    Member00acd5b0_50 *unknown50; /* +0x50 */
    u8 unknown58[0xe4];
    bool unknown13c; /* +0x13c: FUN_00ac1020 sends no code while it is set */
    u8 unknown13d[0x2];
    bool unknown13f; /* +0x13f: the same */
};

struct Member00acd5b0_38 { /* derived name */
    u8 unknown0[0x900];
    Member00acd5b0_900 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name: the object, seen from here */
    u8 unknown0[0x38];
    Member00acd5b0_38 *unknown38; /* +0x38 */
};

/* the record FUN_00a285e0 returns: a time at +0x38 (leaf_00ad11a0.cpp
 * reads its trophy thresholds) */
struct Thresholds00a285e0 { /* derived name */
    u8 unknown0[0x38];
    float unknown38; /* +0x38 */
};

struct Member05938c40_f68; /* derived name */

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0xf68];
    Member05938c40_f68 *unknownf68; /* +0xf68 */
};

extern Object057c9390 *D_57c9390;
extern Object05938c40 *D_5938c40;
extern Name D_582c380; /* "s_Cling_Start" (leaf_00acd760.cpp) */

Thresholds00a285e0 *FUN_00a285e0();                              /* derived name */
void FUN_00cb5f90(Member05938c40_f68 *member, const char *name); /* derived name */

/* derived names: a soldier AI mode whose vtable is at 0x16b3910 (stored by
 * FUN_00abf490; slots 2, 3 and 5 are FUN_00acd550, FUN_00acd760 and
 * FUN_00acd590): its owner's record at +0x8, its step at +0x18 (reset to 0
 * by slot 5) and two times at +0x1c and +0x20 */
struct Mode00acd5b0 {         /* derived name */
    u8 unknown0[8];           /* +0x0: the vtable pointer */
    Handle00acd950 *unknown8; /* +0x8 */
    u8 unknown10[0x8];
    int step;     /* +0x18 */
    float time1c; /* +0x1c */
    float time20; /* +0x20 */
};

/* derived names: slot 6 of the vtable at 0x16b3910: the owner's state
 * refreshed as FUN_00acd950 does, then one step of the soldier hanging on
 * the back: 0, the owner in the motion "s_Cling_Start" starts the clinging
 * (else code 0x69 goes to the owner, FUN_0043c0c0); 1, clinging: past the
 * threshold's time the trophy "TROPHY_Hang_on_Soldier_Back" is unlocked,
 * and the step moves on unless the world's held object has the owner's
 * node's name; 2, the time noted; 3, a quarter of a second later, step 4.
 * Class and method unknown. */
void FUN_00acd5b0(Mode00acd5b0 *self) /* derived name */
{
    Component0043c0c0 *owner = self->unknown8->owner;
    int value = FUN_00abfac0(self->unknown8);
    State00acd950 *state = owner->unknown380;
    state->unknown4 = state->unknown0 == value ? -1 : value;
    switch (self->step) {
    case 0:
        if (self->unknown8->owner->motion340->name24 == D_582c380) {
            self->step = 1;
            self->time20 = D_57c9390->unknown38->unknown900->time44;
        } else {
            FUN_0043c0c0(self->unknown8->owner, 0x69);
        }
        break;
    case 1: {
        float elapsed = D_57c9390->unknown38->unknown900->time44 - self->time20;
        if (elapsed > FUN_00a285e0()->unknown38)
            FUN_00cb5f90(D_5938c40->unknownf68, "TROPHY_Hang_on_Soldier_Back");
        Holder00acd5b0 *holder = D_57c9390->unknown38->unknown900->unknown50->unknown18;
        Object016b85e0 *node;
        if (!holder || !(node = self->unknown8->owner->node) || !holder->unknown5b8 ||
            !(holder->unknown5b8->name == node->name))
            self->step = 2;
        break;
    }
    case 2:
        self->time1c = D_57c9390->unknown38->unknown900->time44;
        self->step = 3;
        break;
    case 3:
        if (D_57c9390->unknown38->unknown900->time44 - self->time1c > 0.25f)
            self->step = 4;
        break;
    }
}

/* derived names: slot 6 of the vtable at 0x16b35a0, the soldier AI mode
 * whose slot 5 is FUN_00ac0fe0 (leaf_00ac0fe0.cpp, Mode00ac0fe0: the same
 * class, its fields read there as an int and a float). The owner's time
 * noted at +0x1c while its flag at +0x48b is clear; a target at +0x40 of its
 * record at +0x350 with bit 7 of +0x58 set marks +0x19 with the time at
 * +0x20, a mark half a second old is cleared; while +0x18 is clear and the
 * owner's record at +0x348 has its int at +0x58 or the flag at +0x48f is
 * set, +0x18 is set once the time since +0x1c passes the distance across x
 * and z from the last point of the owner's history to its position plus 1
 * (below half a unit) or half of it plus 1.5. Then the state refreshed as
 * FUN_00acd950's, a 6 from FUN_00abfac0 taken as 0 unless +0x18 is set,
 * the object at 0x14f09d8 into +0x430, 10 into +0x53c, and code 0x38 to
 * the owner when the target at +0x50 is there without bit 7, the world's
 * two flags are clear, +0x18 is set and the same records' test holds */
struct Mode00ac1020 {         /* derived name */
    u8 unknown0[8];           /* +0x0: the vtable pointer */
    Handle00acd950 *unknown8; /* +0x8 */
    u8 unknown10[0x8];
    bool ready;  /* +0x18 */
    bool marked; /* +0x19 */
    u8 unknown1a[0x2];
    float start;    /* +0x1c */
    float markedAt; /* +0x20 */
};

extern const u8 D_14f09d8[]; /* the type is not traced */

void FUN_00ac1020(Mode00ac1020 *self) /* derived name */
{
    Component0043c0c0 *owner = self->unknown8->owner;
    const float time = owner->time520;
    if (!owner->unknown48b)
        self->start = time;
    Target0043c0c0 *target = owner->targetInfo->target40;
    if (target && (target->flags58 & 0x80)) {
        self->marked = true;
        self->markedAt = time;
    }
    if (self->marked && self->markedAt + 0.5f < time)
        self->marked = false;
    if (!self->ready && (owner->unknown348->unknown58 != 0 || owner->unknown48f)) {
        const float elapsed = time - self->start;
        const unsigned count = owner->history.size();
        const Float4A &last = count ? owner->history.at(count - 1) : owner->pos;
        const float dx = owner->pos.x - last.x;
        const float dz = owner->pos.z - last.z;
        const float distance = sqrtf(dx * dx + dz * dz);
        if (distance < 0.5f)
            self->ready = elapsed > distance + 1.0f;
        else if (elapsed > distance * 0.5f + 1.5f)
            self->ready = true;
    }
    int value = FUN_00abfac0(self->unknown8);
    if (value == 6 && !self->ready)
        value = 0;
    State00acd950 *state = owner->unknown380;
    state->unknown4 = state->unknown0 == value ? -1 : value;
    owner->unknown430 = D_14f09d8;
    owner->unknown53c = 10;
    Target0043c0c0 *other = owner->targetInfo->target50;
    if (other && !(other->flags58 & 0x80)) {
        Member00acd5b0_900 *world = D_57c9390->unknown38->unknown900;
        if (!world->unknown13c && !world->unknown13f && self->ready &&
            (owner->unknown348->unknown58 != 0 || owner->unknown48f))
            FUN_0043c0c0(self->unknown8->owner, 0x38);
    }
}
