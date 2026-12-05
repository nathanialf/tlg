/* src/include/tlg_game_record01374420.h: a record of two counted references
 * and a block (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_RECORD01374420_H
#define TLG_GAME_RECORD01374420_H

#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record FUN_00903940 and FUN_00903c90 destroy (its
 * destructor, leaf_01374420.cpp, called for each element of an array of
 * them): two counted references another thread may replace and a block it
 * owns (released through FUN_00ebf3f0, held in line); the 8 bytes after it
 * are not traced. 0x20 bytes (`shl
 * rdi, 5` over the array's index at 0x903b82) */
struct Record01374420 /* derived name */
{
    ~Record01374420();

    AtomicRef0045c470<Object016b9108> held0; /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8; /* +0x8 */
    OwnedBlock05943280 block10;              /* +0x10 */
    u8 unknown18[0x8];
};

#endif
