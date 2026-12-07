/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chunkstack.h"
#include "tlg_game_scriptcode.h"
#include "tlg_types.h"

/* derived names: the pointer at +0x150 of the state's allocator, which the
 * code generator sets back when it is destroyed (a field of
 * HksAllocator00dd1740 of tlg_game_object013c8500.h, not written there: that
 * header is included by some three hundred units) */
struct Allocator00da4250 {
    u8 unknown0[0x150];
    void *unknown150; /* +0x150 */
};

/* derived names: the destructor of the code generator (Object016bb0c0 of
 * tlg_game_scriptcode.h, the class whose vtable is at 0x16bb0c0): the
 * pointer it saved given back to the state's allocator, then the stacks of
 * table constructors (0x110 bytes, the one on top at +0x4b8), of entries (at
 * +0x4d0) and of function states (at +0x558, the one on top at +0x7dc8),
 * given back in that order */
// NONMATCHING: the walks of the constructors and the function states: the base keeps an empty walk of the
// constructors (their destructor does nothing) and calls FUN_00da3790 for each function state (its
// destructor, the header's free function until its row is named for the class), keeping a second copy of the
// element for the compare with the next free one (`mov rax, rbx; cmp rax, [r14+0x7dd0]`), as FUN_00db4280;
// this build inlines the function states' member stacks; the deleting destructor FUN_00da4530 is equal
Object016bb0c0::~Object016bb0c0()
{
    reinterpret_cast<Allocator00da4250 *>(state->allocator)->unknown150 = saved;
}
