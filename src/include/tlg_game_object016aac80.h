/* src/include/tlg_game_object016aac80.h: the class whose vtable is at
 * 0x16aac80 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AAC80_H
#define TLG_GAME_OBJECT016AAC80_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

struct Target00507f80; /* derived name; not traced */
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
    virtual ~Object016aac80();
    virtual void slot8();           /* derived name; FUN_00506cb0, not traced */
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
    u8 unknown238[0x1c];
    Name name254; /* +0x254 */
    /* +0x258 to +0x274: the fields "SmallAnimalNaviPoint" registers (type
     * 0x57da148, 0x290 bytes, parent "Entity"; FUN_002370b0 at 0x28bb82):
     * NaviType, Flags, Color, Radius, HalfHeight, HalfWidth, HalfDepth */
    int naviType;
    int flags25c;
    u8 color[8];
    float radius;     /* +0x268 */
    float halfHeight; /* +0x26c */
    float halfWidth;  /* +0x270 */
    float halfDepth;  /* +0x274 */
    Name name278;     /* +0x278: empty from the factory */
    u8 unknown27c[0x14];
};

#endif
