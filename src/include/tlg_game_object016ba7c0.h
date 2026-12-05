/* src/include/tlg_game_object016ba7c0.h: the class whose vtable is at
 * 0x16ba7c0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BA7C0_H
#define TLG_GAME_OBJECT016BA7C0_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object Object016ba7c0 holds at +0x38: an object of the
 * root class with a buffer at +0x28 (tlg_game_buffer00d650e0.h), reset by
 * FUN_00d56ed0 before the reference is dropped. Its class is not traced. */
struct Source00d56ed0 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Buffer00d650e0 buffer28; /* +0x28 */
};

/* derived names: what Object016ba7c0 points to at +0x48: an int at +0x8 that
 * FUN_00d56ed0 sets to 1 before it lets go of it. Not traced further. */
struct Signal00d56ed0 { /* derived name */
    u8 unknown0[0x8];
    int done8; /* +0x8 */
};

/* derived names: the class whose vtable is at 0x16ba7c0
 * (config/vtables.derived.base.txt; its constructor FUN_00d56c70,
 * leaf_00d56d80.cpp), derived from Object016b9108, Base016d2068
 * (tlg_game_base016cbbf8.h) its second base at +0x28: a counted reference at
 * +0x38 that FUN_00d56ed0 empties by an exchange, a name at +0x40 and a
 * pointer at +0x48, released after its destructor's body has called
 * FUN_00d56ed0 on the object. FUN_00d57040, slot 1, is the deleting
 * destructor. 0x50 bytes (`mov edi, 0x50` in its creator FUN_00d56b10); the
 * type registration names +0x38 "SoundBuffer" and +0x40 "streamResource".
 * It is kept in the list at +0xc0 of the holder at +0x100 of 0x5938c40
 * (FUN_00d62e30, leaf_00d62e30.cpp). */
class Object016ba7c0 : public Object016b9108, public Base016d2068 /* derived name */
{
  public:
    Object016ba7c0(const Name &name);
    virtual ~Object016ba7c0();

    AtomicRef0045c470<Source00d56ed0> held38; /* +0x38 */
    Name name40;                              /* +0x40 */
    Signal00d56ed0 *signal48;                 /* +0x48 */
};

#endif
