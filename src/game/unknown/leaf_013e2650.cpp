/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d3ef8.h"
#include "tlg_types.h"

/* derived names: slot 8 of the vtable at 0x16d42c0 (its pointer at
 * 0x16d4300): the base's slot 2 (FUN_013dfda0, tlg_game_object016d3ef8.h)
 * first, the two vectors at +0x70 cleared one by one (two 16-byte stores); then the
 * position and rotation of the target's first entry computed from the
 * model's pose of the first index unless the entry's int at +0x90 says they
 * are, the position copied to +0x90 and the int at +0xe0 set. The same
 * body as FUN_013e27f0 and FUN_013e2650 but for the clearing. Class and
 * method unknown. */
struct Pair013e2650 { /* derived name */
    Vec4 unknown0;    /* +0x0 */
    Vec4 unknown10;   /* +0x10 */
};

struct Object013e2650 : Object016d3ef8 { /* derived name */
    Pair013e2650 unknown70;              /* +0x70 */
    Vec4 unknown90;                      /* +0x90: the first entry's position */
    u8 unknowna0[0x40];
    int unknowne0; /* +0xe0 */
};

/* derived name: a vector of three lanes, the fourth not set. The base clears
 * +0x70 and +0x80 with a 16-byte store each (0x13e266a, 0x13e266f): zeros in
 * all four lanes would be one 32-byte store, as FUN_013e27f0's */
static inline Vec4 vector3(float x, float y, float z) /* derived name */
{
    Vec4 v;
    lane(v, 0) = x;
    lane(v, 1) = y;
    lane(v, 2) = z;
    return v;
}

// NONMATCHING: 38/44, 174 bytes as the base (single file). Left, as in FUN_013e27f0: two registers swapped: the
// bone's index is in r15 and the owner's pose address in r14 in the base (0x13e269a, 0x13e26a4).
void FUN_013e2650(Object013e2650 *self) /* derived name */
{
    self->Object016d3ef8::slot2();
    self->unknown70.unknown0 = vector3(0.0f, 0.0f, 0.0f);
    self->unknown70.unknown10 = vector3(0.0f, 0.0f, 0.0f);
    FadeTarget013d2490 *target = self->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[0];
    if (!entry.unknown90) {
        const int index = target->unknown28[0];
        FadeModel013d4610 *model = self->model;
        FUN_013ce2d0(&model->skeleton, &entry.unknown50.unknown0, index, model->skeleton.poses);
        FUN_013ce660(&model->skeleton, &entry.unknown50.unknown10, index, model->skeleton.poses);
        entry.unknown90 = 1;
    }
    self->unknown90 = _mm_load_ps(&entry.unknown50.unknown0.x);
    self->unknowne0 = 1;
}
