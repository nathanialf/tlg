/* src/include/tlg_game_object00c14000.h: an object of entries with a mark
 * byte each (game region; docs/TARGETS.md): the entries and the functions
 * over Object016b7e70 (tlg_game_object016b7e70.h). derived names throughout. */
#ifndef TLG_GAME_OBJECT00C14000_H
#define TLG_GAME_OBJECT00C14000_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b7e70.h"
#include "tlg_game_transform00c14000.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: a block of count transforms from the heap given (the
 * thread's with none), each set to the identity */
Transforms00beee10 *FUN_00beee10(Owner05943280 *heap, int count, int flags);

/* takes the heap and the entries' parents, and makes the two tables and
 * the marks for as many entries in one block (leaf_00c13de0.cpp) */
void FUN_00c13de0(Object016b7e70 *object, Owner05943280 *heap,
                  const Array05943280<unsigned> *parents); /* derived name */

/* brings an entry of the second table up to date from its parents' */
void FUN_00c14490(Object016b7e70 *object, unsigned index); /* derived name; not traced */

/* brings an entry of the first table up to date (inferred from its place: the entries marked 1
 * are handed to it, FUN_00c14000 and FUN_00719c40 at 0x71b185) */
void FUN_00c140b0(Object016b7e70 *object, unsigned index); /* derived name; not traced */

/* derived name: a joint's placement, brought up to date when it is marked
 * stale (FUN_007aa900 at 0x7ab108 and 0x7ab200, FUN_00761f10 at 0x762258) */
inline const Entry00c14000 &currentPlacement(Object016b7e70 *pose, unsigned joint)
{
    if (pose->marks[joint] & 2) {
        FUN_00c14490(pose, joint);
        pose->marks[joint] &= ~2;
    }
    return pose->entries40[joint];
}

/* derived name: the placements, every one brought up to date first. FUN_00719c40 holds it in
 * line as an argument of FUN_00c13b80: the two `lea`s of the arguments ahead of it stand before
 * its loop (0x71aa14, 0x71aa1b; the loop 0x71aa24 to 0x71aa7e), the table read behind it
 * (0x71aa88) */
inline const Entry00c14000 *currentPlacements(Object016b7e70 *pose)
{
    if (!pose->second) {
        for (unsigned i = 0; i < pose->count; ++i) {
            if (pose->marks[i] & 2) {
                FUN_00c14490(pose, i);
                pose->marks[i] &= ~2;
            }
        }
        pose->second = 1;
    }
    return pose->entries40;
}

/* the tables made over the parents given, then the entries copied into the table of the mode and
 * the passes run unless `keep` is set (leaf_00c13b80.cpp) */
void FUN_00c13b80(Object016b7e70 *object, void *value, int mode, const Entry00c14000 *entries,
                  int keep); /* derived name */

/* runs the passes still to run (leaf_00c14000.cpp) */
void FUN_00c14000(Object016b7e70 *object); /* derived name */

#endif
