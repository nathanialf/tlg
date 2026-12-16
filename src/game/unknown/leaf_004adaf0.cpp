/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016aa098.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x57d76f8]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_57d76f8;

/* derived name: the creator of Object016aa098, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x90 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place. */
// NONMATCHING: 99/110 in the mini {this, leaf_0139e0d0, leaf_00cb65f0, leaf_00c5a000} (470 B both): the
// stores are the base's; only the constructor's loop differs: the base converts i + 1 from its own 32-bit
// add (`lea ecx, [rax+1]` at 0x4adc65) and steps the 64-bit counter apart (`lea rax, [rax+1]; cmp rax, 8` at 0x4adc94),
// where this build steps the counter by the same i + 1 (`lea rcx, [rax+1]; cmp rcx, 8; mov rax, rcx`)
Object016b9108 *FUN_004adaf0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016aa098));
    D_59458a4.lock();
    D_59458a8 = D_57d76f8;
    return new (memory) Object016aa098(name);
}
