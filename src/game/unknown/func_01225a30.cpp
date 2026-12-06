/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d6a90.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_01225a30 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c9538[11];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad7910(D_15cb5dd, false);
Name D_5ad7914(D_15cb5e6, false);
Name D_5ad7790(D_15c9538, false);

/* FUN_01478c90 */
template void Array05943280<FadeEntry01225a30>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d6a90::slot2()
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
void Object016d6a90::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_01478dc0() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d6ad8 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_01479d90 */
class Object016d6ad8 : public FadeRig013d1440 /* derived name */
{
  public:
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d6ad8();

    int unknown48; /* +0x48: zero from the constructor, after the vptr (inlined into FUN_0121a680 here) */
};

/* FUN_01479f50 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_01479f40): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d6ad8::~Object016d6ad8()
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
void FUN_01479d90(Object016d6ad8 *self) /* derived name */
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

/* derived name: the work slot 4 of each class derived from Object016ca810
 * begins with (leaf_01223180.cpp) */
void FUN_012231b0(Object016ca810 *self, int, u64); /* derived name */

/* derived names: three more of the eight classes over Object016ca810
 * (vtables 0x16c2258, 0x16c22f8 and 0x16c2348, made by FUN_0121a680), each
 * giving slot 4 and nothing else: after the shared work for its kind, the
 * fade entry of that kind takes the rotation of the element of that kind
 * (a copy of it first, `vmovaps [rbp-0x40], xmm0`, read back after the
 * entries are), the entry's flag 1 is set and the object's word at +0x6c.
 * They are in this file for its VECTOR_W (0x5ad7780), which the value made
 * when no element has the kind copies. */
class Object016c2258 : public Object016ca810 /* derived name */
{
  public:
    virtual void slot4();
};

class Object016c22f8 : public Object016ca810 /* derived name */
{
  public:
    virtual void slot4();
};

class Object016c2348 : public Object016ca810 /* derived name */
{
  public:
    virtual void slot4();
};

/* FUN_01224ff0 */
void Object016c2258::slot4()
{
    FUN_012231b0(this, 0, 5);
    const Rotation01225c30 rotation = valueOf(5).rotation;
    reinterpret_cast<Rotation01225c30 &>(entries.at(5).unknown0.unknown10) = rotation;
    entries.at(5).unknown40 |= 1;
    unknown6c = 1;
}

/* FUN_01225470 */
void Object016c22f8::slot4()
{
    FUN_012231b0(this, 0, 17);
    const Rotation01225c30 rotation = valueOf(17).rotation;
    reinterpret_cast<Rotation01225c30 &>(entries.at(17).unknown0.unknown10) = rotation;
    entries.at(17).unknown40 |= 1;
    unknown6c = 1;
}

/* FUN_012255c0 */
void Object016c2348::slot4()
{
    FUN_012231b0(this, 0, 18);
    const Rotation01225c30 rotation = valueOf(18).rotation;
    reinterpret_cast<Rotation01225c30 &>(entries.at(18).unknown0.unknown10) = rotation;
    entries.at(18).unknown40 |= 1;
    unknown6c = 1;
}

/* derived name: a fourth of the eight (vtable 0x16c22a8): its slot 4 does
 * the shared work for kind 6, then gives the entries of kinds 8, 7 and 6
 * the rotations of their elements, in that order */
class Object016c22a8 : public Object016ca810 /* derived name */
{
  public:
    virtual void slot4();
};

/* FUN_01225140 */
void Object016c22a8::slot4()
{
    FUN_012231b0(this, 0, 6);
    const Rotation01225c30 rotation8 = valueOf(8).rotation;
    reinterpret_cast<Rotation01225c30 &>(entries.at(8).unknown0.unknown10) = rotation8;
    entries.at(8).unknown40 |= 1;
    unknown6c = 1;
    const Rotation01225c30 rotation7 = valueOf(7).rotation;
    reinterpret_cast<Rotation01225c30 &>(entries.at(7).unknown0.unknown10) = rotation7;
    entries.at(7).unknown40 |= 1;
    unknown6c = 1;
    const Rotation01225c30 rotation6 = valueOf(6).rotation;
    reinterpret_cast<Rotation01225c30 &>(entries.at(6).unknown0.unknown10) = rotation6;
    entries.at(6).unknown40 |= 1;
    unknown6c = 1;
}
