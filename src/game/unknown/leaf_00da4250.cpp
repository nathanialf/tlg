/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chunkstack.h"
#include "tlg_game_scriptcode.h"
#include "tlg_types.h"

/* derived names: the destructor of the code generator (Object016bb0c0 of
 * tlg_game_scriptcode.h, the class whose vtable is at 0x16bb0c0): the
 * pointer it saved given back to the state's allocator, then the stacks of
 * table constructors (0x110 bytes, the one on top at +0x4b8), of entries (at
 * +0x4d0) and of function states (at +0x558, the one on top at +0x7dc8),
 * given back in that order */
Object016bb0c0::~Object016bb0c0()
{
    state->global->collector.unknownf8 = saved;
}
