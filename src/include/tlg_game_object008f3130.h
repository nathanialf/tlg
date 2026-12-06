/* src/include/tlg_game_object008f3130.h: the object of the classes at
 * 0x16b0788 and 0x16b54b8 as FUN_008f3130 (slot 13 of 0x16b0788) and
 * FUN_008f2d70 see it, a grid laid over a position (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT008F3130_H
#define TLG_GAME_OBJECT008F3130_H

#include "tlg_types.h"

/* derived names: the record the pointer at +0x28 holds; the three floats at
 * +0x120 are the position FUN_008f3130 hands to FUN_008f2d70 (x at +0x0 and
 * z at +0x8 read) */
struct Record008f3130 /* derived name */
{
    u8 unknown0[0x120];
    float position120[3]; /* +0x120 */
};

/* derived names: the grid's cell counts at +0x54 and +0x58 (taken when both
 * ints at +0x50 and +0x30 are set), its fallback sizes at +0x60 and +0x64,
 * the cell size at +0x68 (at least 0.001); FUN_008f2d70 writes the origin
 * at +0x110, the inverse sizes at +0x120, the sizes at +0xa8 and +0x130 and
 * the origin's cell at +0xb8 */
struct Object008f3130 /* derived name */
{
    u8 unknown0[0x28];
    Record008f3130 *unknown28; /* +0x28 */
    int unknown30;             /* +0x30 */
    u8 unknown34[0x1c];
    int unknown50;      /* +0x50 */
    unsigned columns54; /* +0x54 */
    unsigned rows58;    /* +0x58 */
    u8 unknown5c[0x4];
    float width60;    /* +0x60 */
    float height64;   /* +0x64 */
    float cellSize68; /* +0x68 */
    u8 unknown6c[0x3c];
    float widtha8;   /* +0xa8 */
    float heightac;  /* +0xac */
    float centreXb0; /* +0xb0 */
    float centreZb4; /* +0xb4 */
    int columnb8;    /* +0xb8 */
    int rowbc;       /* +0xbc */
    u8 unknownc0[0x50];
    float origin110[4];      /* +0x110 */
    float inverseSize120[4]; /* +0x120 */
    float width130;          /* +0x130 */
    float height134;         /* +0x134 */
};

void FUN_008f2d70(Object008f3130 *self, const float *position); /* derived name */

#endif
