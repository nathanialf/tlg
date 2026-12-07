/* src/include/tlg_game_object016ab4e8.h: the class whose vtable is at 0x16ab4e8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AB4E8_H
#define TLG_GAME_OBJECT016AB4E8_H

#include "tlg_game_object01343880.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_array01343a80.h"

/* derived names: a colour of four bytes, blue to alpha, set byte by byte
 * (FUN_005322e0's four `mov byte` stores; the float after each is the
 * class's own: the one at +0x108 is stored with the three after it as one
 * 16-byte constant) */
struct Colour005322e0 { /* derived name */

    Colour005322e0(u8 r_, u8 g_, u8 b_, u8 a_) : b(b_), g(g_), r(r_), a(a_) {}

    u8 b;
    u8 g;
    u8 r;
    u8 a;
};

/* derived names: the class whose vtable is at 0x16ab4e8
 * (config/vtables.derived.base.txt, stored by FUN_005322e0 FUN_00532840), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's).
 * Its own fields are traced only where its destructor FUN_00532840 tears them
 * down (the counted references at +0x1b0, +0x1a8, +0x1a0, +0x198, +0x190, the block at +0xd0, the records at +0x1b8, +0x178, +0x160, +0x60, +0x38); the rest are not traced.
 * The creator FUN_0052e010 allocates 0x1e0 bytes (`mov edi, 0x1e0` before operator new).
 * The rest are typed from the constructor's stores (FUN_005322e0): the
 * arrays with their lock words, five colours (byte by
 * byte), floats and words, 21 words from +0x78 cleared and
 * 21 floats of 90 in the array at +0xd0. */
class Object016ab4e8 : public Object01343880 /* derived name */
{
  public:
    Object016ab4e8(const Name &name); /* FUN_005322e0, its row named after it (D15) */
    virtual ~Object016ab4e8();

  private:
    u8 unknown34[0x4];
    /* +0x38: torn down by the destructor (`lea rdi, [rbx+0x38]; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> record38;
    int unknown50; /* +0x50 */
    int unknown54; /* +0x54 */
    int unknown58; /* +0x58: 4 */
    int unknown5c; /* +0x5c: -1 */
    /* +0x60: torn down by the destructor (`lea rdi, [rbx+0x60]; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> record60;
    int words78[21]; /* +0x78: cleared one by one with the floats at +0xd0 */
    u8 paddingcc[0x4];
    /* +0xd0: 21 floats, each 90 (its block released by the destructor,
     * `mov rax, [rbx+0xd0]; ... cmp ecx, 0xa`) */
    Array01343a80<float> floatsd0;
    Colour005322e0 colore8;  /* +0xe8 */
    float unknownec;         /* +0xec: 2 */
    Colour005322e0 colorf0;  /* +0xf0 */
    float unknownf4;         /* +0xf4: 2 */
    float unknownf8;         /* +0xf8: 60 */
    Colour005322e0 colorfc;  /* +0xfc */
    float unknown100;        /* +0x100: 1 */
    Colour005322e0 color104; /* +0x104 */
    float unknown108;        /* +0x108: 1 */
    float unknown10c;        /* +0x10c: 60 */
    float unknown110;        /* +0x110: 5 */
    float unknown114;        /* +0x114: 2 */
    float unknown118;        /* +0x118: 4 */
    float unknown11c;        /* +0x11c: 1 */
    float unknown120;        /* +0x120: 1 */
    float unknown124;        /* +0x124: 1 */
    float unknown128;        /* +0x128 */
    float unknown12c;        /* +0x12c */
    float unknown130;        /* +0x130 */
    float unknown134;        /* +0x134 */
    float unknown138;        /* +0x138 */
    float unknown13c;        /* +0x13c */
    float unknown140;        /* +0x140: 1 */
    float unknown144;        /* +0x144: 0.04 */
    float unknown148;        /* +0x148: 0.04 */
    Colour005322e0 color14c; /* +0x14c */
    float unknown150;        /* +0x150: 1 */
    float unknown154;        /* +0x154 */
    float unknown158;        /* +0x158: -1 */
    float unknown15c;        /* +0x15c */
    /* +0x160: torn down by the destructor (`lea rdi, [rbx+0x160]; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> record160;
    /* +0x178: torn down by the destructor (`lea rdi, [rbx+0x178]; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> record178;
    /* +0x190: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held190;
    /* +0x198: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held198;
    /* +0x1a0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held1a0;
    /* +0x1a8: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held1a8;
    /* +0x1b0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held1b0;
    /* +0x1b8: torn down by the destructor (`lea rdi, [rbx+0x1b8]; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> record1b8;
    int unknown1d0; /* +0x1d0 */
    int unknown1d4; /* +0x1d4 */
    int unknown1d8; /* +0x1d8 */
    u8 padding1dc[0x4];
};

#endif
