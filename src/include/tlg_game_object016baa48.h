/* src/include/tlg_game_object016baa48.h: the buffer object whose vtable is
 * at 0x16baa48, the registered "StreamBuffer" (game region;
 * docs/TARGETS.md). Field names are the registration's; every other name
 * here is derived. */
#ifndef TLG_GAME_OBJECT016BAA48_H
#define TLG_GAME_OBJECT016BAA48_H

#include "tlg_types.h"
#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_object00d30550.h"

class Object016b7108; /* tlg_game_object016b7108.h */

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

/* derived names: a buffer object made by FUN_00d64f10, registered as
 * "StreamBuffer" (the type at 0x5949608, FUN_00e10cd0 at 0xe235d7: 0x88
 * bytes, parent "RenderResource", which is Object016ba268: its list's head
 * 0x5948898 lies beside that type at 0x5948890): the type at +0x40, the size
 * of one element at +0x44 and their number at +0x48 (set by FUN_00d662a0),
 * the buffer of its own at +0x50 (the registration's "data", its flags at
 * +0x5c its "data_flag") and flags at +0x68. Types 1 and 2, or no object at
 * +0x38, keep the data in the buffer of its own. The
 * game's default slot (+0x20 of the object at +0x38 of 0x5938c40) and the
 * slots and parts of a set (tlg_game_object00b89eb0.h) are of this class:
 * for them the object at +0x38 is the one FUN_00b8a230 makes. */
class Object016baa48 : public Object016ba268 /* derived name */
{
  public:
    virtual ~Object016baa48();

    const Buffer00d650e0 &data() const /* derived name */
    {
        if (unknown38 && type != 1 && type != 2)
            return static_cast<Source00d85530 *>(unknown38)->holder->buffer;
        return buffer;
    }

    /* the object made for it at +0x38 (FUN_00b8a230, FUN_00b8a310) */
    Object016b7108 *object() const /* derived name */
    {
        return static_cast<Object016b7108 *>(unknown38);
    }

    void setObject(Object016b7108 *value) /* derived name */
    {
        unknown38 = value;
    }

    /* the next `n` elements, taken from the buffer of its own */
    char *take(unsigned n) /* derived name */
    {
        char *result = static_cast<char *>(buffer.block) + num * stride;
        num += n;
        return result;
    }

    int type;              /* +0x40 */
    unsigned stride;       /* +0x44 */
    unsigned num;          /* +0x48 */
    u32 unknown4c;         /* +0x4c */
    Buffer00d650e0 buffer; /* +0x50 */
    unsigned flags;        /* +0x68: bit 30 set by FUN_00b8a230 */
    u8 unknown6c[0xc];
    void *unknown78; /* +0x78: tested with the data by FUN_00d24510 */
    u8 unknown80;    /* +0x80: bit 0 set by FUN_00d85980 */
    u8 unknown81[0x3];
    int dataFormat; /* +0x84 */
};

static_assert(sizeof(Object016baa48) == 0x88 && __builtin_offsetof(Object016baa48, type) == 0x40 &&
                  __builtin_offsetof(Object016baa48, num) == 0x48 &&
                  __builtin_offsetof(Object016baa48, buffer) == 0x50 &&
                  __builtin_offsetof(Object016baa48, dataFormat) == 0x84,
              "Object016baa48: the registered StreamBuffer");

/* derived name: the data set from count elements of stride bytes */
void FUN_00d662a0(Object016baa48 *self, int kind, unsigned count, unsigned stride, const void *data,
                  int unknown5, int unknown6, int unknown7); /* derived name */
/* derived name: room for `n` more elements (leaf_00d66530.cpp) */
char *FUN_00d66530(Object016baa48 *self, unsigned n); /* derived name */

#endif
