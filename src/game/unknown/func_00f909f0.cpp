/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d3e80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016bfd90.h"
#include "tlg_game_object016bfe58.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00f909f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 8 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c5738[16];
extern const char D_15c5748[27];
extern const char D_15c5763[18];
extern const char D_15c5775[18];
extern const char D_15c5787[18];
extern const char D_15c5799[18];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5acef40(D_15cb5dd, false);
Name D_5acef44(D_15cb5e6, false);
Name D_5acee20(D_15c5738, false);
Name D_5acee24(D_15c5748, false);
Name D_5acee10(D_15c5763, false);
Name D_5acee14(D_15c5775, false);
Name D_5acee18(D_15c5787, false);
Name D_5acee1c(D_15c5799, false);

/* FUN_013dc290 */
template void Array05943280<FadeEntry00f909f0>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d3e80::slot2()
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
void Object016d3e80::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013daa40() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d3ec8 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_013dba10 */
class Object016d3ec8 : public FadeRig013d1440 /* derived name */
{
  public:
    Object016d3ec8(FadeModel013d4610 *model, FadeTarget013d2490 *target);
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d3ec8();

    int unknown48; /* +0x48: zero from the constructor, after the vptr */
};

/* FUN_013da210: each of the target's entries takes the length of its pose's
 * position, then the target's index of its bone's parent (the count for a
 * root, -1 for a parent the target lacks) */
Object016d3ec8::Object016d3ec8(FadeModel013d4610 *model, FadeTarget013d2490 *target)
    : FadeRig013d1440(model, target), unknown48(0)
{
    const int count = target->count;
    for (int i = 0; i < count; ++i) {
        const Vec4 &position = this->model->pose(target->unknown28[i]).position.v;
        const float x = lane(position, 0);
        const float y = lane(position, 1);
        const float z = lane(position, 2);
        this->target->entries[i].length = sqrtf(x * x + y * y + z * z);
    }
    for (int i = 0; i < count; ++i) {
        const int parent = this->model->skeleton.bone(target->unknown28[i])->parent;
        if (parent == -1) {
            this->target->entries[i].parent = count;
        } else {
            int index = -1;
            for (unsigned j = 0; j < target->indexCount; ++j) {
                if (target->unknown28[j] == parent) {
                    index = j;
                    break;
                }
            }
            this->target->entries[i].parent = index;
        }
    }
    unknown1c = 0;
}

/* FUN_013dbbd0 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_013dbbc0): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d3ec8::~Object016d3ec8()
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
void FUN_013dba10(Object016d3ec8 *self) /* derived name */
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

/* derived name: the name the object is made under (9 characters) */
extern const char D_15c5706[10];

/* derived name: the complete constructor (called by the creator
 * FUN_00f865c0): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, then the name set and the pointers
 * after it cleared (FUN_00f6f220's form) */
Object016bfd90::Object016bfd90(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(0), unknown1c4(1.0f), unknown1c8(1.0f),
      unknown1cc(0), count298(4)
{
    unknown1d4 = false;
    unknown1d8 = -1;
    unknown1dc = -1;
    active1e0 = 0;
    unknown1e4 = 0;
    name1d0 = Name(D_15c5706, false);
    registry = 0;
    unknown200 = 0;
    unknown208 = 0;
}

/* derived name: a member of Object016bfe58 set back (tlg_game_object016bfe58.h),
 * each axis copied lane by lane from this file's VECTOR_W */
inline void Collection013dc4f0::reset()
{
    unknown330 = 0;
    pair340.set(_mm_setzero_ps(), Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W)));
    pair370.set(_mm_setzero_ps(), Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W)));
    unknown360 = 0;
    pair390.set(_mm_setzero_ps(), Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W)));
    unknown3d0 = 0;
    unknown3d4 = 0.0f;
    unknown10.reset(1, 2);
}

/* FUN_013dc0d0: slot 2, the base's run first, then each of the four members
 * reset and the reference emptied */
void Object016bfe58::slot2()
{
    Object016d3e80::slot2();
    for (int i = 0; i < 4; ++i)
        collections[i].reset();
    held1008.clear();
}
