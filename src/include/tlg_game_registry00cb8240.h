/* src/include/tlg_game_registry00cb8240.h: the functions over a type's
 * table of named objects (tlg_game_type.h: the buckets at +0x60, their count
 * at +0x68, entries with the object at +0x8 and the next entry at +0x10, the
 * number of objects at +0x88, the lock at +0x90), and the list FUN_00cb8240
 * makes of it. derived names throughout. */
#ifndef TLG_GAME_REGISTRY00CB8240_H
#define TLG_GAME_REGISTRY00CB8240_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_type.h"

/* appends the table's usable objects to the array and returns the array's
 * count (leaf_00cb8240.cpp) */
int FUN_00cb8240(Type00503fb0 *self, Array05943280<Object016b9108 *> *objects);

/* hands the table's usable objects to a visitor, with what the caller gives
 * beside each, until it answers 0 (leaf_00cb8240.cpp) */
typedef int (*Visit00cb8790)(Object016b9108 *object, void *context);       /* derived name */
void FUN_00cb8790(Type00503fb0 *self, Visit00cb8790 visit, void *context); /* derived name */

/* leaf_00c1ac70.cpp */
void FUN_00c1ac70(Type00503fb0 *self);

void FUN_00cbb8d0(Object05945a38 *self, int id);

#endif
