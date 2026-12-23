/* src/include/tlg_game_object0139b6b0.h: four arrays of records that each
 * hold one counted reference, members of game classes (game region;
 * docs/TARGETS.md). Every name here is derived. Each is the game's growable
 * array (tlg_game_array.h) over a record whose only member with a destructor
 * is a counted reference (tlg_game_node.h's Ref00503fb0); the array's
 * destructor is a function of its own in the executable, the same body as
 * 0x134f620's with the element's size and the reference's offset: each
 * reference released first to last, the block and the count read again at
 * each one, then the block released. The other fields of the records are
 * not traced. */
#ifndef TLG_GAME_OBJECT0139B6B0_H
#define TLG_GAME_OBJECT0139B6B0_H

#include "tlg_game_pose0145a690.h"
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_math.h"
#include "tlg_game_node.h"

/* 16 bytes, the reference at +0x8 (0x139b6b0: `shl rax, 4; mov r15,
 * [rcx+rax+8]`): a request to a locked list of objects (tlg_game_entry00b470a0.h,
 * whose append copies the int alone, `mov ecx, [r14]; mov [rax+r15], ecx`):
 * the int is 1 for an object to add and 0 for one to remove (FUN_00a092d0
 * tests it at 0xa09694 and gives the requests back at 0xa098a4 to 0xa099cd,
 * the array destroyed by 0x139b6b0) */
struct Entry0139b6b0 /* derived name */
{
    int value;                          /* +0x0 */
    Ref00503fb0<Object016b9108> object; /* +0x8 */
};

typedef Array05943280<Entry0139b6b0> Object0139b6b0; /* derived name */

/* 160 bytes, a name at +0x0 and the reference at +0x8, its block aligned to
 * 16 (0x72bbc0, the array emptied: `lea r13, [rbx+rbx*4]; shl r13, 5`, the
 * reallocation with 0x10; the arrays of FUN_00729190). The rest is not
 * traced. */
struct Entry0072bbc0 /* derived name */
{
    Name name0;                           /* +0x0 */
    Ref00503fb0<Object016b9108> unknown8; /* +0x8 */
    Float4A unknown10[9];                 /* +0x10 */
};

typedef Array05943280<Entry0072bbc0> Object0072bbc0; /* derived name */

/* 64 bytes, the reference at +0x38 (0x135f4e0: `shl rax, 6; mov r15,
 * [rcx+rax+0x38]`), aligned 16: its block is made with alignment 16
 * (FUN_0135f390's emptying, the reallocation with 0x10) */
struct Entry0135f4e0 /* derived name */
{
    Float4A unknown0; /* +0x0 */
    u8 unknown10[0x10];
    float unknown20; /* +0x20: a value in [0, 1] FUN_0135f640 picks the least of */
    u8 unknown24[0x14];
    Ref00503fb0<Object016b9108> unknown38; /* +0x38 */
};

typedef Array05943280<Entry0135f4e0> Object0135f4e0; /* derived name */

/* derived names: the part of Object016cb318 from +0xb0 (FUN_0135f390 is
 * called with its address: 0x6156ff, 0x723484, 0x723609, 0x7238b1,
 * 0x135ec83): two points the entries' values are taken between (+0x0 and
 * +0x10), the entries at +0x30 and a pointer at +0x48; the rest not traced */
struct Object0135f390 /* derived name */
{
    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    u8 unknown20[0x10];
    /* +0x30: with its lock (+0x44, cleared at 0x6156de) */
    Array01343a80<Entry0135f4e0> entries30;
    void *unknown48; /* +0x48 */
};

/* 80 bytes, the reference at +0x48 (0x13e9a00: `lea rcx, [rcx+rcx*4]; shl
 * rcx, 4; mov r15, [rax+rcx+0x48]`). The array at +0x8 of Object013e99e0
 * and Object0147fb20 (leaf_013e99e0.cpp, leaf_0147fb20.cpp), which
 * FUN_013e96f0 empties through FUN_01005130 (clear) and fills through
 * FUN_01005270 (push), so those two and the copy FUN_010053b0 are this
 * record's array's members (tlg_game_object013e99e0.h, leaf_01005270.cpp): a kind at
 * +0x0 (1 for a triangle FUN_013e96f0 takes from a mesh, 0 for one it
 * passes over), three 16-byte aligned points (w 1; a passed-over
 * triangle's three are (1e9, 1e9, 1e9, 1)), an int at +0x40 (0 there) and
 * a counted reference at +0x48, empty there. The points are of the class
 * that is cleared when made: all three where the entry is then written lane
 * by lane (0x13e98bf), two where the third is stored whole (0xff202a), none
 * where all are (0x13e9940). */
struct Entry013e9a00 /* derived name */
{
    int kind;                              /* +0x0 (derived name) */
    Vector0145a690 points[3];              /* +0x10 (derived name) */
    int unknown40;                         /* +0x40 */
    Ref00503fb0<Object016b9108> unknown48; /* +0x48 */
};

typedef Array05943280<Entry013e9a00> Object013e9a00; /* derived name */

/* 96 bytes, the reference at +0x58 (0x1347230: `lea rcx, [rcx+rcx*2]; shl
 * rcx, 5; mov r15, [rax+rcx+0x58]`): a face of three or four points, taken
 * by FUN_010532f0 as one triangle or two (0x1053720 to 0x1053a40) */
struct Entry01347230 /* derived name */
{
    Float4Data points[4]; /* +0x0 (derived name) */
    int unknown40;        /* +0x40: not 0: four points (0x1053a12) */
    u8 unknown44[0xc];
    u32 flags; /* +0x50 (derived name): 0x200000: not taken (0x1053810) */
    Ref00503fb0<Object016b9108> unknown58; /* +0x58 */
};

typedef Array05943280<Entry01347230> Object01347230; /* derived name */

#endif
