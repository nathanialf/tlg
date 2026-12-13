/* src/include/tlg_game_object016b62b0.h: the class whose vtable is at
 * 0x16b62b0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B62B0_H
#define TLG_GAME_OBJECT016B62B0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016aed28.h"

/* the component type the destructor hands its components of to the world
 * (`mov r12, [0x5833be8]`) */
extern Type00503fb0 *D_5833be8; /* derived name */

/* given the world and each such component by the destructor; not traced */
void FUN_01370460(World05938c40 *world, Component00503fb0 *component); /* derived name */

/* derived names: the class whose vtable is at 0x16b62b0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00b49f80 and
 * its destructor FUN_00b4a0f0), derived from Object016aed28 (the destructor
 * ends in that class's). 0x5a0 bytes (`mov edi, 0x5a0` before operator new
 * in the creator). Its fields are traced where the destructor tears them
 * down. The destructor is the class's key function (leaf_00b4a0f0.cpp), so
 * that unit emits the vtable and the destructors. */
class Object016b62b0 : public Object016aed28 /* derived name */
{
  public:
    /* inlined into the creator FUN_00b49f80 after the base's 0x83dcb0: the
     * reference and the three Names empty (0xb4a0a2, 0xb4a0ab) */
    Object016b62b0(const Name &name) : Object016aed28(name) {}

    virtual ~Object016b62b0();

    /* slot 8, FUN_00b4a390 (its pointer at 0x16b6300; leaf_00b4a390.cpp):
     * the base's slot 8, then the base's "Tag" and "Filter" names set and
     * of its "Flags" bit 2 cleared and bit 0 set */
    virtual void slot8(); /* derived name */
    /* slot 9, FUN_00b4a510 (leaf_00b4a510.cpp): each component of the
     * type at 0x5833be8 handed to the world, then slot 47 with 0 */
    virtual void slot9(); /* derived name */

  private:
    Ref00503fb0<Object016b9108> held580; /* +0x580 */
    Name name588;                        /* +0x588: registered "name_weak" */
    Name name58c;                        /* +0x58c: registered "name_middle" */
    Name name590;                        /* +0x590: registered "name_strong" */
    u8 unknown594[0xc];
};

/* derived name: the type of Object016b62b0, registered "GrassInfoVolume"
 * (0x5a0 bytes, parent Volume, FUN_00a31aa0 0xa33199) */
extern Type00503fb0 *D_5833b88;

#endif
