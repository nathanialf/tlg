/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013d35e0.h"

/* derived name: the complete destructor, its body empty: Object016ba190's
 * runs as a tail call. FUN_00c254f0 is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
// NONMATCHING: the base keeps the vptr store before the tail call (`lea
// rax, [0x16b8400]; mov [rdi], rax; jmp 0xd237d0`); the empty body skips it
// (the parked vptr-only class, docs/NOTES.md).
// Round 1557D: the class is the registered "DebugMesh" (id at +0xf8, +0xfc the creator's 1.0f): an
// empty body with those two scalar fields skips the store (clang 3.7 CGClass.cpp:1356-1368,
// CanSkipVTablePointerInitialization: a trivial body and every own field's destructor body trivial;
// FieldHasTrivialDestructorBody). The base's store needs a non-empty body or an own field whose
// class's destructor body is not visible or not empty (cookbook 19180's out-of-line empty one); the
// same store is FUN_00204320's residual. Single-unit 0/3, 5 bytes for 15, unchanged.
Object00c254e0::~Object00c254e0() {}
