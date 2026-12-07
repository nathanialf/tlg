/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00534610 (0/3, 5 bytes for 15) and FUN_00534620 (5/13): the base keeps the class's vptr store before the tail call to 0xd687e0, so its destructor body is not trivial to clang (CGClass.cpp:1452, CanSkipVTablePointerInitialization); the class adds no field (0x98 bytes, the base's size, 0x5344b8), and the empty body drops the store (the shared 0x13a6a50 shape). What the body holds is not known. */
#include "tlg_game_object016c81c0.h"

/* derived name: the complete destructor of Object00534610
 * (tlg_game_object016c81c0.h): the body is empty, the class's vptr is stored
 * and the base's destructor 0xd687e0 tail-called. FUN_00534620, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object00534610::~Object00534610() {}
