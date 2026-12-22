/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_libc.h"
#include "tlg_math.h"

extern Type00503fb0 *D_5946d70;
extern Type00503fb0 *D_5946cc8;

void FUN_00cf8120(Object016b9108 *object); /* derived name */

/* derived name: the magnitude of a difference */
static inline float distance00a05f50(float a, float b) /* derived name */
{
    const float d = a - b;
    return d > 0.0f ? d : -d;
}

/* derived names: one of the objects FUN_00a05e80 makes by kind (0 and 2 here), as far as this
 * file reads it: the kind at +0xb0, two floats at +0xc8 and +0xcc and two vectors at +0x40 and
 * +0x50, each set only when it changes by 1e-4 or more, bit 0 of the flags at +0x20 then set */
class Object00a05f50 : public Object016b9108 /* derived name */
{
  public:
    void setUnknownc8(float value) /* derived name */
    {
        if (fabsf(unknownc8 - value) > 1e-4f) {
            unknownc8 = value;
            flags |= 1;
        }
    }

    void setUnknowncc(float value) /* derived name */
    {
        if (fabsf(unknowncc - value) > 1e-4f) {
            unknowncc = value;
            flags |= 1;
        }
    }

    /* the other shape's rotation, every lane compared, then its translation, x, y and z
     * compared and the whole vector copied: both read from the shape itself (its lanes at
     * their offsets from the object, 0xa060a3; the copy's two addresses formed at the
     * copy, 0xa0611a) */
    void setTransform(const Object00a05f50 *shape) /* derived name */
    {
        if (!(distance00a05f50(rotation.x, shape->rotation.x) < 1e-4f &&
              distance00a05f50(rotation.y, shape->rotation.y) < 1e-4f &&
              distance00a05f50(rotation.z, shape->rotation.z) < 1e-4f &&
              distance00a05f50(rotation.w, shape->rotation.w) < 1e-4f)) {
            rotation = shape->rotation;
            flags |= 1;
        }
        if (!(distance00a05f50(translation.x, shape->translation.x) < 1e-4f &&
              distance00a05f50(translation.y, shape->translation.y) < 1e-4f &&
              distance00a05f50(translation.z, shape->translation.z) < 1e-4f)) {
            translation = shape->translation;
            flags |= 1;
        }
    }

    u8 unknown24[0x1c];
    Float4A translation; /* +0x40: registered (PhysicsShape) */
    Float4A rotation;    /* +0x50: registered */
    u8 unknown60[0x50];
    int kind; /* +0xb0: 0 or 2 here (FUN_00a05e80's kinds) */
    u8 unknownb4[0x14];
    float unknownc8; /* +0xc8 */
    float unknowncc; /* +0xcc */
};

/* derived names: the object of the other kind for a mode (called by FUN_00a05380 for each of its
 * three references): with mode 0 and an object of kind 2, a new object of kind 0 with +0xc8 from
 * the object's +0xcc; with mode 2 and an object of kind 0, a new object of kind 2 with +0xc8 set to
 * 0.001 and +0xcc from the object's +0xc8; both then take the object's vectors at +0x50 and +0x40
 * and are handed to FUN_00cf8120. Null otherwise. */
// NONMATCHING: 664 bytes for 667 in a mini with leaf_00a05e80.cpp, leaf_00cbc5a0.cpp and
// leaf_00cf8120.cpp, 117/142 (round 2166F, 1 compile: the other shape's vectors read as its members;
// through a `const Float4A &` the build formed their address before the compares, 59/142). Left: the
// two copies' destinations. The base holds the first copy's source in rax and its destination in rcx
// (here the other way round) and makes the second's with `mov rax, rbx; add rax, 0x40` (0xa061b2)
// where the build has one `lea rax, [rbx + 0x40]`: the destination comes from a copy of the pointer.
Object016b9108 *FUN_00a05f50(Object016b9108 *object_, int mode) /* derived name */
{
    Object00a05f50 *object = static_cast<Object00a05f50 *>(object_);
    const int kind = object->kind;
    Object00a05f50 *made;
    if (mode == 0 && kind == 2) {
        made = static_cast<Object00a05f50 *>(FUN_00cbc5a0(D_5945a38, D_5946d70, Name(), 0));
        made->setUnknownc8(object->unknowncc);
    } else if (mode == 2 && kind == 0) {
        made = static_cast<Object00a05f50 *>(FUN_00cbc5a0(D_5945a38, D_5946cc8, Name(), 0));
        made->setUnknownc8(0.001f);
        made->setUnknowncc(object->unknownc8);
    } else {
        return nullptr;
    }
    made->setTransform(object);
    FUN_00cf8120(made);
    return made;
}
