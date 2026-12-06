/* src/include/tlg_game_object016baa48.h: the buffer object whose vtable is
 * at 0x16baa48 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BAA48_H
#define TLG_GAME_OBJECT016BAA48_H

#include "tlg_types.h"
#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_object00d30550.h"

/* derived name: the object at +0x38 of a buffer object that keeps its data
 * elsewhere: the holder at +0x20, whose buffer at +0x30 holds the data
 * (FUN_00d85530) */
struct Holder00d85530 { /* derived name */
    u8 unknown0[0x30];
    Buffer00d650e0 buffer; /* +0x30 */
};

struct Source00d85530 { /* derived name */
    u8 unknown0[0x20];
    Holder00d85530 *holder; /* +0x20 */
};

/* derived names: a buffer object made by FUN_00d64f10: the kind at +0x40,
 * the size of one element at +0x44 and their count at +0x48 (set by
 * FUN_00d662a0), and the buffer of its own at +0x50. Kinds 1 and 2, or no
 * object at +0x38, keep the data in the buffer of its own. */
class Object016baa48 : public Object016ba268 /* derived name */
{
  public:
    virtual ~Object016baa48();

    const Buffer00d650e0 &data() const /* derived name */
    {
        if (unknown38 && kind != 1 && kind != 2)
            return static_cast<Source00d85530 *>(unknown38)->holder->buffer;
        return buffer;
    }

    int kind;              /* +0x40 */
    unsigned stride;       /* +0x44 */
    unsigned count;        /* +0x48 */
    u32 unknown4c;         /* +0x4c */
    Buffer00d650e0 buffer; /* +0x50 */
    u8 unknown68[0x18];
    u8 unknown80; /* +0x80: bit 0 set by FUN_00d85980 */
};

/* derived name: the data set from count elements of stride bytes */
void FUN_00d662a0(Object016baa48 *self, int kind, unsigned count, unsigned stride, const void *data,
                  int unknown5, int unknown6, int unknown7); /* derived name */

#endif
