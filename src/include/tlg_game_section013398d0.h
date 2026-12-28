/* src/include/tlg_game_section013398d0.h: a section of a mesh and the list the sections are
 * entered in (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SECTION013398D0_H
#define TLG_GAME_SECTION013398D0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_creation.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7790.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"
#include "tlg_math.h"

/* derived names: a section of a mesh that looks for what is about it: entered in the list below by
 * FUN_002075e0 (0x207a0f), taken out by FUN_00206f70. The rest is not traced */
struct Section013398d0 : Counted00c14bc0 { /* derived name */
    Object00214e10 *body;                  /* +0x10 */
    float unknown18;                       /* +0x18 */
    float unknown1c;                       /* +0x1c */
    float unknown20; /* +0x20: above zero FUN_00206df0 does nothing (0x206dfe) */
    u8 unknown24[0x4];
    Array01343a80<Float4Data> angles; /* +0x28: the turn of each of its points, in degrees */
    int groundMask; /* +0x40: handed on with the search for the ground (0x133cb5e, 0x133cc02) */
    float
        unknown44; /* +0x44: goes to the jobs as the other two do (0x133d18e, 0x133d183), a float there (0x209a18) */
    int unknown48; /* +0x48 */
    int only;      /* +0x4c: the one point to do, negative for all */
    int mask;      /* +0x50: the search's */
    u8 unknown54[0x4];
    /* +0x58: the components whose triangles are asked for (0x206ee6) */
    Elements0021e410 elements;
    Array01343a80<Name> names;                /* +0x70: the nodes it is for; none names them all */
    int filtered;                             /* +0x88: whether the two filters below are used */
    Array01343a80<Record01368c90> meshFilter; /* +0x90 */
    Array01343a80<Record0021e920> bodyFilter; /* +0xa8 */
    int following;                            /* +0xc0 */
    int held;                                 /* +0xc4 */
    int unknownc8;                            /* +0xc8 */
    int unknowncc;                            /* +0xcc */
    int turned;                               /* +0xd0: whether it is turned to the direction */
    u8 unknownd4[0xc];
    Float4A direction;     /* +0xe0: all zero for none */
    const void *unknownf0; /* +0xf0: whether the cells are walked (0x133b3ca) */
    const void *unknownf8; /* +0xf8 */
    u8 unknown100[0x8];
    const void
        *unknown108; /* +0x108: tested beside each triangle that carries the point (0x133bc88) */
    /* +0x110: goes to the jobs (0x133d187), whose function reads its words (0x208c5b to 0x208c76) */
    const Extra016a7790 *unknown110;
    u8 unknown118[0x8];
    int unknown120; /* +0x120 */
    u8 unknown124[0xc];
    /* +0x130 to +0x180: six values of the body (FUN_0078b710) */
    Float4A unknown130;
    Float4A unknown140;
    Float4A unknown150;
    Float4A heldPosition; /* +0x160 */
    Float4A unknown170;
    Float4A heldRotation; /* +0x180 */
    Place00214e10 place;  /* +0x190 */
    int triangleChanged;  /* +0x1b0 */
    int triangle;         /* +0x1b4: the one it stands on, an index of the grid's results */
    HeapArray0029ce80<Record0020c3c0> contacts; /* +0x1b8 */
    Object0021e350 grid;                        /* +0x1d0 */
    /* +0x230: emptied ahead of the jobs (0x133d01a), which add their records to it (0x20c1ac) */
    HeapArray0029ce80<Record01344560> unknown230;
    HeapArray0029ce80<Record013398d0> results; /* +0x248: two for each record of contacts */
    Object0021e410 *source;                    /* +0x260 */
    u8 unknown268[0x8];
    Box013398d0 box; /* +0x270: about the held place, handed to the source (0x206ed0) */
    /* +0x290: its address goes to the jobs (0x133d14e), which take it at their end (0x20c0b5) */
    Lock059458a4 unknown290;
};

/* derived name: the section entered in the list below (leaf_002075e0.cpp) */
void FUN_002075e0(Section013398d0 *section);

/* derived name: the triangles about the held place asked for (leaf_00206df0.cpp) */
void FUN_00206df0(Section013398d0 *section);

/* derived name: the sections entered (the block at 0x57c9f70, the count at 0x57c9f78, the lock at
 * 0x57c9f84). The object is leaf_00208ba0.cpp's: that file's initialiser makes it (FUN_00208600,
 * 0x208812 to 0x208850), the second of its four arrays; FUN_013398d0 walks it */
extern Array01343a80<Ref00503fb0<Section013398d0>> D_57c9f70;

#endif
