/* src/include/tlg_game_object016ba7f8.h: the class whose vtable is at
 * 0x16ba7f8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BA7F8_H
#define TLG_GAME_OBJECT016BA7F8_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived name: the objects the array at +0xa0 holds (counted, derived
 * from the root class): a named value (Object016b64f8's slot 14 looks its
 * thresholds up by name). The array's destructor over them is this unit's
 * alone and has one caller, so the link inlines it in the destructor below,
 * as the base shows (no call to 0x134f620) */
class ElementA0016ba7f8 : public Object016b9108
{
  public:
    u8 unknown24[0x4];
    Name name;   /* +0x28 */
    float value; /* +0x2c */
};

class Object016ba7f8;
class Object016b85e0; /* tlg_game_object016b85e0.h */

/* derived name: called first by the destructor below and by
 * FUN_00d636f0 (leaf_00d636f0.cpp); not traced */
void FUN_00d5c810(Object016ba7f8 *self);

/* derived names: the class whose vtable is at 0x16ba7f8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d5bd60
 * and its destructor FUN_00d5c340), derived from Object016b9108. Its fields
 * are traced where the destructor tears them down: counted references at
 * +0x50, +0x70 and +0xb8 to +0xc8, names at +0x60, +0x78 and +0x170 and an
 * array of references at +0xa0. */
class Object016ba7f8 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016ba7f8();

  private:
    u8 unknown24[0x4];

  public:
    /* +0x28: the node that holds the object (FUN_00b4b3d0 reads its name and
     * bit 0 of its +0x24) */
    Object016b85e0 *node;

  private:
    u8 unknown30[0x20];
    Ref00503fb0<Object016b9108> held50; /* +0x50 */
    u8 unknown58[0x8];
    Name name60; /* +0x60 */
    u8 unknown64[0xc];
    Ref00503fb0<Object016b9108> held70; /* +0x70 */
    Name name78;                        /* +0x78 */
    u8 unknown7c[0x4];

  public:
    /* +0x80: cleared by the derived class's slot 8 once it has handed the
     * object on (FUN_00b4b950) */
    int unknown80;

    u8 unknown84[0x4];
    /* +0x88 to +0x98: two levels, each stepped toward its target by
     * FUN_00b4b3d0 (Object016b64f8's slot 9) */
    float target88; /* +0x88 */
    float level8c;  /* +0x8c */
    u8 unknown90[0x4];
    float target94; /* +0x94 */
    float level98;  /* +0x98 */

  private:
    u8 unknown9c[0x4];

  public:
    /* +0xa0: named values (FUN_00b4b9b0) */
    Array05943280<Ref00503fb0<ElementA0016ba7f8>> arrayA0;

  private:
    Ref00503fb0<Object016b9108> heldB8; /* +0xb8 */
    Ref00503fb0<Object016b9108> heldC0; /* +0xc0 */
    Ref00503fb0<Object016b9108> heldC8; /* +0xc8 */

  public:
    int unknownD0; /* +0xd0: set with the state at +0x19c by FUN_00b4b9b0 */

  private:
    u8 unknownD4[0x9c];
    Name name170; /* +0x170 */
};

static_assert(offsetof(Object016ba7f8, node) == 0x28 &&
                  offsetof(Object016ba7f8, target88) == 0x88 &&
                  offsetof(Object016ba7f8, level98) == 0x98 &&
                  offsetof(Object016ba7f8, arrayA0) == 0xa0,
              "Object016ba7f8");

#endif
