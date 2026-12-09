/* src/include/tlg_game_object016ab5d0.h: the class whose vtable is at 0x16ab5d0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AB5D0_H
#define TLG_GAME_OBJECT016AB5D0_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016cb108.h"
#include "tlg_math.h"

/* derived names: the block the pointer at +0x188 of Object016ab5d0 owns
 * (deleted by its destructor, `call 0x14b0248`): only its array at +0x7170
 * is released; the rest is not traced */
struct Holder016ab5d0_188 { /* derived name */
    u8 unknown0[0x7170];
    Array05943280<u32> values7170; /* +0x7170: elements not traced */
};

/* derived name: the class of the objects the array at +0x270 of
 * Object016ab5d0 holds, over the root (not traced): the destructor tears
 * that array down in line, an instantiation of its own */
class Item016ab5d0_270 : public Object016b9108 /* derived name */
{
};

/* derived names: what the reference at +0x4d8 of Object016ab5d0 reaches
 * at its +0x1b8: two rows at +0x2b0 and +0x2c0, copied by the owner's slot
 * 8 of Object016a8110 (FUN_002c4300); the rest is not traced */
struct Rows016ab5d0 { /* derived name */
    u8 unknown0[0x2b0];
    Float4A row2b0; /* +0x2b0 */
    Float4A row2c0; /* +0x2c0 */
};

/* derived name: the object the reference at +0x4d8 of Object016ab5d0
 * holds, over the root: its pointer at +0x1b8 (FUN_002c4300); the rest is
 * not traced */
class Part016ab5d0_4d8 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x194];
    Rows016ab5d0 *rows1b8; /* +0x1b8 */
};

/* derived names: the class whose vtable is at 0x16ab5d0
 * (config/vtables.derived.base.txt, stored by FUN_00547030 FUN_0054cdd0), 0x5f0 bytes
 * (`mov edi, 0x5f0` before operator new in its creator FUN_00537c70),
 * derived from Object016cb108 (tlg_game_object016cb108.h: the constructor
 * calls FUN_013589f0 first, the destructor ends in `jmp 0x1358d70`). Its
 * constructor FUN_00547030 is not written. Its fields are traced where the
 * destructor FUN_0054cdd0 (leaf_0054cdd0.cpp) tears them down; the rest are
 * not traced. FUN_0054daa0, slot 1, is the deleting destructor. */
class Object016ab5d0 : public Object016cb108 /* derived name */
{
  public:
    Object016ab5d0(const Name &name); /* FUN_00547030 */
    virtual ~Object016ab5d0();

  private:
    Holder016ab5d0_188 *holder188; /* +0x188: deleted by the destructor */
    Array05943280<u32> values190;  /* +0x190: elements not traced */
    u8 unknown1a8[0x38];
    /* +0x1e0: emptied by compare-and-swap in the destructor's body, then
     * released again as a member */
    AtomicRef0045c470<Object016b9108> reference1e0;
    u8 unknown1e8[0x1c];
    Name name204; /* +0x204 */
    Name name208; /* +0x208 */
    u8 unknown20c[0x2c];
    Ref00503fb0<Object016b9108> held238; /* +0x238 */
    Ref00503fb0<Object016b9108> held240; /* +0x240 */
    Ref00503fb0<Object016b9108> held248; /* +0x248 */
    Ref00503fb0<Object016b9108> held250; /* +0x250 */
    Ref00503fb0<Object016b9108> held258; /* +0x258 */
    u8 unknown260[0x10];
    Array05943280<Ref00503fb0<Item016ab5d0_270>> items270; /* +0x270 */
    u8 unknown288[0x38];
    Array05943280<u32> values2c0; /* +0x2c0: elements not traced */
    u8 unknown2d8[0x8];
    Array05943280<u32> values2e0; /* +0x2e0: elements not traced */
    Array05943280<u32> values2f8; /* +0x2f8: elements not traced */
    Array05943280<u32> values310; /* +0x310: elements not traced */
    Array05943280<u32> values328; /* +0x328: elements not traced */
    Array05943280<u32> values340; /* +0x340: elements not traced */
    Array05943280<u32> values358; /* +0x358: elements not traced */
    Array05943280<Name> names370; /* +0x370 */
    u8 unknown388[0x8];
    Array05943280<u32> values390; /* +0x390: elements not traced */
    Array05943280<u32> values3a8; /* +0x3a8: elements not traced */
    u8 unknown3c0[0x54];

  public:
    Name actTargetName; /* +0x414: "ActTarget_Name" */
    int actTargetType;  /* +0x418: "ActTarget_Type" */

  private:
    Name name41c; /* +0x41c: "ActTargetAreaInfo_Name" */
    Name name420; /* +0x420 */
    Name name424; /* +0x424 */
    u8 unknown428[0x60];

  public:
    Name gazeTargetName; /* +0x488: "GazeTarget_Name" */

  private:
    Name name48c; /* +0x48c: "GazeLastTarget_Name" */

  public:
    int gazeTargetType; /* +0x490: "GazeTarget_Type" */

  private:
    u8 unknown494[0x20];
    Name name4b4; /* +0x4b4 */
    u8 unknown4b8[0x8];
    Array05943280<Name> names4c0; /* +0x4c0 */

  public:
    /* +0x4d8: read by FUN_002c4300 for the rows at its +0x1b8 */
    Ref00503fb0<Part016ab5d0_4d8> held4d8;

  private:
    Ref00503fb0<Object016b9108> held4e0; /* +0x4e0 */
    u8 unknown4e8[0x4];
    Name name4ec; /* +0x4ec */
    u8 unknown4f0[0xc];
    Name name4fc; /* +0x4fc */
    u8 unknown500[0x88];
    Array05943280<u32> values588; /* +0x588: elements not traced */
    u8 unknown5a0[0x50];
};

static_assert(offsetof(Rows016ab5d0, row2b0) == 0x2b0 &&
                  offsetof(Part016ab5d0_4d8, rows1b8) == 0x1b8 &&
                  offsetof(Object016ab5d0, actTargetType) == 0x418 &&
                  offsetof(Object016ab5d0, gazeTargetType) == 0x490 &&
                  offsetof(Object016ab5d0, held4d8) == 0x4d8,
              "Object016ab5d0");

#endif
