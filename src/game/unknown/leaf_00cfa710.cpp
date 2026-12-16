/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00cfa710: 85/104 in its mini (the constructor out of line in object016d1fe8.cpp, inlined by the link): the bounds from +0x90 are merged by the base into one 16-byte store at +0x9c (0xcfa8c6: +0x90..+0x98 stored as dwords first, +0xac after), where this build merges +0x94..+0xa0 and stores +0xa4 and a qword at +0xa8: merge groups. The 16 bytes at +0x94 are the unit stage's vectoriser (the 16-store chunk of the object's stores starts at the body's +0x94); the base's group starts at the body's +0x9c, two stores later, so the base's unit stage saw two more stores of the object before the body (not found; the registered boxMin +0x90 and boxMax +0xa0 are Float4s). Setting only x, y and z of the two bounds leaves the base part's +0x9c and +0xac early (69/106, measured). */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d1fe8.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5946d10]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5946d10;

/* derived name: the creator of Object016d1fe8 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place by its constructor, out of line */
Object016b9108 *FUN_00cfa710(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d1fe8));
    D_59458a4.lock();
    D_59458a8 = D_5946d10;
    return new (memory) Object016d1fe8(name);
}
