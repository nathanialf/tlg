/* src/include/tlg_game_entry00a00720.h: the 0x18-byte entries of the
 * array at 0x5823c30 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_ENTRY00A00720_H
#define TLG_GAME_ENTRY00A00720_H

#include "tlg_game_node.h"

/* derived names: three counted references another thread may replace.
 * FUN_009f9430 and FUN_009fa9f0 empty entries of the array at 0x5823c30
 * with clear() (FUN_00a00720, out of line); the array's destructor at exit
 * (FUN_00a01890, registered by FUN_00a00440) releases them, last first.
 * The referenced objects' classes are not traced. */
struct Entry00a00720 /* derived name */
{
    void clear(); /* derived name: FUN_00a00720 */

    AtomicRef0045c470<Object016b9108> first;  /* +0x0 */
    AtomicRef0045c470<Object016b9108> second; /* +0x8 */
    AtomicRef0045c470<Object016b9108> third;  /* +0x10 */
};

/* derived name: every entry of the array at 0x5823c30 emptied (the twelve
 * clear() calls, the last a tail call); the script function
 * "PhysicsClearAttachingProjectileTemplate" calls it (leaf_00a14a50.cpp),
 * as does Object016b1aa0's destructor. No arguments: its body never reads
 * rdi. */
void FUN_009f9430(); /* derived name */

#endif
