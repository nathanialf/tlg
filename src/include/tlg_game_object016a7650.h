/* src/include/tlg_game_object016a7650.h: the class whose vtable is at
 * 0x16a7650, the game's record the pointer at 0x57c9390 holds (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7650_H
#define TLG_GAME_OBJECT016A7650_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16a7650
 * (config/vtables.derived.base.txt, stored by its creator FUN_00203010,
 * which allocates 0x1a0 bytes, clears them and keeps the object at
 * 0x57c9390, and by its destructor FUN_001bbc30, which clears that pointer
 * first). Not a counted object (slot 2 is FUN_001bd010, not a release).
 * The destructor releases the 39 counted references from +0x8 to +0x138,
 * last first. The other files read the same object through partial views
 * (Object057c9390, Game057c9390, Record057c9390, World057c9390), not yet
 * merged into this class. The destructor is the class's key function
 * (leaf_001bbc30.cpp), so that unit emits the vtable and the destructors. */
class Object016a7650 /* derived name */
{
  public:
    /* the references empty, the four speeds 0, 0, 1 and 1, the word at
     * +0x150 -1 and the rest 0 (FUN_00203010) */
    Object016a7650()
        : unknown150(-1), unknown154(0), unknown158(0), unknown15c(0), unknown160(0), unknown164(0),
          unknown168(0), unknown16c(0), unknown170(0), unknown174(0), unknown178(0), unknown17c(0),
          unknown180(0), unknown184(0), unknown188(0), unknown18c(0), unknown190(0), unknown194(0),
          unknown198(0), unknown19c(0)
    {
        speeds[0] = 0.0f;
        speeds[1] = 0.0f;
        speeds[2] = 1.0f;
        speeds[3] = 1.0f;
    }

    virtual ~Object016a7650();

  private:
    Ref00503fb0<Object016b9108> held8;   /* +0x8 */
    Ref00503fb0<Object016b9108> held10;  /* +0x10 */
    Ref00503fb0<Object016b9108> held18;  /* +0x18 */
    Ref00503fb0<Object016b9108> held20;  /* +0x20 */
    Ref00503fb0<Object016b9108> held28;  /* +0x28 */
    Ref00503fb0<Object016b9108> held30;  /* +0x30 */
    Ref00503fb0<Object016b9108> held38;  /* +0x38 */
    Ref00503fb0<Object016b9108> held40;  /* +0x40 */
    Ref00503fb0<Object016b9108> held48;  /* +0x48 */
    Ref00503fb0<Object016b9108> held50;  /* +0x50 */
    Ref00503fb0<Object016b9108> held58;  /* +0x58 */
    Ref00503fb0<Object016b9108> held60;  /* +0x60 */
    Ref00503fb0<Object016b9108> held68;  /* +0x68 */
    Ref00503fb0<Object016b9108> held70;  /* +0x70 */
    Ref00503fb0<Object016b9108> held78;  /* +0x78 */
    Ref00503fb0<Object016b9108> held80;  /* +0x80 */
    Ref00503fb0<Object016b9108> held88;  /* +0x88 */
    Ref00503fb0<Object016b9108> held90;  /* +0x90 */
    Ref00503fb0<Object016b9108> held98;  /* +0x98 */
    Ref00503fb0<Object016b9108> helda0;  /* +0xa0 */
    Ref00503fb0<Object016b9108> helda8;  /* +0xa8 */
    Ref00503fb0<Object016b9108> heldb0;  /* +0xb0 */
    Ref00503fb0<Object016b9108> heldb8;  /* +0xb8 */
    Ref00503fb0<Object016b9108> heldc0;  /* +0xc0 */
    Ref00503fb0<Object016b9108> heldc8;  /* +0xc8 */
    Ref00503fb0<Object016b9108> heldd0;  /* +0xd0 */
    Ref00503fb0<Object016b9108> heldd8;  /* +0xd8 */
    Ref00503fb0<Object016b9108> helde0;  /* +0xe0 */
    Ref00503fb0<Object016b9108> helde8;  /* +0xe8 */
    Ref00503fb0<Object016b9108> heldf0;  /* +0xf0 */
    Ref00503fb0<Object016b9108> heldf8;  /* +0xf8 */
    Ref00503fb0<Object016b9108> held100; /* +0x100 */
    Ref00503fb0<Object016b9108> held108; /* +0x108 */
    Ref00503fb0<Object016b9108> held110; /* +0x110 */
    Ref00503fb0<Object016b9108> held118; /* +0x118 */
    Ref00503fb0<Object016b9108> held120; /* +0x120 */
    Ref00503fb0<Object016b9108> held128; /* +0x128 */
    Ref00503fb0<Object016b9108> held130; /* +0x130 */
    Ref00503fb0<Object016b9108> held138; /* +0x138 */
    float speeds[4];                     /* +0x140: the four speeds (Game057c9390) */
    int unknown150;
    int unknown154;
    int unknown158;
    int unknown15c;
    int unknown160;
    int unknown164;
    int unknown168;
    int unknown16c;
    int unknown170;
    int unknown174;
    int unknown178;
    int unknown17c;
    int unknown180;
    int unknown184;
    int unknown188;
    int unknown18c;
    int unknown190;
    int unknown194;
    int unknown198;
    int unknown19c;
};

#endif
