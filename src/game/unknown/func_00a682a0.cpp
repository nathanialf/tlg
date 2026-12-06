/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00a682a0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5828c60(D_15cb5dd, false);
Name D_5828c64(D_15cb5e6, false);

/* derived names: the 0xc0-byte element of the array FUN_00a734c0 extends.
 * Its constructor sets, in this order (the base's stores, all before the
 * first read of this unit's VECTOR_W): the bounds (1e9, 1e9, 1e9, 1) and
 * (-1e9, -1e9, -1e9, 1) at +0x90 and +0xa0, zero at +0x80 and from +0x20 to
 * +0x40, the colour 0xff00ff00 at +0x40, 1 at +0x44 and -1 at +0xb0; then
 * the four vectors at +0x0, +0x50, +0x10 and +0x60 to VECTOR_W, then -1 and
 * 0 at +0xb4 and +0xb8. The fields are not traced. */
struct Record00a734c0 { /* derived name */

    Record00a734c0()
    {
        unknown90 = Float4(1e9f, 1e9f, 1e9f, 1.0f);
        unknowna0 = Float4(-1e9f, -1e9f, -1e9f, 1.0f);
        unknown80 = _mm_setzero_ps();
        unknown20 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
        unknown30 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
        unknown40 = 0xff00ff00u;
        unknown44 = 1.0f;
        unknownb0 = -1.0f;
        setLanes(unknown0, VECTOR_W);
        setLanes(unknown50, VECTOR_W);
        setLanes(unknown10, VECTOR_W);
        setLanes(unknown60, VECTOR_W);
        unknownb4 = -1;
        unknownb8 = 0;
    }

    Vec4 unknown0;    /* +0x0 */
    Vec4 unknown10;   /* +0x10 */
    Float4 unknown20; /* +0x20 */
    Float4 unknown30; /* +0x30 */
    u32 unknown40;    /* +0x40: a colour */
    float unknown44;  /* +0x44 */
    u8 unknown48[8];
    Vec4 unknown50;   /* +0x50 */
    Vec4 unknown60;   /* +0x60 */
    Vec4 unknown70;   /* +0x70: not set */
    Vec4 unknown80;   /* +0x80 */
    Float4 unknown90; /* +0x90: a box's lowest point */
    Float4 unknowna0; /* +0xa0: its highest */
    float unknownb0;  /* +0xb0 */
    int unknownb4;    /* +0xb4 */
    int unknownb8;    /* +0xb8 */
};

/* FUN_00a734c0: default elements appended (the count raised by the number,
 * the block grown when it is too small, then each new element built) */
// NONMATCHING: 3 compiles (round 1004E), same size class: the stores of +0x40 (0xff00ff00) and +0x44 (1.0f) come out merged into one 64-bit store here (`movabs`), two dword stores in the base; the rest of the element's stores in the base's order. With the members set in the initialiser list (compile 2, 97/105, 437 bytes) the two stayed apart but the vector stores came out in offset order (0x20, 0x80, 0x90; the base 0x90, 0x80, 0x20).
template void Array05943280<Record00a734c0>::addDefault(unsigned);
