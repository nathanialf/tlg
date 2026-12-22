/* src/include/tlg_game_collector00ce2470.h: the collector FUN_00ce2470
 * fills and the nodes it takes (game region; docs/TARGETS.md): the home of
 * the node, the collector and FUN_013b0c60's declaration, for
 * leaf_00ce2470.cpp, leaf_013b0c60.cpp and the callers of FUN_00ce2470.
 * Every name here is derived. */
#ifndef TLG_GAME_COLLECTOR00CE2470_H
#define TLG_GAME_COLLECTOR00CE2470_H

#include "tlg_game_array.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_node.h"
#include "tlg_game_object00cef210.h"

/* derived names: a node of a tree of counted objects: its link at +0x28
 * (FUN_013b0c60 links the node through it: `lea rax, [rdi+0x28]` and the
 * node made first from it again, `add rax, -0x28`, 0x13b0d5f / 0x13b0d6f),
 * its kind at +0xb0 and its children's references at +0xc8 */
struct Node00ce2470 : Object016b9108, Base016d2068 { /* derived name */
    u8 unknown38[0xb0 - 0x38];                       /* not traced */
    int kind;                                        /* +0xb0 */
    u8 unknownb4[0x4];                               /* not traced */
    Object00cef210 *body; /* +0xb8: made for it by slot 7's maker (FUN_00ea6700, 0xea6ccf) */
    u8 unknownc0[0x8];    /* not traced */
    Array05943280<Ref00503fb0<Node00ce2470>> children; /* +0xc8 */
};

/* derived name: the node taken into the queue at its front under the
 * queue's lock, a reference to it held there (leaf_013b0c60.cpp) */
void FUN_013b0c60(ObjectList00ce2900<Node00ce2470> *queue, Node00ce2470 *node);

struct Collector00ce2470 { /* derived name */
    u8 unknown0[0x110];
    ObjectList00ce2900<Node00ce2470> queue110; /* +0x110 */
    ObjectList00ce2900<Node00ce2470> queue148; /* +0x148 */
};

/* derived names: a node in no list (neither link set) is taken into the queue at
 * +0x148 when it is of kind 7, with each of its children after it, into the
 * one at +0x110 otherwise (leaf_00ce2470.cpp) */
void FUN_00ce2470(Collector00ce2470 *collector, const Ref00503fb0<Node00ce2470> &node);

#endif
