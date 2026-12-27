/* src/include/tlg_game_object016ad480.h: the class whose vtable is at
 * 0x16ad480, derived from Object00774560 (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AD480_H
#define TLG_GAME_OBJECT016AD480_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"

/* derived names: what the reference at +0x1e8 of Object016ad480 holds: a
 * counted object (the destructor drops it, `cmp dword [r12+8], 0xdeadc0de`
 * at 0x784a5a) with an int at +0x120 and six values from +0x130, copied
 * from the body by slot 11, then handed to FUN_00206df0; the rest is not
 * traced */
struct Record0078b710 : public Counted00c14bc0 { /* derived name */
    u8 unknownc[0x114];
    int unknown120; /* +0x120 */
    u8 unknown124[0xc];
    Float4A unknown130; /* +0x130 */
    Float4A unknown140; /* +0x140 */
    Float4A unknown150; /* +0x150 */
    Float4A unknown160; /* +0x160 */
    Float4A unknown170; /* +0x170 */
    Float4A unknown180; /* +0x180 */
};

void FUN_00206df0(Record0078b710 *record); /* derived name: not traced */

/* derived names: the 0x90-byte record Object016ad480 holds at +0x250 and
 * +0x5a0, set back by slot 15 (FUN_0078ce00): the ints at +0x0 and +0x70
 * to -1, two rotations to the identity, the pointers at +0x20 and +0x28
 * (set by FUN_00784d50) to null, the three floats at +0x40 to zero, the two
 * directions at +0x4c and +0x5c to the x axis (the base builds (1, 0, 0, 0)
 * as integers at 0x78ce0f: copies of a constant) and the float at +0x6c to 1;
 * the point at +0x30 (FUN_00784d50) is left alone */
struct Track0078ce00 { /* derived name */

    void reset() /* derived name */
    {
        unknown0 = -1;
        unknown4 = 0;
        unknown10.set(0.0f, 0.0f, 0.0f, 1.0f);
        unknown20 = 0;
        unknown28 = 0;
        unknown40 = 0.0f;
        unknown44 = 0.0f;
        unknown48 = 0.0f;
        const Float4Data axisX = {1.0f, 0.0f, 0.0f, 0.0f};
        unknown4c = axisX;
        unknown5c = axisX;
        unknown6c = 1.0f;
        unknown70 = -1;
        unknown74 = 0;
        unknown78 = 0;
        unknown80.set(0.0f, 0.0f, 0.0f, 1.0f);
    }

    int unknown0; /* +0x0 */
    int unknown4; /* +0x4 */
    u8 unknown8[0x8];
    Float4A unknown10; /* +0x10 */
    void *unknown20;   /* +0x20 */
    void *unknown28;   /* +0x28 */
    Float4A unknown30; /* +0x30 */
    float unknown40;   /* +0x40 */
    float unknown44;   /* +0x44 */
    float unknown48;   /* +0x48 */
    Float4 unknown4c;  /* +0x4c */
    Float4 unknown5c;  /* +0x5c */
    float unknown6c;   /* +0x6c */
    int unknown70;     /* +0x70 */
    int unknown74;     /* +0x74 */
    int unknown78;     /* +0x78 */
    u8 unknown7c[0x4];
    Float4A unknown80; /* +0x80 */
};

/* derived names: the class whose vtable is at 0x16ad480
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00783b40
 * and its destructor FUN_007847d0), derived from Object00774560. Its fields
 * are traced where the constructor makes them, slots 11 and 15 use them and
 * the destructor tears them down. The destructor is the class's key
 * function (leaf_007847d0.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016ad480 : public Object00774560 /* derived name */
{
  public:
    virtual ~Object016ad480();
    virtual void slot6(const Start00774760 *start); /* FUN_00785d40 */
    virtual void slot11(Pose0077bac0 *pose);        /* FUN_0078b710 */
    virtual void slot15(Pose0077bac0 *pose);        /* FUN_0078ce00 */

  private:
    u8 unknownfc[0x4];
    /* +0x100: emptied by the destructor's body before the members go (the
     * exchange with 0 at 0x7847ea), then released again as a member */
    AtomicRef0045c470<Object016b9108> held100;
    Name name108; /* +0x108 */
    u8 unknown10c[0x8];
    /* +0x114, +0x11c, +0x120: -1.0, and the second copied to the third, by slot 6 (FUN_00785d40) */
    float unknown114;
    u8 unknown118[0x4];
    float unknown11c;
    float unknown120;

  public:
    float unknown124; /* +0x124: the fraction FUN_00785910 turns by */
    u8 unknown128[0x8];
    Float4A unknown130; /* +0x130: a rotation, read by FUN_00785910 */

  private:
    Float4A unknown140; /* +0x140: (0, 0, 0, 1) from slot 6 */
    int unknown150;     /* +0x150: the bits of the body's +0xb08 slot 6 does not pass on */
    u8 unknown154[0xc];
    /* +0x160: rotations, the identity appended by the constructor
     * (`shl r15, 4` and the 16-byte store at 0x7840db) */
    Array01343a80<Float4A> rotations160;
    u8 unknown178[0x28];
    Array01343a80<Name> names1a0; /* +0x1a0 */
    Array01343a80<Name> names1b8; /* +0x1b8 */
    u8 unknown1d0[0x18];
    Ref00503fb0<Record0078b710> unknown1e8; /* +0x1e8 */
    Ref00503fb0<Object016b9108> held1f0;    /* +0x1f0 */
    u8 unknown1f8[0xc];
    /* +0x204, +0x208, +0x218, +0x21c: set by slot 6 from the body's mode (FUN_00785d40) */
    int unknown204;
    int unknown208;
    u8 unknown20c[0xc];
    int unknown218;
    int unknown21c;
    Array01343a80<Name> names220; /* +0x220 */
    u8 unknown238[0x4];
    int unknown23c; /* +0x23c: zero from slot 6 */
    u8 unknown240[0x10];
    Track0078ce00 unknown250;  /* +0x250 */
    Object00214e10 unknown2e0; /* +0x2e0 */
    Track0078ce00 unknown5a0;  /* +0x5a0 */
    u8 unknown630[0x20];
    AtomicRef0045c470<Object016b85e0> unknown650; /* +0x650 */
    u8 unknown658[0x78];
    Object0134f620 objects6d0; /* +0x6d0 */
    u8 unknown6e8[0x2c];
    int unknown714; /* +0x714: -1 from slot 6 (FUN_00785d40) */
};

static_assert(__builtin_offsetof(Object016ad480, unknown124) == 0x124,
              "Object016ad480::unknown124");
static_assert(__builtin_offsetof(Object016ad480, unknown130) == 0x130,
              "Object016ad480::unknown130");

/* the rotation at +0x130 (four-byte aligned, `vmovups`) taken toward the
 * identity by the fraction at +0x124, into `out` (leaf_00785910.cpp) */
void FUN_00785910(Float4 *out, const Object016ad480 *self); /* derived name */

#endif
