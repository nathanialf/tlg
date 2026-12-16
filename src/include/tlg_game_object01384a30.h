/* src/include/tlg_game_object01384a30.h: a static object of the unit whose
 * initializer is FUN_009f43e0 (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT01384A30_H
#define TLG_GAME_OBJECT01384A30_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object0134f620.h"

/* derived name: a class whose one member is a locked array of counted
 * references: FUN_009f43e0 builds it at 0x58222d8 (the array's fields one
 * 16-byte zero store, the calling thread's heap index at +0x10, the lock
 * made free at +0x14: `mov dword [0x58222ec], 0`). Its destructor's body is
 * empty (leaf_01384a30.cpp): the member's destructor, the shared array's
 * 0x134f620, runs as a tail call; a class over the array as a base would
 * have the base's destructor registered in its place (clang's
 * TryEmitBaseDestructorAsAlias), where the base registers 0x1384a30. */
struct Object01384a30 /* derived name */
{
    ~Object01384a30();

    Array01343a80<Ref00503fb0<Object016b9108>> record0; /* +0x0 */
};

#endif
