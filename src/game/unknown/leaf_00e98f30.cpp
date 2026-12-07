/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be490.h"

extern Object016be490 *D_5a8dbc0; /* the class's one object */

/* the 0x38 bytes before the arrays cleared, the arrays empty, and the
 * object made the class's one (`mov [D_5a8dbc0], rbx` at 0xe98d91, last) */
inline Object016be490::Object016be490() : unknown3e0()
{
    D_5a8dbc0 = this;
}

Object016be490::~Object016be490()
{
    D_5a8dbc0 = 0;
}

/* derived name: makes the class's one object (0x4a8 bytes; the base's
 * constructor FUN_00cd7ee0 called, this class's own in line) and hands it
 * back */
// NONMATCHING: a MODULE-ONLY shape, not measured in the module: the arrays' heap index is a call single-unit
// (currentHeapIndex, leaf_0139e0d0.cpp; 211 bytes for 432). In a probe unit with the index's body 305 bytes: the
// thread's heap is read once for the six arrays, where the base reads it again for each (`mov rax, fs:[0]; add
// rax, [D_16dc090's slot]; mov rax, [rax]` six times, ecx and r14d in turn) and stores a zero at +0x14 of each
// array (`mov dword [rbx + 0x42c], 0`), as the constructor 0x10644d0 does for its base's arrays.
Object016be490 *FUN_00e98bf0() /* derived name */
{
    return new Object016be490;
}
