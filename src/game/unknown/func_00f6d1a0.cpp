/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d3ad0.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00f6d1a0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 6 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c541c[25];
extern const char D_15c91d2[10];
extern const char D_15c91dc[10];
extern const char D_15c9538[11];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5acea90(D_15cb5dd, false);
Name D_5acea94(D_15cb5e6, false);
Name D_5ace904(D_15c9538, false);
Name D_5ace908(D_15c91dc, false);
Name D_5ace90c(D_15c91d2, false);
Name D_5ace900(D_15c541c, false);

/* FUN_013d4760 */
template void Array05943280<FadeEntry00f6d1a0>::resize(unsigned);

/* derived name: the fade's entries take their target's rotations (the
 * model's pose for each, +0x10 of a 0x40-byte pose), turned to w not
 * negative, and VECTOR_W at +0x60 */
void Object016d3ad0::slot2()
{
    state = 1;
    FadeTarget013d2490 *target = owner->target;
    for (int i = 0; i < target->count; ++i) {
        FadeEntry013d2490 &entry = entries.at(i);
        reinterpret_cast<Vector4 &>(entry.unknown50) =
            model->skeleton.poses[target->unknown28[i]].rotation;
        makeWPositive(entry.unknown50);
        setLanes(entry.unknown60, VECTOR_W);
    }
}

/* derived name: this file's copy of FUN_013d2570 (func_00f509e0.cpp) */
void Object016d3ad0::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013d4aa0() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d3b18 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_013d5a70 */
class Object016d3b18 : public FadeRig013d1440 /* derived name */
{
  public:
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d3b18();

    int unknown48; /* +0x48: zero from the constructor, after the vptr (inlined into FUN_00f59e00 here) */
};

/* FUN_013d5c30 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_013d5c20): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d3b18::~Object016d3b18()
{
    for (unsigned i = 0; i < elements.size(); ++i) {
        if (elements.at(i)) {
            delete elements.at(i);
            elements.at(i) = 0;
        }
    }
    elements.clear();
}

/* derived name: this file's copy of FUN_013d1440 (func_00f509e0.cpp) */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 360 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_013d5a70(Object016d3b18 *self) /* derived name */
{
    FadeTarget013d2490 *target = self->target;
    for (int i = 0; i < target->count; ++i) {
        FadeTargetEntry013d2490 &entry = target->entries[i];
        FadeModel013d4610 *model = self->model;
        const int index = target->unknown28[i];
        FUN_013ce2d0(&model->skeleton, &entry.unknown50, index, model->skeleton.poses);
        FUN_013ce660(&model->skeleton, &entry.unknown60, index, model->skeleton.poses);
        takePose(entry.unknown70, self->model, target->unknown28[i]);
    }
}

/* derived name: the work slot 4 of each class derived from Object016ca148
 * hands its two constants to (leaf_00f66e00.cpp) */
void FUN_00f67000(Object016ca148 *self, int, u64); /* derived name */

/* derived names: the fade's target entry of a joint, its position (+0x50)
 * and rotation (+0x60) computed from the model's pose on first use, the
 * entry's int at +0x90 set (func_00fba4b0.cpp's joint() in this unit) */
static inline FadeTargetEntry013d2490 &joint(Object016d3ad0 *fade, const int &i) /* derived name */
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[i];
    if (!entry.unknown90) {
        FadeSkeleton013ce2d0 &skeleton = fade->model->skeleton;
        const int index = target->unknown28[i];
        FUN_013ce2d0(&skeleton, &entry.unknown50, index, skeleton.poses);
        FUN_013ce660(&skeleton, &entry.unknown60, index, skeleton.poses);
        entry.unknown90 = 1;
    }
    return entry;
}

/* derived names: the classes over Object016ca148 whose slot 4 (the key
 * function) does more than hand its constants over: each takes the record of
 * its kind from the table at +0x128 (a static record of zeros and VECTOR_W
 * when there is none) and sets the rotation of the fade's fifth entry's
 * second frame from it, relative to the joint of the fifth target entry's
 * parent */
class Object016bf670 : public Object016ca148 /* derived name */
{
  public:
    virtual void slot4();
};

/* FUN_00f691a0 */
// NONMATCHING: 46/129, 574 bytes against 569 (round 1151B, four compiles): the loop is the base's (an
// unsigned counter through at(int): the index sign-extended and scaled each pass, no pointer induction);
// left: (1) the static's three zero words stored one by one in the base, the first two merged into a
// qword here (MergeConsecutiveStores takes a run of one memory type: are the three ints of different
// types?); (2) the record's copy: the base moves +0x0 and +0x10 with `vmovaps` and the last 12 bytes as a
// dword and a qword (a member-wise copy whose second group of 0x1c bytes is one memcpy: the member at
// +0x0 a type with a user copy constructor, the rotation and the ints trivially copied), here the
// rotation goes as four dwords (Float4A's user copy constructor)
void Object016bf670::slot4()
{
    FUN_00f67000(this, 0, 4);
    const Record00f691a0 *found = 0;
    for (unsigned i = 0; i < entries128.size(); ++i) {
        if (entries128.at(i).kind == 4) {
            found = &entries128.at(i).record;
            break;
        }
    }
    if (!found) {
        static const Record00f691a0 D_5ace970;
        found = &D_5ace970;
    }
    const Record00f691a0 record = *found;
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[4].parent);
    const Float4A inverse(-lane(parent.unknown60, 0), -lane(parent.unknown60, 1),
                          -lane(parent.unknown60, 2), lane(parent.unknown60, 3));
    Float4A rotation;
    FUN_013439c0(&rotation, &inverse, &record.rotation);
    reinterpret_cast<Float4A &>(entries.at(4).unknown20.unknown10) = rotation;
    entries.at(4).unknown40 |= 4;
    unknown6c = 1;
}
