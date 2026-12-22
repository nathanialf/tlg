/* src/include/tlg_game_object016a7c38.h: the class whose vtable is at 0x16a7c38
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7C38_H
#define TLG_GAME_OBJECT016A7C38_H

#include "tlg_game_object01343880.h"
#include "tlg_game_node.h"
#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_game_name.h"

/* derived names: the point the search leaves and how far along it is, cleared
 * as one (0x2a2588, 0x2a2591). FUN_002a2db0 keeps the best point's four lanes
 * apart and stores them one by one (0x2a3d3c to 0x2a3d57), then a float at
 * +0x10 (0x2a3d74). */
struct Target016a7c38 { /* derived name */

    void reset() /* derived name */
    {
        point.set(0.0f, 0.0f, 0.0f, 0.0f);
        unknown10 = 0.0f;
        unknown14 = 0;
    }

    Float4A point;   /* +0x0 */
    float unknown10; /* +0x10 */
    int unknown14;   /* +0x14: not read */
};

/* derived names: the class whose vtable is at 0x16a7c38
 * (config/vtables.derived.base.txt, stored by FUN_002a2460 FUN_002a2a00), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's).
 * Its own fields are traced only where its destructor FUN_002a2a00 tears them
 * down (the counted references at +0x100, +0x68, +0x38, the Names at +0x60, +0x44, +0x40, +0x34, the blocks at +0x120, +0x108, +0x78); the rest are not traced.
 * The creator FUN_002a2300 allocates 0x140 bytes (`mov edi, 0x140` before operator new). */
class Object016a7c38 : public Object01343880 /* derived name */
{
  public:
    Object016a7c38(const Name &name); /* FUN_002a2460, its row named after it (D15) */
    virtual ~Object016a7c38();

    /* the search put back to its start: room for 20 values, the target
     * cleared and its point copied to +0xf0. The constructor (0x2a256d to
     * 0x2a2674) and FUN_002a2db0's opening (0x2a2dcb to 0x2a2ecb) hold the
     * same stores in the same order, each with the target's address made
     * first. */
    void reset() /* derived name */
    {
        unknown90 = 0;
        unknown94 = 0;
        targeta0.reset();
        unknown98 = 0;
        values78.removeAll();
        unknownc0.set(0.0f, 0.0f, 0.0f, 0.0f);
        unknownd0 = 0;
        values120.clear(20);
        unknown50.set(0.0f, 0.0f, 0.0f, 1.0f);
        unknownd8 = 0;
        unknownf0 = targeta0.point;
        unknowndc = 0;
        unknowne0 = 0;
        unknowne4 = 0;
    }

    /* the base's int at +0x30: FUN_00314a60 goes on only when it is 1 */
    int state() const /* derived name */
    {
        return unknown30;
    }

    Name name34; /* +0x34: released by the destructor (`mov eax, [rbx+0x34]; shl 5`) */
    /* +0x38: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped); FUN_00314a60
     * sets it to a node */
    Ref00503fb0<Object016b9108> held38;
    /* +0x40 and +0x44: released by the destructor (`mov eax, [rbx+0x40]; shl
     * 5`); FUN_00314a60 assigns them its two names */
    Name name40;
    Name name44;
    u8 unknown48[0x8];
    Float4A unknown50; /* +0x50: (0, 0, 0, 1) from the constructor */
    Name name60;       /* +0x60: released by the destructor (`mov eax, [rbx+0x60]; shl 5`) */
    float unknown64;   /* +0x64: 4 from the constructor */
    /* +0x68: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held68;
    float unknown70; /* +0x70: the number FUN_00314a60 is given */
    u8 unknown74[0x4];
    Array01343a80<Float4A> values78; /* +0x78: 16 bytes each, copied whole (0x2a3d31) */
    int unknown90;                   /* +0x90: 1 once the target is found (0x2a3d9d) */
    int unknown94;                   /* +0x94: not read */
    int unknown98;                   /* +0x98 */
    Target016a7c38 targeta0;         /* +0xa0 */
    Float4A unknownc0;               /* +0xc0 */
    int unknownd0;                   /* +0xd0 */
    int unknownd4;                   /* +0xd4: cleared by FUN_00314a60 */
    int unknownd8;                   /* +0xd8 */
    int unknowndc;                   /* +0xdc: 1 from FUN_002a2db0 (0x2a458d) */
    int unknowne0;                   /* +0xe0 */
    int unknowne4;                   /* +0xe4 */
    float unknowne8;                 /* +0xe8: 0.2 from the constructor */
    Float4A unknownf0;               /* +0xf0: the target's point from the constructor */
    /* +0x100: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held100;
    Array01343a80<void *> values108; /* +0x108: pointers (0x2a4464), their class not traced */
    Array01343a80<u32> values120;    /* +0x120: room for 20 from the constructor */
};

static_assert(sizeof(Object016a7c38) == 0x140, "Object016a7c38");

#endif
