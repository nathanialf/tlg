/* src/include/tlg_game_object016b2930.h: the class whose vtable is at
 * 0x16b2930, the base of the classes at 0x16a9ba8 and 0x16a96d0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2930_H
#define TLG_GAME_OBJECT016B2930_H

#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a9990.h"
#include "tlg_game_part00516350.h"

class Controller00471a40; /* derived name: tlg_game_object016a9ba8.h */

/* derived names: the class whose vtable is at 0x16b2930
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a8b610
 * and its destructor FUN_00a8c1d0, neither written), derived from
 * Object016a9990 (its destructor ends `jmp 0x42ca10`). The classes at
 * 0x16a9ba8 and 0x16a96d0 are over it: their constructors call FUN_00a8b610
 * first and their destructors end `jmp 0xa8c1d0`. 0x530 bytes: the class at
 * 0x16a9ba8 is allocated with that size (FUN_004714c0) and adds no field,
 * the one at 0x16a96d0 begins at +0x530; the constructor's last store is at
 * +0x508 (16 bytes). The fields are those the classes over it read; the
 * destructor releases counted references from +0x110 to +0x150, at +0x308,
 * +0x310 and +0x500, names and blocks between, which are not traced. */
class Object016b2930 : public Object016a9990 /* derived name */
{
  public:
    virtual ~Object016b2930(); /* FUN_00a8c1d0, not written */

  protected:
    Owner05943280 *heap; /* +0x110: the thread's heap while a slot runs */
    u8 unknown118[0x8];
    /* +0x120: stopped (FUN_00516350), handed to FUN_00c57220 and emptied
     * by the destructor of the class at 0x16a9ba8 (0x471847) */
    AtomicRef0045c470<Part00516350> held120;
    u8 unknown128[0x88];
    int unknown1b0; /* +0x1b0: slot 24: the first entry of kind 36 to 38 */
    int unknown1b4; /* +0x1b4: slot 24: +0x1b0 was set and is no longer */
    int unknown1b8; /* +0x1b8: slot 24: the first entry of kind 1 */
    u8 unknown1bc[0x14c];
    void *unknown308;               /* +0x308: slot 29 hands it to the record's two calls, set */
    Controller00471a40 *controller; /* +0x310 */
    u8 unknown318[0x134];
    u8 flags44c; /* +0x44c: slot 11 does nothing while bit 0 is set */
    u8 unknown44d[0xe3];
};

#endif
