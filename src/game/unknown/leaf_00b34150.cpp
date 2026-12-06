/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5608.h"

/* The constructor: the members in order (the lock's byte cleared, the record
 * pointer cleared, the names, the context and its pointer), the settings'
 * defaults and the six values after them, then the record and the nine
 * objects made through the hook, the state at +0xe0 reset and the lock made,
 * unnamed. */
// NONMATCHING: the base stores 2000.0 and 1000.0 at +0xd4 and +0xd8 as two
// dword stores; the build merges them into one `movabs rax; mov [+0xd4], rax`
// (DAGCombiner MergeConsecutiveStores: the f32 run +0xd4..+0xdc ends the store
// sequence before the first call). Every other instruction is equal (174/192,
// 845 against 848 bytes). Placing the three floats in the mem-initializers
// stops the merge but moves their stores before the context's (out of the
// base's order); the context pointer last in the body gives 848 bytes, the
// same order problem.
Object016b5608::Object016b5608() : table(0), contextUsed(&context)
{
    settings.reset();
    unknownc8 = 128;
    unknowncc = 1024;
    unknownd0 = 128;
    unknownd4 = 2000.0f;
    unknownd8 = 1000.0f;
    unknowndc = 2000.0f;
    table = Table016b5608::create();
    for (int i = 0; i < 9; ++i)
        objects[i] = Object009066d0::create();
    unknowne0 = 0;
    unknowne4 = -1;
    unknowne8 = 0;
    unknownec = false;
    lock.create("");
}

Object016b5608::~Object016b5608()
{
    FUN_00b342b0();
}

void FUN_009066d0(Object009066d0 *object); /* derived name */

// NONMATCHING: not shown equal yet: a single unit leaves the release guard's three calls
// unresolved (58/95; the link inlines them), with the entries' offset zeroed above the
// loop's guard on the count as the base has it (`xor ebx, ebx; test eax, eax; jle`). With
// the guard written out here every instruction was the base's but that zero, below the
// guard (92/95). FUN_00b337e0's cache loop has the same shape with the guard out of line
// and is equal in the whole module, which is where this form is judged.
void Object016b5608::FUN_00b342b0()
{
    for (int i = 0; i < 9; ++i) {
        if (objects[i]) {
            FUN_009066d0(objects[i]);
            objects[i] = 0;
        }
    }
    if (Table016b5608 *released = table) {
        for (int i = 0; i < released->capacity; ++i) {
            if (released->entries[i].flags & 1) {
                releaseNavigationBlock(released->entries[i].block);
                released->entries[i].block = 0;
                released->entries[i].unknown58 = 0;
            }
        }
        releaseNavigationBlock(released->unknown40);
        releaseNavigationBlock(released->entries);
        D_17ac730(released);
        table = 0;
    }
}
