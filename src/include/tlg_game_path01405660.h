/* src/include/tlg_game_path01405660.h: a path of keys and the cubic curve between two of them
 * (leaf_00517a50.cpp). */
#ifndef TLG_GAME_PATH01405660_H
#define TLG_GAME_PATH01405660_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a key of the path, 0x40 bytes: the point, the direction that is up there, and
 * the time, 0 to 1 over the path, at which the stretch that begins at the key ends */
struct Key013304f0 {  /* derived name */
    u8 unknown0;      /* +0x0 */
    Float4A position; /* +0x10 */
    Float4A up;       /* +0x20 */
    float endTime;    /* +0x30 */
};

/* derived names: the object FUN_010a2e90 passes FUN_01405660 five times: a path of keys
 * (FUN_013304f0), then two points, the curve's start and its tangents */
struct Path01405660 { /* derived name */
    u8 unknown0[0x40];
    Key013304f0 *keys; /* +0x40 */
    u32 keyCount;      /* +0x48 */
    u8 unknown4c[0x20];
    float tangentScale; /* +0x6c */
    float tangentLimit; /* +0x70: the longest a tangent may be, none at 0 */
    u8 unknown74[0x3c];
    Float4 end;   /* +0xb0 */
    Float4 start; /* +0xc0 */
    u8 unknownd0[0x10];
    Float4 from;        /* +0xe0 */
    Float4 fromTangent; /* +0xf0 */
    Float4 toTangent;   /* +0x100 */
};

/* derived names: the path's key at a time (leaf_013304f0.cpp): the point on the straight line
 * between two keys, or `smooth`, within 1 of it on the curve through them */
void FUN_013304f0(const Path01405660 *path, Key013304f0 *key, float time, int smooth);

#endif
