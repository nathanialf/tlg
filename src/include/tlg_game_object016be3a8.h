/* src/include/tlg_game_object016be3a8.h: the class whose vtable is at
 * 0x16be3a8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BE3A8_H
#define TLG_GAME_OBJECT016BE3A8_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d6eeb0.h"

/* derived names: the class whose vtable is at 0x16be3a8
 * (config/vtables.derived.base.txt; made by FUN_00e97eb0, 0xa8 bytes), an
 * image over Object00d6eeb0 whose levels are the levels of the images in
 * its array of layers at +0x90, one after another (FUN_00e981c0, slot 7).
 * Its destructors FUN_00e980d0 and FUN_00e98140 (slots 0 and 1) clear the
 * first word of each level, last first, then the array goes and the base's
 * destructor runs in line (FUN_00d6e9b0, then FUN_00d30550). */
class Object016be3a8 : public Object00d6eeb0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e97eb0 (TextureArray, regs 0x5a8dba0:
     * 0xa8 bytes, parent Texture): the base's fields, the vptr, the layers
     * empty with their owner index and their lock (0xe98082, 0xe98089),
     * then +0x4c four and bit 0 of the flags (0xe98093, 0xe9809a) */
    Object016be3a8(const Name &name) : Object00d6eeb0(name)
    {
        unknown4c = 4;
        flags |= 1;
    }

    virtual ~Object016be3a8();

    /* slot 7: the levels made again from the layers when the object is
     * marked (bit 0 of +0x20) */
    void FUN_00e981c0(); /* derived name */

    Array01343a80<Ref00503fb0<Object00d6eeb0>> layers; /* +0x90 */
};

extern Type00503fb0 *D_5a8dba0;

#endif
