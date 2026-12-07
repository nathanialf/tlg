/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d78b8.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c2ce0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_012766f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad8000(D_15cb5dd, false);
Name D_5ad8004(D_15cb5e6, false);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d78b8::slot2()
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
void Object016d78b8::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_014839c0() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d7948 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_01484990 */
class Object016d7948 : public FadeRig013d1440 /* derived name */
{
  public:
    Object016d7948(FadeModel013d4610 *model, FadeTarget013d2490 *target);
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d7948();

    int unknown48; /* +0x48: zero from the constructor, after the vptr */
};

/* FUN_014834f0: each of the target's entries takes the length of its pose's
 * position, then the target's index of its bone's parent (the count for a
 * root, -1 for a parent the target lacks) */
Object016d7948::Object016d7948(FadeModel013d4610 *model, FadeTarget013d2490 *target)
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

/* FUN_01484b50 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_01484b40): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d7948::~Object016d7948()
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
void FUN_01484990(Object016d7948 *self) /* derived name */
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

/* derived name: the name the object is made under (19 characters) */
extern const char D_15c9f27[20];

/* derived name: the complete constructor (called by the creator
 * FUN_012710a0): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, then the name set and the pointers
 * after it cleared (FUN_00f6f220's form) */
Object016c2ce0::Object016c2ce0(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(0), unknown1c4(1.0f)
{
    unknown1cc = false;
    unknown1d0 = -1;
    unknown1d4 = -1;
    active1d8 = 0;
    unknown1dc = 0;
    name1c8 = Name(D_15c9f27, false);
    registry = 0;
    unknown1f8 = 0;
    unknown200 = 0;
}

/* derived name: the name the state is made under (23 characters) */
extern const char D_15c9f3b[24];

/* derived names: the class of the vtable at 0x16c2d60
 * (config/vtables.derived.base.txt, stored by FUN_014836d0): it defines slot
 * 4 (FUN_01275770) and stores 2 at +0x70, which slot 4 reads */
class Object016c2d60 : public Object016d78b8 /* derived name */
{
  public:
    Object016c2d60(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50)
        : Object016d78b8(model, owner, name, unknown50), unknown70(2)
    {
    }

    virtual void slot4(); /* derived name: FUN_01275770, not written */

    int unknown70; /* +0x70: 2 from the constructor; slot 4 compares it with 1 */
};

/* derived names: the class of the vtable at 0x16d7900
 * (config/vtables.derived.base.txt, stored by FUN_014836d0), over
 * Object016c2d60; its slot 4 is FUN_01485050 (leaf_01485050.cpp), a tail call
 * to FUN_01275770. The maker allocates 0x80 bytes. */
class Object016d7900 : public Object016c2d60 /* derived name */
{
  public:
    Object016d7900(FadeModel013d4610 *model, FadeOwner013d2490 *owner)
        : Object016c2d60(model, owner, Name(D_15c9f3b), &model->unknown1c4)
    {
    }

    virtual void slot4(); /* derived name: FUN_01485050 */

  private:
    u8 unknown78[0x8]; /* +0x78: not traced */
};

/* FUN_014836d0: the maker of this unit's fading state: made with the
 * owner's model, appended to the owner's array at +0x28 and returned */
Object016d7900 *FUN_014836d0(FadeOwner013d2490 *owner) /* derived name */
{
    Object016d7900 *state = new Object016d7900(owner->model, owner);
    owner->made28.push(state);
    return state;
}
