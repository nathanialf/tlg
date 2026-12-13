/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_008794f0: mini with leaf_0139e0d0.cpp 117/120, 511 bytes against 508 (round 1822D, the lock's flags copy in place): only the three float stores: the base stores 0.5 at +0x78 alone and pairs +0x7c/+0x80 (`movabs rax, 0x3f00000040a00000; mov [r15+0x7c], rax`, 0x8796ad..0x8796c7), the build pairs +0x78/+0x7c; FUN_005a81d0's pairing (leaf_005a81d0.cpp), the first float of the run stored as if an integer. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016cc340.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x581e428]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_581e428;

/* derived name: the creator of Object016cc340, of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x88 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, the class's own inlined after it. */
Object016b9108 *FUN_008794f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cc340));
    D_59458a4.lock();
    D_59458a8 = D_581e428;
    return new (memory) Object016cc340(name);
}
