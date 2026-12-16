/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x16be430
 * (config/vtables.derived.base.txt, stored by its creator FUN_00e988c0),
 * registered as "BoundingVolume" (type record 0x5a8dbb8, 0x270 bytes, parent
 * "Entity", fields "size" at +0x240, "radius" at +0x250, "planes" at +0x258:
 * regs.txt). Its complete destructor FUN_00e98b00 releases the planes' block
 * (the array's trivial elements' path), then tail-calls its base's
 * destructor (0xc55550). FUN_00e98b70, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
class Object016be430 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base's constructor 0xc55320 a call, the
     * vptr, the members, then the local bounds set from the size around the
     * origin and bits 1 and 2 of the root's flags set to 2 (0xe989cd to
     * 0xe98abf) */
    Object016be430(const Name &name)
        : Object016b85e0(name), size(1.0f, 1.0f, 1.0f, 1.0f), radius(1.0f)
    {
        localMin.set(size.x * -0.5f, size.y * -0.5f, size.z * -0.5f, size.w);
        localMax.set(size.x * 0.5f, size.y * 0.5f, size.z * 0.5f, size.w);
        flags = (flags & ~6) | 4;
    }

    virtual ~Object016be430();

  private:
    u8 unknown238[0x8];
    Float4A
        size; /* +0x240: registered "size", kind 7: (1, 1, 1, 1) from the creator, one unaligned store */
    float radius;                  /* +0x250: 1.0 from the creator */
    Array01343a80<Float4A> planes; /* +0x258: the elements not traced */
};

Object016be430::~Object016be430() {}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5a8dbb8]; mov [0x59458a8], rax` before the
 * constructor's call); registered as "BoundingVolume" */
extern Type059458a8 *D_5a8dbb8;

/* derived name: the creator of Object016be430, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x270 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place. */
// NONMATCHING: 547 bytes for 547 in a mini with leaf_0139e0d0.cpp (round 1844E, 2 compiles): every
// instruction the base's but the local bounds' registers and one load: the base loads 0.5 between
// the stores to +0x150 and +0x154 (0xe98a6e), the build after +0x158, and the registers of the
// products differ from there (base xmm3 for -0.5 and the third product, xmm4/xmm5 the first two).
// The half extents taken first and negated for the minimum was worse (a sign-mask xor, not folded).
// Both bounds computed into locals before the stores (round 1846E) was worse, 103/121: both
// constants loaded at the top. Lead: the form of the bounds' computation (an inline helper of Entity's over size not traced).
Object016b85e0 *FUN_00e988c0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016be430));
    D_59458a4.lock();
    D_59458a8 = D_5a8dbb8;
    return new (memory) Object016be430(name);
}
