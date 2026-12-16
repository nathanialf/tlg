/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ab930.h"

/* the record of AnimationBoneLookAhead3's type (FUN_005a7130 registers it at
 * 0x5a738c: 0x1108 bytes), left for Object016b9108's constructor (`mov rax,
 * [0x57fcc40]; mov [0x59458a8], rax` before the constructor's call) */
extern Type059458a8 *D_57fcc40;

/* derived name: the creator of Object016ab930, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x1108 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place, its
 * constructor in line.
 *
 * NONMATCHING: 72/150 in the creator mini (+ leaf_005a74c0, 1 compile): the
 * heap read of the arrays' constructors: the base reads the thread's heap
 * again for each of the five arrays (`mov ecx, 0; mov rax, fs:[0]; add rax,
 * [GOT]; mov rax, [rax]; test; je`, 0x5a6f90 to 0x5a7080), ours reads the
 * slot once and threads the null test into two copies of the stores (the
 * open heap-read class of 9010e0 / caf730; be4000's arrays, inside
 * Object016c7fb0, are read again each time in both). */
Object016b9108 *FUN_005a6e70(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ab930));
    D_59458a4.lock();
    D_59458a8 = D_57fcc40;
    return new (memory) Object016ab930(name);
}
