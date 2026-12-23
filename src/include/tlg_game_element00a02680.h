/* src/include/tlg_game_element00a02680.h: the record of a timed force field
 * (tlg_game_object016b1ac8.h) (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_ELEMENT00A02680_H
#define TLG_GAME_ELEMENT00A02680_H

#include "tlg_math.h"

/* derived names: what the field reaches, by the shape's number (the four
 * cases of the table at 0x1558c30, read from the body's place in the world;
 * angles in degrees) */
union Shape00a02680 { /* derived name */

    struct {
        float radius;
    } sphere; /* 0 (0xa0e44e) */

    struct {
        float halfSize[3];
        float angle; /* about the y axis */
    } box;           /* 1 (0xa0e4e2) */

    struct {
        float radius;
        float halfHeight;
    } cylinder; /* 2 (0xa0e793) */

    struct {
        float direction[3];
        float radius;
        float halfHeight;
        float angle;
    } sector; /* 3 (0xa0e876): a cylinder's part about a direction */
};

/* derived names: a force acting for a time on the probes in its reach, 128
 * bytes: appended by FUN_00a02680 (its callers FUN_00a02120 and
 * FUN_00a092d0), whose copy takes the words up to +0x38 as one block, the
 * two vectors lane by lane, then the five words from +0x60 as one block.
 * The fields' use is read from FUN_00a092d0 (0xa0d640 to 0xa0ed32). */
struct Element00a02680 { /* derived name */
    int shape;           /* +0x0: which of the sizes is used */
    Shape00a02680 size;  /* +0x4 */
    int directionKind;   /* +0x1c: how the force is turned (0xa0e9f3, five cases) */
    float direction[3];  /* +0x20 */
    float innerAngle;    /* +0x2c: the cone a force away from the centre is kept in */
    float outerAngle;    /* +0x30 */
    float strength;      /* +0x34 */
    Float4A centre;      /* +0x40 */
    Float4 facing;       /* +0x50: read lane by lane from where it lies, a float's
                          * alignment known (0xa0d94a, single loads) */
    float unknown60;     /* +0x60: not read in FUN_00a092d0 */
    float unknown64;     /* +0x64: not read in FUN_00a092d0 */
    float falloff;       /* +0x68: the share of the strength left at the edge */
    float life;          /* +0x6c: counted down, the field dropped at 0 (0xa0ed73) */
    float delay;         /* +0x70: counted down, the field at work from 0 on (0xa0d65a) */
};

#endif
