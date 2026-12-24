/* src/include/tlg_game_object016b1bf0.h: the holder of the physics'
 * component lists, at +0x58 of the game's record (tlg_game_object016a7650.h)
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1BF0_H
#define TLG_GAME_OBJECT016B1BF0_H

#include "tlg_game_node.h"
#include "tlg_game_object00b45590.h"
#include "tlg_game_object00b46660.h"
#include "tlg_game_object00b46c90.h"
#include "tlg_game_object00b49750.h"
#include "tlg_game_object016b19c8.h"
#include "tlg_game_object016b1aa0.h"
#include "tlg_game_object016b1ac8.h"
#include "tlg_game_object016b6138.h"
#include "tlg_game_object016b6260.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_task00ce9460.h"

/* derived names: the class whose vtable is at 0x16b1bf0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_001bd010
 * and its destructor FUN_00a08d00), with no base whose destructor does
 * anything. Its fields are traced where the destructor tears them down:
 * eleven counted references from +0x10 to +0x60. */
class Object016b1bf0 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016b1bf0();

    Ref00503fb0<Object016b19c8> held10; /* +0x10: the attached components */
    Ref00503fb0<Object016b1aa0> held18; /* +0x18: made at 0x1d6249 (vtable 0x16b1ab0) */
    Ref00503fb0<Object016b6138> held20; /* +0x20: the floating bodies (0xa0b321) */
    Ref00503fb0<Object00b46660> held28; /* +0x28: the wind probes (0xa0c20b) */
    Ref00503fb0<Object016b1ac8> held30; /* +0x30: the timed force fields (0xa0ce38) */
    Ref00503fb0<Object00b45590> held38; /* +0x38: the components pushed after the step */
    Ref00503fb0<Object016b6260> held40; /* +0x40: made at 0x1d694e (FUN_00b48d30) */
    Ref00503fb0<Object00b46c90> held48; /* +0x48 */
    Ref00503fb0<Object00b49750> held50; /* +0x50 */
    /* +0x58: the messages to the physics (0xa09307); the member itself is handed to FUN_00c633b0
     * (0x1d6d3e), whose parameter is the exchanged reference */
    AtomicRef0045c470<Object016bdb18> held58;
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
};

/* derived name: the physics' queue linked under the eleven names its
 * messages are handled by (func_00a104a0.cpp). The base holds it in line in
 * the game's start alone (0x1d6d16 to 0x1d6d8f): that it is a function is
 * read from the table, which is that file's own, and from the empty name's
 * place in the frame, [rbp - 0x1040], which the start's other functions
 * share */
void linkPhysicsMessages(Object016b1bf0 *physics);

/* derived name: the queue's callback at +0x20 (leaf_00a108d0.cpp) */
void FUN_00a108d0(Pass00ce9460 *event);

/* derived name: the queue's function at +0x28 (0x1d6d7d); not written */
void FUN_00a10a30(Pass00ce9460 *event);

#endif
