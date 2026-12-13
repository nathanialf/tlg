/* src/include/tlg_game_object016aab80.h: the class whose vtable is at
 * 0x16aab80 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AAB80_H
#define TLG_GAME_OBJECT016AAB80_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16aab80
 * (config/vtables.derived.base.txt, stored by its creator FUN_00503960, where
 * its constructor is inlined after Object01343880's, and by its destructor
 * FUN_00503ce0), derived from Object01343880. 0x90 bytes (`mov edi, 0x90`
 * before operator new in the creator). Its fields are traced where the
 * creator sets them and the destructor tears them down. The destructor is
 * the class's key function (leaf_00503ce0.cpp), so that unit emits the
 * vtable and the destructors. */
class Object016aab80 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the 32 bytes
     * from +0x38 cleared, 0 at +0x58 and +0x60, the array at +0x68 (its
     * owner index from the thread's heap, its lock free), null at +0x80 and 0
     * at +0x88 */
    Object016aab80(const Name &name)
        : Object01343880(name), registered38(0), unknown3c(0), unknown44(), unknown88(0)
    {
    }

    virtual ~Object016aab80();

  private:
    /* called first by the destructor with the object (0x503cf7); not traced */
    void FUN_00505df0(); /* derived name */

    u8 unknown34[0x4];
    /* +0x38: 0 from the constructor; set while the object is in the list at
     * +0xb0 of the game record's member at +0xc8 (FUN_00505df0 takes it out
     * under that member's lock and clears it: `cmp dword [r13+0x38], 0` at
     * 0x505f32, `mov dword [r13+0x38], 0` at 0x506266). derived name */
    int registered38;
    int unknown3c;    /* +0x3c: 0 from the constructor; not traced */
    Name name40;      /* +0x40 */
    u32 unknown44[2]; /* +0x44: 0 from the constructor; not traced */
    Name name4c;      /* +0x4c */
    Name name50;      /* +0x50 */
    Name name54;      /* +0x54 */
    Name name58;      /* +0x58 */
    u8 unknown5c[0x4];
    Ref00503fb0<Object016b9108> held60;                /* +0x60 */
    Array01343a80<Ref00503fb0<Object016b9108>> refs68; /* +0x68: empty from the constructor */
    /* +0x80: an object of links (FUN_00505df0: unlinkAll, then emptied by
     * compare-and-swap at 0x505eb7) */
    AtomicRef0045c470<Object016bdb18> held80;
    int unknown88; /* +0x88: 0 from the constructor */
    u8 unknown8c[0x4];
};

#endif
