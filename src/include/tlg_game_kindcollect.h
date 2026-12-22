/* src/include/tlg_game_kindcollect.h: the appends of a counted reference to
 * an array of references to the objects of one type, which the node walks
 * FUN_0134cf50, FUN_0139b3d0 and FUN_013ad030 call (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_KINDCOLLECT_H
#define TLG_GAME_KINDCOLLECT_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a87b8.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016d16a0.h"

/* derived names: the objects whose type is D_59473c0 (FUN_0139b3d0 collects
 * them from a tree of nodes: each one found is a node the walk reached, its
 * reference made from the node itself, `mov [rbp-0x38], r13` at 0x139b422 and
 * 0x139b428); the class is not traced past the node's */
struct Counted00b44410 : Object016b85e0 { /* derived name */
};

/* each appends a reference to its array (tlg_game_array.h's push; the body
 * is FUN_001b59d0's byte for byte) */
void FUN_00351820(Array05943280<Ref00503fb0<Object016a87b8>> *array,
                  const Ref00503fb0<Object016a87b8> &value); /* derived name */
void FUN_00b44410(Array05943280<Ref00503fb0<Counted00b44410>> *array,
                  const Ref00503fb0<Counted00b44410> &value); /* derived name */

/* derived name: every mesh of the tree under `node` (itself first, then each
 * child's tree in order) put in the array (leaf_013ad030.cpp) */
void FUN_013ad030(Object016b85e0 *node, RefArray0134f620<Object016d16a0> *found);

/* derived names: every component of the type D_5948180 in the tree under the
 * node handed to the callback with its context (leaf_01370670.cpp) */
void FUN_01370670(Object016b85e0 *node, void (*visit)(Object01343880 *, void *), void *context);

/* derived name: such a callback: the stream the context is set as the
 * component's own (leaf_00ca4360.cpp) */
void FUN_00ca4360(Object01343880 *component, void *context);

#endif
