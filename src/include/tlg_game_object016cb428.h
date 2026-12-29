/* src/include/tlg_game_object016cb428.h: the classes whose vtables are at
 * 0x16cb3e8, 0x16cb408, 0x16cb428 and 0x16cb448 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB428_H
#define TLG_GAME_OBJECT016CB428_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_record00639e80.h"

/* derived names: objects of 0x80 bytes inside GameCamera, from +0x2820 to
 * +0x3140 (tlg_game_gamecamera.h), built in line by its constructor
 * FUN_006339a0 (config/vtables.derived.base.txt). The four vtables hold
 * the same two slots, the shared empty destructor 0x1af750 and the shared
 * deleting one 0x21a00, so no class has a body of its own. Each object
 * clears its words from +0x10 to +0x7c; the three classes over the first
 * store their kind at +0x74 (1 for 0x16cb408, 2 for 0x16cb428, 3 for
 * 0x16cb448: `mov dword [rbx+0x2bb4], 1` at 0x63407d), which splits the
 * clear before it (0x60 bytes and the word at +0x70) from the word at +0x78
 * after it. +0x8 is not stored. */
/* derived name: the fields of those objects, their first base and not
 * polymorphic (it lies after the vptr, at +0x10 with its alignment, so +0x8
 * is padding): its constructor clears them before the class's vptr is
 * stored, so each object's vptr store follows its clear in the base
 * (`mov [rbx+0x90], rdi` after the four stores of +0xa0 to +0x10b at
 * 0x690a82, PointingCamera's constructor) */
struct Part016cb3e8 /* derived name */
{
    explicit Part016cb3e8(int kind)
        : unknown10(0.0f, 0.0f, 0.0f, 0.0f), unknown20(0.0f, 0.0f, 0.0f, 0.0f),
          unknown30(0.0f, 0.0f, 0.0f, 0.0f), unknown40(), unknown6c(0), unknown70(0), kind74(kind),
          unknown78_0(0), unknown78_3(0)
    {
    }

    /* derived name: takes a new place, without its height for the first kind
     * and with its height alone for the second, in all three vectors, and
     * starts again (0x699eb9, 0x69a2c9 and 0x69a35c in FUN_00699e30;
     * 0x699ade in FUN_006996b0) */
    void setPlace(const Float4A &place)
    {
        unknown10 = place;
        switch (kind74) {
        case 1:
            unknown10.y = 0.0f;
            break;
        case 2:
            unknown10.x = 0.0f;
            unknown10.z = 0.0f;
            break;
        }
        unknown20 = unknown10;
        unknown30 = unknown10;
        unknown40 = Record00639e80();
        unknown78_0 = 3;
    }

    Float4A unknown10;        /* +0x10 of the object */
    Float4A unknown20;        /* +0x20 */
    Float4A unknown30;        /* +0x30 */
    Record00639e80 unknown40; /* +0x40 */
    int unknown6c;            /* +0x6c */
    int unknown70;            /* +0x70 */
    int kind74;               /* +0x74 */
    unsigned unknown78_0 : 3; /* +0x78: 3 from setPlace() */
    unsigned unknown78_3 : 29;
};

class Object016cb3e8 : public Part016cb3e8 /* derived name */
{
  public:
    explicit Object016cb3e8(int kind = 0) : Part016cb3e8(kind) {}

    virtual ~Object016cb3e8() {}
};

class Object016cb408 : public Object016cb3e8 /* derived name */
{
  public:
    Object016cb408() : Object016cb3e8(1) {}
};

class Object016cb428 : public Object016cb3e8 /* derived name */
{
  public:
    Object016cb428() : Object016cb3e8(2) {}
};

class Object016cb448 : public Object016cb3e8 /* derived name */
{
  public:
    Object016cb448() : Object016cb3e8(3) {}
};

#endif
