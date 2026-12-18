/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_vector.h"

/* derived names: FUN_009518b0 is this file's static initializer. It builds the
 * vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 16 names from strings, in this order,
 * each registered with Name's destructor (0x1331800), then the file's lock
 * (taken and given back by FUN_009515f0 and FUN_00951740) and its counted
 * reference, registered with its destructor (0x1346b00). */

extern const char D_159e2fa[20];
extern const char D_159e30e[20];
extern const char D_159e322[23];
extern const char D_159e339[23];
extern const char D_159e350[27];
extern const char D_159e36b[27];
extern const char D_159e386[22];
extern const char D_159e39c[22];
extern const char D_159e3b2[25];
extern const char D_159e3cb[25];
extern const char D_159e3e4[21];
extern const char D_159e3f9[21];
extern const char D_159e40e[23];
extern const char D_159e425[22];
extern const char D_159e43b[26];
extern const char D_159e455[26];

// NONMATCHING: the file's initializer (FUN_009518b0): the names, the lock and the reference are
// written; not yet the eight 8-byte pairs it copies among the vector stores from other .bss
// pairs (`mov rax, [rip+X]; mov [Y], eax; shr rax, 32; mov [Y+4], eax`, FUN_0098ba40's shape),
// 1274 bytes against 1458. leaf_009515f0.cpp declares D_5821088 as a raw pointer.
Name D_5821040(D_159e2fa, false);
Name D_5821044(D_159e30e, false);
Name D_5821048(D_159e322, false);
Name D_582104c(D_159e339, false);
Name D_5821050(D_159e350, false);
Name D_5821054(D_159e36b, false);
Name D_5821058(D_159e386, false);
Name D_582105c(D_159e39c, false);
Name D_5821060(D_159e3b2, false);
Name D_5821064(D_159e3cb, false);
Name D_5821068(D_159e3e4, false);
Name D_582106c(D_159e3f9, false);
Name D_5821070(D_159e40e, false);
Name D_5821074(D_159e425, false);
Name D_5821078(D_159e43b, false);
Name D_582107c(D_159e455, false);
Lock059458a4 D_5821084;                     /* derived name */
AtomicRef0045c470<Owner05943280> D_5821088; /* the particles' heap (FUN_00949e10 sets it) */

/* derived name: a block of the particles' heap given back under the file's
 * lock, through the release of tlg_game_block.h (FUN_00ebf3f0, inlined by
 * the link: the heap's test before the block's, `cmp qword [0x5821088], 0`
 * at 0x951836); nothing once the heap is gone */
void FUN_00951740(void *block)
{
    D_5821084.lock();
    if (D_5821088.get())
        FUN_00ebf3f0(block);
    D_5821084.unlock();
}
