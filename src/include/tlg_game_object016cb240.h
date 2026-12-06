/* src/include/tlg_game_object016cb240.h: the class whose vtable is at 0x16cb240
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB240_H
#define TLG_GAME_OBJECT016CB240_H

#include "tlg_game_lists0135e0d0.h"
#include "tlg_types.h"

/* derived names: a 0x30-byte record of the objects at +0x260..+0x1490 of
 * Object016abc58 (FUN_005c6060) and of Object016cb240: four words of -1
 * (one 16-byte store at +0x8) between zeros, and two floats each owner
 * gives its own values (5 and 0.2 at most places, 1 and 1 in the first of
 * FUN_0135c800's, 0 and 0 in FUN_0135d010's). Not read here. The words
 * at +0x0, +0x4 and +0x18 are typed float: their zero stores stay dword
 * stores beside the -1 vector in the base, as float neighbours of an int
 * run do (an int neighbour joins the SLP chain and the vector would start
 * at +0x0). */
struct Entry0135de10 /* derived name */
{
    Entry0135de10(float value1c, float value2c)
        : unknown0(0), unknown4(0), unknown18(0), value1c(value1c), unknown20(0), unknown24(0),
          unknown28(0), value2c(value2c)
    {
        ids[0] = -1;
        ids[1] = -1;
        ids[2] = -1;
        ids[3] = -1;
    }

    float unknown0;  /* +0x0 */
    float unknown4;  /* +0x4 */
    int ids[4];      /* +0x8: -1 each */
    float unknown18; /* +0x18 */
    float value1c;   /* +0x1c */
    int unknown20;   /* +0x20 */
    int unknown24;   /* +0x24 */
    int unknown28;   /* +0x28 */
    float value2c;   /* +0x2c */
};

/* derived names: the record with a weight before it (0x38 bytes): the
 * weight made zero, then set by the owner's constructor body (1 in
 * Object016cb240's, stored after its lists) */
struct WeightedEntry0135de10 /* derived name */
{
    WeightedEntry0135de10(float value1c, float value2c) : weight(0), entry(value1c, value2c) {}

    /* with its weight given at once (Object016cb260's three, weight 1,
     * stored before its first member's constructor is called: 0x5c60c4) */
    WeightedEntry0135de10(float weight, float value1c, float value2c)
        : weight(weight), entry(value1c, value2c)
    {
    }

    float weight; /* +0x0 */
    u8 unknown4[0x4];
    Entry0135de10 entry; /* +0x8 */
};

/* derived names: the class whose vtable is at 0x16cb240
 * (config/vtables.derived.base.txt, stored by FUN_0135de10 and its
 * destructor FUN_0135c520), whose only virtual is the destructor (the
 * vtable holds two slots), 0x150 bytes (the member at +0x1490 of
 * Object016abc58, FUN_005c6060, before its fields at +0x15e0). A weighted
 * record at +0x8 and two sets of five lists of owned items at +0x60
 * and +0xd8, cleared by the destructor's body; +0x40..+0x5f are not stored
 * by the constructor and not traced. The destructor is the class's key
 * function (leaf_0135c520.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016cb240 /* derived name */
{
  public:
    Object016cb240(); /* FUN_0135de10 */
    virtual ~Object016cb240();

  private:
    WeightedEntry0135de10 entry8; /* +0x8 */
    u8 unknown40[0x20];
    Lists0135e0d0 lists60; /* +0x60 */
    Lists0135e0d0 listsD8; /* +0xd8 */
};

#endif
