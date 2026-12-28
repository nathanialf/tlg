/* src/include/tlg_game_section0020c570.h: a section of a mesh that looks for
 * the nearest place about it (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_SECTION0020C570_H
#define TLG_GAME_SECTION0020C570_H

#include <float.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_boxquery013398d0.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_query013da830.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: what a section below hands on with the search for its contacts: two words of it are
 * read once, ahead of everything else (0x20c5aa, 0x20c5ae). Its class is not traced */
struct Object0020c5aa { /* derived name */
    u8 unknown0[0x10];
    const void *unknown10; /* +0x10 */
    u8 unknown18[0x30];
    const void *unknown48; /* +0x48 */
};

/* derived names: the nearest place a section below has found: emptied member by member where the
 * section is entered (FUN_00207e70, 0x20817a to 0x2082fd) */
struct Nearest0020c570 { /* derived name */
    int met;             /* +0x0: 1 with a place found (0x20d0cb), what follows filled with it */
    float distance;      /* +0x4: from the position to the place (0x20d14a) */
    u8 unknown8[0x8];
    Float4A place;           /* +0x10: the nearest place (0x20d128) */
    Float4A unknown20;       /* +0x20: its contact's +0x20 (0x20d140) */
    int triangle;            /* +0x30: its contact's triangle (0x20d15b) */
    int unknown34;           /* +0x34 */
    Float4A unknown40;       /* +0x40 */
    QuerySource013da830 hit; /* +0x50: made from the triangle met (0x20d173) */
};

/* derived names: a section of a mesh that looks for the nearest place about it, on the heap
 * "mesh_section_nearest" (D_57c9f50). FUN_0133dc50 makes a job for each one entered at 0x57c9fa0; the
 * grid, the filters and what goes with them are Section013398d0's (leaf_013398d0.cpp) at other
 * places. The rest is not traced */
struct Section0020c570 : Counted00c14bc0 { /* derived name */
    float halfSize;  /* +0xc: with the next, the contact's two sizes (0x207eb9, 0x207ebe) */
    float thickness; /* +0x10 */
    u8 unknown14[0xc];
    Float4A rotation; /* +0x20: the contact's (0x207ea3) */
    Float4A position; /* +0x30: what a place's distance is taken from (0x20cafd) */
    float angle;      /* +0x40: an angle in degrees, negative for none (0x20cd42, 0x20cfd4) */
    int triangleMask; /* +0x44: tested with a triangle's own mask (0x20caed) */
    int unknown48;    /* +0x48: set, the physics is not asked for the bodies (0x208098) */
    int mask;         /* +0x4c: the search's */
    Elements0021e410 elements; /* +0x50: the components whose triangles are asked for (0x207f80) */
    int filtered;              /* +0x68: whether the two filters below are used */
    Array01343a80<Record01368c90> meshFilter; /* +0x70 */
    Array01343a80<Record0021e920> bodyFilter; /* +0x88 */
    const void *unknowna0;                    /* +0xa0: whether the cells are walked (0x20c90c) */
    const void *unknowna8;                    /* +0xa8 */
    const Object0020c5aa *unknownb0;          /* +0xb0 */
    u8 unknownb8[0x8];
    /* +0xc0: the section's contact, the record a task of the other section's job is handed
     * (tlg_game_object016a7790.h): it goes whole to the search for contacts (0x20c9a8) and a
     * direction is taken through its second matrix (+0x100, 0x20cdcb). Inferred from the fit
     * (0x90 bytes, to the grid at +0x150) and from FUN_00a67170 reading floats through it up to
     * +0x80 (0xa671e7 to 0xa672a3) */
    Record0020c3c0 contact;
    Object0021e350 grid;                        /* +0x150 */
    HeapArray0029ce80<Record01344560> contacts; /* +0x1b0 */
    u8 unknown1c8[0x8];
    Nearest0020c570 nearest; /* +0x1d0 */
    Object0021e410 *source;  /* +0x290 */
    u8 unknown298[0x8];
    Box013398d0 box; /* +0x2a0 */
    /* +0x2c0: the bodies found in the box, released one by one (0x207fd2 to 0x20808e) */
    Array01343a80<Ref00503fb0<Object01343880>> touched;
};

/* derived name: the sections entered for that search, under the array's own
 * lock (FUN_0133dc50 takes it at 0x133dc77 and makes a job for each element,
 * 0x133dd61): defined in leaf_00208ba0.cpp behind the other three, the fourth
 * array that file's initialiser makes (0x2088bb) */
extern Array01343a80<Ref00503fb0<Section0020c570>> D_57c9fa0;

/* derived name: the section entered in that list (leaf_00208ba0.cpp) */
void FUN_00207e70(Section0020c570 *section);

#endif
