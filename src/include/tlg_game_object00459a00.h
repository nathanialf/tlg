/* src/include/tlg_game_object00459a00.h: the object FUN_0044f9e0 works on
 * and the two records it holds, as FUN_00459a00, FUN_0044e520 and
 * FUN_00441580 see them (game region; docs/TARGETS.md). Every name here is
 * derived. leaf_00acdb40.cpp (Source00acdb40, Target00acdb40) and
 * leaf_004590c0.cpp (Target004590c0, Object004590c0) still hold views of
 * their own of the same records. */
#ifndef TLG_GAME_OBJECT00459A00_H
#define TLG_GAME_OBJECT00459A00_H

#include "tlg_game_name.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_request00912740.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the record at +0x430 (leaf_00acdb40.cpp's Source00acdb40
 * read from its start): a kind first, a reach at +0x10, a value at +0x24
 * the target's +0x8c takes */
struct Source00459a00 { /* derived name */
    int kind;           /* +0x0 */
    u8 unknown4[0xc];
    float reach; /* +0x10 */
    u8 unknown14[0x10];
    float unknown24; /* +0x24 */
};

/* derived names: the record at +0x438 (leaf_00acdb40.cpp's Target00acdb40):
 * the position twice (+0x30, +0x50), the direction (+0x40) and its
 * opposite (+0x60), the nine values (FUN_0044e520 sets 0, 0, 0.1, 360, 0,
 * 0.1, 360, 180 and 1), the three names, and whether the mesh found the
 * position (+0xa4) between three ints FUN_0044e520 clears */
struct Target00459a00 { /* derived name */
    u8 unknown0[0x30];
    Float4A position30;  /* +0x30 */
    Float4A direction40; /* +0x40 */
    Float4A position50;  /* +0x50 */
    Float4A opposite60;  /* +0x60 */
    float unknown70;     /* +0x70 */
    float unknown74;     /* +0x74 */
    float unknown78;     /* +0x78 */
    float unknown7c;     /* +0x7c */
    float unknown80;     /* +0x80 */
    float unknown84;     /* +0x84 */
    float unknown88;     /* +0x88 */
    float unknown8c;     /* +0x8c */
    int unknown90;       /* +0x90 */
    Name name94;         /* +0x94 */
    Name name98;         /* +0x98 */
    Name name9c;         /* +0x9c */
    int unknowna0;       /* +0xa0 */
    int founda4;         /* +0xa4 */
    int unknowna8;       /* +0xa8 */
    int unknownac;       /* +0xac */
};

/* derived names: the object: its position and direction (+0x50, +0x70), a
 * point at +0x110 and the navigation mesh FUN_00912740 searches at +0x228
 * (FUN_00441580), a second position at +0x260, the two records */
struct Object00459a00 { /* derived name */
    u8 unknown0[0x50];
    Float4A position50; /* +0x50 */
    u8 unknown60[0x10];
    Float4A direction70; /* +0x70 */
    u8 unknown80[0x90];
    Float4A point110; /* +0x110 */
    u8 unknown120[0x100];
    u64 unknown220;     /* +0x220: handed to the path search (FUN_004417e0) */
    Mesh00912740 *mesh; /* +0x228 */
    u8 unknown230[0x30];
    Float4 position;        /* +0x260 */
    u8 unknown270[0x1c0];   /* +0x270: handed to FUN_0044e770 */
    Source00459a00 *source; /* +0x430 */
    Target00459a00 *target; /* +0x438 */
};

/* derived name: whether the mesh finds a point: false without the mesh at
 * +0x228; else an Object0134a810 made from the point given, (0.01, 2, 0.01,
 * 1) and the point at +0x110 is handed to FUN_00912740, and the answer is
 * whether its int at +0x44 is not zero. In line in FUN_0044e520 (0x44e67c
 * to 0x44e728: the query's destructor in line after it and `and r14b, al`),
 * its own copy at 0x441580 (229 bytes: `and bl, al` at 0x44164d), so an
 * inline function of this header. */
// The answer is two values in the base (`mov al, 1` behind the query's destructor, `xor eax, eax`
// without a mesh, and the test's `setne` made before the destructor: `and bl, al`): the mesh's
// scope holds the query and its return, and the function answers false after it (round 1700E; the
// same form as FUN_004417e0). FUN_0044e520 is equal with it in line (584 bytes). The copy of its
// own at 0x441580 has no row: no unit of the tree calls it out of line yet (FUN_0044f9e0's).
inline bool FUN_00441580(Object00459a00 *self, const Float4A &point) /* derived name */
{
    if (Mesh00912740 *mesh = self->mesh) {
        const Float4A extent(0.01f, 2.0f, 0.01f, 1.0f);
        Object0134a810 query(point, extent, &self->point110);
        FUN_00912740(mesh, &query);
        return query.unknown44Value() != 0;
    }
    return false;
}

/* derived name: whether the mesh's path reaches a point (leaf_004417e0.cpp) */
bool FUN_004417e0(Object00459a00 *self, const Float4A &from, const Float4A &to);

/* derived name: the end of the mesh's path toward a point (leaf_00459b30.cpp) */
bool FUN_00459b30(Object00459a00 *self, Vec4 *end, const Float4A &to, const Float4A &from);

/* derived name: the target set from the object where it stands
 * (leaf_00459a00.cpp) */
void FUN_0044e520(Object00459a00 *self);

#endif
