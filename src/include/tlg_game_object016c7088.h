/* src/include/tlg_game_object016c7088.h: the command that asks the physics
 * for the components a box touches (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT016C7088_H
#define TLG_GAME_OBJECT016C7088_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_boxquery013398d0.h"
#include "tlg_game_object01388080.h"

/* derived names: the class whose vtable is at 0x16c7088 (config/vtables.base.txt; its vptr 0x16c7098
 * stored at 0x20812e by FUN_00207e70, and by FUN_0073ea20), a command of kind 15 of the queue, 0x40
 * bytes (the header's one store, 0x208129): the box, the search's mask and the array the components
 * found go to */
class Object016c7088 : public Object016c7068 /* derived name */
{
  public:
    /* the box by value: it is read ahead of the mask (0x2080a9 and 0x2080b1 in FUN_00207e70, 0x740ff5
     * and 0x740ffd in FUN_0073ea20) */
    Object016c7088(Box013398d0 box_, int mask_, Array01343a80<Ref00503fb0<Object01343880>> *found_)
        : Object016c7068(CommandHeader01388080(15, sizeof(Object016c7088))), box(box_),
          unknown30(0), mask(mask_), found(found_)
    {
    }

    Box013398d0 box;                                   /* +0x10 */
    int unknown30;                                     /* +0x30 */
    int mask;                                          /* +0x34 */
    Array01343a80<Ref00503fb0<Object01343880>> *found; /* +0x38 */
};

#endif
