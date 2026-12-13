/* src/include/tlg_game_object016aac80.h: the class whose vtable is at
 * 0x16aac80 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AAC80_H
#define TLG_GAME_OBJECT016AAC80_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

struct Target00507f80; /* derived name */
class Object016aac80;

struct Object057c9390 { /* derived name */
    u8 unknown0[0xc8];
    Target00507f80 *unknownc8; /* +0xc8 */
};

extern Object057c9390 *D_57c9390;

/* called with the object by slot 9 and by the destructor when the pointer
 * at +0xc8 of the object at 0x57c9390 is set; not traced */
void FUN_00507f80(Target00507f80 *target, Object016aac80 *object); /* derived name */

/* derived names: the class whose vtable is at 0x16aac80
 * (config/vtables.derived.base.txt, stored by its factory FUN_00506af0, which
 * allocates 0x290 bytes, and by its destructor FUN_00506ef0), derived from
 * the scene node Object016b85e0 (the destructor ends in that class's,
 * `jmp 0xc55550`). Slots 8 to 23 are the class's: slot 9 is FUN_00506eb0
 * (leaf_00506eb0.cpp), slots 12 to 22 the accessors FUN_01354180 to
 * FUN_01354220. The destructor is the class's key function
 * (leaf_00506ef0.cpp), so that unit emits the vtable and the destructors. */
class Object016aac80 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in its creator FUN_00506af0 after the base's 0xc55320: the
     * Names' constructors (+0x278's store first, 0x506c22), the fields set
     * in the body (0x506c17..0x506c64), then bit 4 of the flags at +0x20 */
    Object016aac80(const Name &name) : Object016b85e0(name)
    {
        unknown238 = 0;
        unknown23c = 0;
        unknown240 = 0;
        unknown244 = 0;
        unknown24c = 0;
        unknown250 = 0;
        naviType = 0;
        flags25c = 2;
        color = 0xffff0000;
        unknown264 = 1.0f;
        radius = 1.0f;
        halfHeight = 1.0f;
        halfWidth = 1.0f;
        halfDepth = 1.0f;
        specialFlag = 0;
        unknown280 = 0;
        flags |= 0x10;
    }

    virtual ~Object016aac80();
    virtual void slot8();           /* derived name; FUN_00506cb0 (leaf_00506cb0.cpp) */
    virtual void slot9();           /* derived name; FUN_00506eb0 */
    virtual void slot10();          /* derived name; FUN_00506fe0 (leaf_00506fe0.cpp) */
    virtual void slot11();          /* derived name; FUN_00507270, not traced */
    virtual void slot12();          /* derived name; FUN_01354180 */
    virtual void slot13();          /* derived name; FUN_01354190 */
    virtual void slot14();          /* derived name; FUN_013541a0 */
    virtual void slot15();          /* derived name; FUN_013541b0 */
    virtual void slot16();          /* derived name; FUN_013541c0 */
    virtual void slot17();          /* derived name; FUN_013541d0 */
    virtual void slot18();          /* derived name; FUN_013541e0 */
    virtual void slot19();          /* derived name; FUN_013541f0 */
    virtual void slot20();          /* derived name; FUN_01354200 */
    virtual void slot21();          /* derived name; FUN_01354210 */
    virtual void slot22();          /* derived name; FUN_01354220 */
    virtual void slot23(int value); /* derived name; FUN_00506fd0 */

  private:
    int unknown238; /* +0x238: 0 from the constructor; not traced */
    int unknown23c; /* +0x23c: 0 from the constructor; not traced */
    int unknown240; /* +0x240: 0 from the constructor; not traced */
    int unknown244; /* +0x244: 0 from the constructor; not traced */
    u8 unknown248[0x4];
    int unknown24c; /* +0x24c: 0 from the constructor; not traced */
    int unknown250; /* +0x250: 0 from the constructor; not traced */
    Name name254;   /* +0x254: "Tag" */
    /* +0x258 to +0x274: the fields "SmallAnimalNaviPoint" registers (type
     * 0x57da148, 0x290 bytes, parent "Entity"; FUN_002370b0 at 0x28bb82):
     * NaviType, Flags, Color, Radius, HalfHeight, HalfWidth, HalfDepth */
    int naviType;
    int flags25c;
    unsigned color;       /* +0x260: 0xffff0000 from the constructor */
    float unknown264;     /* +0x264: 1.0 from the constructor */
    float radius;         /* +0x268 */
    float halfHeight;     /* +0x26c */
    float halfWidth;      /* +0x270 */
    float halfDepth;      /* +0x274 */
    Name name278;         /* +0x278: "NextNavipointLink"; empty from the factory */
    unsigned specialFlag; /* +0x27c: "SpecialFlag" */
    int unknown280;       /* +0x280: 0 from the constructor; not traced */
    u8 unknown284[0xc];
};

extern Type00503fb0 *D_57da148; /* derived name: the type of Object016aac80 */

/* derived names: the object at +0xc8 of the one at 0x57c9390, as far as
 * slot 8 reads it: an array of references to the objects of the class above,
 * its lock at +0xac in the array's tail (0x506cfd); slot 9 and the destructor
 * hand the object to FUN_00507f80 with it. The rest not traced. */
struct Target00507f80 { /* derived name */
    u8 unknown0[0x98];
    Array01343a80<Ref00503fb0<Object016aac80>> points98; /* +0x98 */
};

/* appends a reference to the array (the growth is tlg_game_array.h's); slot 8
 * appends the object itself under the array's lock (0x506e00) */
void FUN_004f38b0(Array05943280<Ref00503fb0<Object016aac80>> *array,
                  const Ref00503fb0<Object016aac80> &value); /* derived name */

#endif
