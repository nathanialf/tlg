/* src/include/tlg_game_object01343880.h: the declarations around the class
 * between Object016b9108 and the classes whose slots 5 to 8 are 0x58a0,
 * 0x1343880 and 0x1af750 twice (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT01343880_H
#define TLG_GAME_OBJECT01343880_H

#include "tlg_game_node.h"

/* Object01343880 itself is defined in tlg_game_node.h (its +0x28 is the
 * node, whose header includes that one). */

/* derived name: the type registered "EntityExt" (0x38 bytes; regs FUN_00e10cd0
 * 0xe1710f, where it is stored, so not const), left for the root's
 * constructor by the creator FUN_00c5a000; a type of node that stands for
 * another (leaf_00e76250.cpp) */
extern Type00503fb0 *D_59391e0;

/* derived name: the type registered "EntityExt" (0x38 bytes; regs FUN_00e10cd0
 * 0xe1710f, where it is stored, so not const), left for the root's
 * constructor by the creator FUN_00c5a000; a type of node that stands for
 * another (leaf_00e76250.cpp) */
extern Type00503fb0 *D_59391e0;

/* derived name: the type registered "EntityExt" (0x38 bytes; regs FUN_00e10cd0
 * 0xe1710f, where it is stored, so not const), left for the root's
 * constructor by the creator FUN_00c5a000; a type of node that stands for
 * another (leaf_00e76250.cpp) */
extern Type00503fb0 *D_59391e0;

/* derived name: the object taken out of the node at its +0x28, when it
 * has one, under the world's write lock (leaf_00c5a160.cpp) */
void FUN_00c5a160(Object01343880 *object);

#endif
