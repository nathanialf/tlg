/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_job00d680b0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a9ef0.h"
#include "tlg_game_object057d6660.h"
#include "tlg_game_objects057c9390.h"

/* derived names: the items FUN_00482180 hands to its jobs: a navmesh at
 * +0x228 that the first of them gives to the record at +0x18 of the game
 * record */
struct Item00482180 { /* derived name */
    u8 unknown0[0x228];
    Navmesh *navmesh; /* +0x228 (SimpleSoldierAi2Ext registers +0x228 as "Navmesh") */
};

/* derived names: the object FUN_00482180 steps: its items at +0x18, the
 * running time at +0x38 (a double, kept as a float at +0x44 too), the step's
 * time at +0x48 and the one before at +0x4c, and the named object's four
 * words and three switches copied at +0x1f8 */
struct Object00482180 { /* derived name */
    u8 unknown0[0x18];
    Array05943280<Item00482180 *> items; /* +0x18 */
    u8 unknown30[0x8];
    double time; /* +0x38 */
    u8 unknown40[0x4];
    float timeFloat;    /* +0x44 */
    float step;         /* +0x48 */
    float previousStep; /* +0x4c */
    u8 unknown50[0x1a8];
    u32 unknown1f8[4]; /* +0x1f8 */
    bool unknown208;   /* +0x208 */
    bool unknown209;   /* +0x209 */
    bool unknown20a;   /* +0x20a */
};

static_assert(__builtin_offsetof(Object00482180, time) == 0x38, "the field's offset");
static_assert(__builtin_offsetof(Object00482180, unknown1f8) == 0x1f8, "the field's offset");

extern const Name D_57d6b8c;          /* derived name */
extern const Type00503fb0 *D_57d6660; /* derived name */

void FUN_004a3870(Object016a9ef0 *task);                     /* derived name */
void FUN_00911230(Objects057c9390 *owner, Navmesh *navmesh); /* derived name */

/* derived name: a job of FUN_004a3870 made for an item and the step */
static inline void post(Item00482180 *item, float step)
{
    Job00d680b0 *job = FUN_00d680b0(JobDescriptor00d680b0(FUN_004a3870));
    Object016a9ef0 *task = new (job->space()) Object016a9ef0(item, step);
    job->attach(task);
    job->release();
}

/* derived name: one step of `step` seconds: the time run on, the named
 * object's words and switches copied (cleared when there is none), a job
 * for each item and the first item's object given to the game record's
 * list, then one job with no item */
// NONMATCHING: 730 bytes for 736, 153 of 167 aligned, with leaf_00d6b750.cpp in the mini (the link drops the
// unread -1 for FUN_00d6b750, twice), every block in the base's order; left: the release's -1 in edx for ecx (attach()'s two loads are the base's
// since round 1674E: the ids are volatile, tlg_game_job00d680b0.h), and the
// switch at +0x20a: the base sinks its store into the join (`xor eax, eax` on the empty path, `setne al`), so
// the two paths met in a diamond when MergedLoadStoreMotion ran; here the lookup's failures reach the empty path
// directly and all seven clears become one 19-byte memset (round 1545B)
void FUN_00482180(Object00482180 *self, float step) /* derived name */
{
    self->previousStep = self->step;
    self->step = step;
    self->time += step;
    self->timeFloat = self->time;
    if (Object057d6660 *named = findNamedOf<Object057d6660>(D_57d6b8c, D_57d6660)) {
        self->unknown1f8[0] = named->unknown238[0];
        self->unknown1f8[1] = named->unknown238[1];
        self->unknown1f8[2] = named->unknown238[2];
        self->unknown1f8[3] = named->unknown238[3];
        self->unknown208 = named->unknown260 != 0;
        self->unknown209 = named->unknown264 != 0;
        self->unknown20a = named->unknown268 != 0;
    } else {
        self->unknown1f8[0] = 0;
        self->unknown1f8[1] = 0;
        self->unknown1f8[2] = 0;
        self->unknown1f8[3] = 0;
        self->unknown208 = false;
        self->unknown209 = false;
        self->unknown20a = false;
    }
    const int count = self->items.size();
    if (count != 0) {
        for (int i = 0; i < count; ++i)
            post(self->items[i], step);
        if (Navmesh *navmesh = self->items[0]->navmesh)
            FUN_00911230(D_57c9390->unknown18, navmesh);
    }
    post(0, step);
}
