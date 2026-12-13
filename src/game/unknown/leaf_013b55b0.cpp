/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16d2118 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_00d0daf0): it stores the vtable, releases its boneName at +0x23c, then
 * tail-calls its base's destructor (0xc55550). FUN_013b5610, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. The other members are not traced. */
/* derived names: a block of parameters the class below holds twice, at
 * +0x260 and +0x2e0, each set alike by its creator (0xd0dc6c to 0xd0dcc2,
 * 0xd0dcdc to 0xd0dd3a); 0x50 bytes. Not traced. */
struct Limits016d2118 { /* derived name */

    Limits016d2118()
        : unknown0(1.0f, 1.0f, 0.99f, 200.0f), unknown10(100.0f), unknown20{-1.0f, -1.0f, -1.0f},
          unknown2c(1.0f, 1.0f, 1.0f, 1.0f), unknown3c(1.0f), unknown40(0.2f), unknown44(0.3f),
          unknown48(1.0f)
    {
    }

    Float4 unknown0;
    float unknown10;
    u8 unknown14[0xc];
    float unknown20[3];
    Float4 unknown2c;
    float unknown3c;
    float unknown40;
    float unknown44;
    float unknown48;
    u8 unknown4c[0x4];
};

class Object016d2118 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d0daf0: the base's constructor 0xc55320
     * a call, the vptr, the members in their order, then bit 1 of the
     * node's +0x24 set (0xd0dbfd to 0xd0dd67) */
    Object016d2118(const Name &name)
        : Object016b85e0(name), active(1), unknown240(-1), stiffness(1.0f), damping(0.5f),
          rdNodeFlags(0), unknown250(), unknown25c(0), unknown2b0(0.0f, 0.0f, 0.0f, 1.0f),
          unknown2c0(0.0f, 0.0f, 0.0f, 1.0f), unknown2d0(), unknown330(0), unknown334(0),
          unknown338(0.0f, 1.0f, 0.0f, 0.0f), unknown348(0), unknown34c(1.0f)
    {
        unknown24 |= 2;
    }

    virtual ~Object016d2118();

  private:
    /* the names are the type registration's ("RdNode", 0x59473c0, 0x350
     * bytes: regs.txt) */
    int active;               /* +0x238 */
    Name boneName;            /* +0x23c */
    int unknown240;           /* +0x240: -1 from the creator */
    float stiffness;          /* +0x244 */
    float damping;            /* +0x248 */
    u32 rdNodeFlags;          /* +0x24c */
    u32 unknown250[3];        /* +0x250: zero from the creator */
    int unknown25c;           /* +0x25c: zero from the creator */
    Limits016d2118 limits260; /* +0x260 */
    Float4 unknown2b0;        /* +0x2b0: (0, 0, 0, 1) from the creator */
    Float4 unknown2c0;        /* +0x2c0: (0, 0, 0, 1) from the creator */
    u32 unknown2d0[4];        /* +0x2d0: zero from the creator */
    Limits016d2118 limits2e0; /* +0x2e0 */
    int unknown330;           /* +0x330: zero from the creator */
    int unknown334;           /* +0x334: zero from the creator */
    Float4 unknown338;        /* +0x338: (0, 1, 0, 0) from the creator */
    int unknown348;           /* +0x348: zero from the creator */
    float unknown34c;         /* +0x34c: 1.0 from the creator */
};

Object016d2118::~Object016d2118() {}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x59473c0]; mov [0x59458a8], rax` before the
 * constructor's call); registered as "RdNode" */
extern Type059458a8 *D_59473c0;

/* derived name: the creator of Object016d2118, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x350 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place. */
// NONMATCHING: 621 bytes for 668 in a mini with leaf_0139e0d0.cpp (round 1844E, 1 compile): every
// instruction the base's to the vptr; then only the merging of the members' constant stores differs.
// The base merges +0x238/+0x23c and +0x240/+0x244 into eight-byte stores and keeps +0x248 alone, the
// build +0x244/+0x248; in each block of parameters the base stores the three -1.0 and the four
// floats from +0x3c alone and only the two four-float members whole (0xd0dc6c, 0xd0dc9c), the build
// merges across members (+0x280 to +0x28c, +0x294 to +0x2a0; +0x300 to +0x320 as 32 bytes). Lead: the
// parameters' member types (the three -1.0 and the four floats from +0x3c) not traced.
Object016b85e0 *FUN_00d0daf0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d2118));
    D_59458a4.lock();
    D_59458a8 = D_59473c0;
    return new (memory) Object016d2118(name);
}
