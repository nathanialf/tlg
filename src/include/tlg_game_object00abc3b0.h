/* src/include/tlg_game_object00abc3b0.h: the object of 0xb0 bytes kept at
 * +0x378 of Object016a9a38 (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT00ABC3B0_H
#define TLG_GAME_OBJECT00ABC3B0_H

#include "tlg_types.h"
#include "tlg_game_node.h"

class Object016a9a38;
struct SlotKind00abc3b0; /* leaf_00abcc10.cpp */

/* derived names: a 0x28-byte member of Object00abc3b0, twice: an index (-1
 * when empty), what it runs (its kind), a counted reference another thread
 * may replace, a time, an int, a flag and its state (1 while it runs, 2
 * once it may end: FUN_00abcc10); reset() empties it, the reference by an
 * exchange after the first fields (0xabc41c to 0xabc4da). */
struct Slot00abc3b0 /* derived name */
{
    void reset() /* derived name */
    {
        index = -1;
        kind = 0;
        time18 = 0;
        held10.clear();
        unknown1c = 0;
        unknown20 = 0;
        state24 = 0;
    }

    int index;                                /* +0x0: -1 when empty (derived name) */
    const SlotKind00abc3b0 *kind;             /* +0x8 (derived name) */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    float time18;                             /* +0x18: a float (`vmovss` at 0xabcdae) */
    int unknown1c;
    bool unknown20; /* +0x20: set once the kind's start test fails */
    int state24;    /* +0x24 (derived name) */
};

/* derived names: an object of 0xb0 bytes Object016a9a38's constructor
 * makes (`mov edi, 0xb0` before operator new, kept at +0x378 of the
 * owner) with no vtable: the owner at +0x0, counted references empty, the
 * two slots empty and the word at +0xa0 with the reference after it
 * cleared (one 16-byte store, 0xabc403). Its destructor is in line where
 * the owner's destructor deletes it (0x42e7d6 to 0x42eb66: the references
 * at +0xa8, +0x88, +0x60, +0x40, +0x30, +0x20 and +0x10 released, then
 * operator delete). Not traced further. */
class Object00abc3b0 /* derived name */
{
  public:
    Object00abc3b0(Object016a9a38 *owner);

  private:
    Object016a9a38 *owner; /* +0x0 */
    u8 unknown8[0x8];
    Ref00503fb0<Object016b9108> reference10; /* +0x10 */
    u8 unknown18[0x8];
    Ref00503fb0<Object016b9108> reference20; /* +0x20 */
    u8 unknown28[0x8];
    Ref00503fb0<Object016b9108> reference30; /* +0x30 */
    u8 unknown38[0x8];
    Ref00503fb0<Object016b9108> reference40; /* +0x40 */
    int unknown48;
    u8 unknown4c[0x4];
    Slot00abc3b0 slot50;                     /* +0x50 */
    Slot00abc3b0 slot78;                     /* +0x78 */
    u64 unknownA0;                           /* +0xa0 */
    Ref00503fb0<Object016b9108> referenceA8; /* +0xa8 */
};

#endif
