/* src/include/tlg_game_object0134d7b0.h: a 0x85a0-byte object of 0xb0-byte
 * members, kept in an array by the class at 0x16a88c8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0134D7B0_H
#define TLG_GAME_OBJECT0134D7B0_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_part0134af20.h"

/* derived names: what the tool at 0x16a88c8 keeps for one of its edges: the
 * edge, the tool's span and what its rays may meet, then 192 members and two
 * more (tlg_game_part0134af20.h). FUN_00359e50 makes one in its frame, in
 * line, each member by a call of FUN_013455b0 (0x35a287 to 0x35a306), and
 * appends a copy of it (0x35a33f to 0x35a82e). The destructor drops each
 * member's reference, the last declared first, a function of its own in the
 * executable (no vtable pointer is stored; leaf_0134d7b0.cpp). The array at
 * +0xb8 of the class at 0x16a88c8 holds them (`imul rdi, rax, 0x85a0` before
 * the call at 0x3521a0: 0x85a0 bytes). */
struct Object0134d7b0 { /* derived name */

    Object0134d7b0(Object016b9108 *edge_, float span_)
        : edge(edge_), span(span_), unknownc(10.0f), filter(0), unknown14(0), unknown18(0),
          unknown8420(0), unknown8590(0)
    {
    }

    ~Object0134d7b0();

    Object016b9108 *edge;          /* +0x0: a CondorCmnEdge */
    float span;                    /* +0x8: the tool's "raySpan" */
    float unknownc;                /* +0xc: 10 */
    int filter;                    /* +0x10: a bit for each of the tool's "rayFilter" */
    int unknown14;                 /* +0x14: the script function's second argument */
    int unknown18;                 /* +0x18: its third */
    Member013455b0 unknown20[192]; /* +0x20 */
    int unknown8420;               /* +0x8420 */
    Member013455b0 unknown8430;    /* +0x8430 */
    Member013455b0 unknown84e0;    /* +0x84e0 */
    int unknown8590;               /* +0x8590 */
};

#endif
