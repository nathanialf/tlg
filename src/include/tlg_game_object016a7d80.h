/* src/include/tlg_game_object016a7d80.h: the class whose vtable is at
 * 0x16a7d80 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7D80_H
#define TLG_GAME_OBJECT016A7D80_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7d48.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16a7d80
 * (config/vtables.derived.base.txt, stored by FUN_002a8c50 FUN_002a8e10
 * FUN_002a8eb0), derived from Object016b9108. 0x58 bytes (`mov edi,
 * 0x58` before operator new in the creator). Its own fields are traced
 * where its creator FUN_002a8c50 sets them and its destructor FUN_002a8e10
 * tears them down. It is a group of values: its two arrays are the typed
 * layer's (tlg_game_array01343a80.h) over Object016a7d48, whose append is
 * FUN_002bb680 (called on them at 0x2a9168 and 0x2a9288). The class
 * tlg_game_owner002d9ae0.h has for the same type, Group002c5420, is not
 * merged with it: the owner's add() (0x2d9ae0) takes a group's slot and
 * holds its own append in line. The destructor is the class's key function
 * (leaf_002a8e10.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016a7d80 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the two arrays, each
     * cleared (`vmovdqu [r15+0x28], xmm0`, `vmovdqu [r15+0x40], xmm0`) with its
     * owner index from the thread's heap and its state, then the body's `mov
     * dword [r15+0x24], 0` */
    Object016a7d80(const Name &name) : Object016b9108(name)
    {
        sampleParameter = 0;
    }

    virtual ~Object016a7d80();

    /* the group set up for a sample (leaf_002a8f50.cpp) */
    inline void initSample(unsigned parameter, unsigned count28,
                           unsigned count40); /* derived name */

    /* +0x24: derived name: the first number of the script's
     * "Ai2VolumeInitGridVolumeSample" (`mov [r12+0x24], r14d` at 0x2a90df),
     * zero from the constructor; its use is not traced */
    unsigned sampleParameter;
    RefArray0134f620<Object016a7d48> values28; /* +0x28 */
    RefArray0134f620<Object016a7d48> values40; /* +0x40 */
};

#endif
