/* src/include/tlg_game_object016ba730.h: the class whose vtable is at
 * 0x16ba730 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BA730_H
#define TLG_GAME_OBJECT016BA730_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba190.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a table of up to 0x400 objects, each with its count of
 * users, under a spin lock: FUN_00b88760 gives an object its place (the
 * index it already has, its count raised; else the first free entry, else
 * a new one at the end while there is room; -1 when full), FUN_00b88940
 * takes a user off an index. The renderer holds one at +0x45f0
 * (FUN_0095be70 at 0x95c2e2, FUN_00d501d0 at 0xd5162c) */
struct Record00d4d6b0 { /* derived name */

    struct Entry {          /* derived name */
        int count;          /* +0x0: its users */
        const void *object; /* +0x8: compared, never read through */
    };

    int FUN_00b88760(const void *object);

    Entry entries[0x400]; /* +0x0 */
    unsigned count;       /* +0x4000: the entries in use */
    Lock059458a4 lock;    /* +0x4004 */
};

/* derived names: the object D_5835fb0 points to, as far as the destructor
 * reads it: the record at +0x45f0 it hands to FUN_00b88940 */

struct Object05835fb0 {
    u8 unknown0[0x45f0];
    Record00d4d6b0 record45f0; /* +0x45f0 */
};

extern Object05835fb0 *D_5835fb0;

void FUN_00b88940(Record00d4d6b0 *record, int index); /* derived name; not traced */

/* derived names: elements of the two arrays below with nothing to release
 * (not traced) */
struct Element00d4d6b0 {
    u8 unknown0[0x4];
};

/* derived names: the class whose vtable is at 0x16ba730
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d4d3b0
 * and its destructor FUN_00d4d6b0), derived from Object016ba190 (`call
 * 0xd23490` with the name at 0xd4d3bd, the destructor's tail call to
 * 0xd237d0). Its own fields are read from the constructor's stores and from
 * what the destructor tears down: counted references from +0xf8 to +0x260,
 * a matrix at +0x110, an index at +0x160 (none when negative), two arrays at
 * +0x168 and +0x200 and a name at +0x258. */
class Object016ba730 : public Object016ba190 /* derived name */
{
  public:
    Object016ba730(const Name &name); /* FUN_00d4d3b0 */
    virtual ~Object016ba730();

  private:
    Ref00503fb0<Object016b9108> heldF8;  /* +0xf8 */
    Ref00503fb0<Object016b9108> held100; /* +0x100 */
    u8 unknown108[0x8];
    float matrix110[4][4]; /* +0x110: the identity from the constructor's body */
    Float4A unknown150;    /* +0x150: zero from the constructor's body */
    int index160;          /* +0x160: -1; handed back to the record when not negative */
    u8 unknown164[0x4];
    Array01343a80<Element00d4d6b0> array168; /* +0x168 */
    int unknown180;                          /* +0x180: zero */
    int unknown184;                          /* +0x184: -1 from the constructor's body */
    u64 unknown188;                          /* +0x188: 0x80000000, one 64-bit store (0xd4d42a) */
    int unknown190;                          /* +0x190: 1 */
    int unknown194[6];                       /* +0x194: zeros */
    Float4A unknown1b0;                      /* +0x1b0: zero from the constructor's body */
    Float4A unknown1c0[2];                   /* +0x1c0: zero from the constructor's body */
    /* +0x1e0, +0x1e8: emptied by compare-and-swap in the constructor's body
     * (0xd4d570, 0xd4d600) */
    AtomicRef0045c470<Object016b9108> held1e0[2];
    int unknown1f0; /* +0x1f0: zero */
    u8 unknown1f4[0x4];
    Ref00503fb0<Object016b9108> held1f8;     /* +0x1f8 */
    Array01343a80<Element00d4d6b0> array200; /* +0x200 */
    u8 unknown218[0x8];
    u8 unknown220[0x30];                 /* +0x220: cleared by the constructor's body */
    Ref00503fb0<Object016b9108> held250; /* +0x250 */
    Name name258;                        /* +0x258 */
    u8 unknown25c[0x4];
    Ref00503fb0<Object016b9108> held260; /* +0x260 */
};

#endif
