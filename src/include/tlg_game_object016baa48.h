/* src/include/tlg_game_object016baa48.h: the buffer object whose vtable is
 * at 0x16baa48, the registered "StreamBuffer" (game region;
 * docs/TARGETS.md). Field names are the registration's; every other name
 * here is derived. */
#ifndef TLG_GAME_OBJECT016BAA48_H
#define TLG_GAME_OBJECT016BAA48_H

#include "tlg_types.h"
#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_filedata00d44b30.h"
#include "tlg_game_object00d30550.h"
#include "tlg_game_object016b7108.h"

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
    /* inlined in the creator FUN_00d64f10: the base's list insertion, the
     * vptr, the type, stride and number zero, then the data (its header
     * 'CDAT' at +0x64, its block zeroed: 0xd65094 to 0xd650a2), its
     * pointer at +0x78 with the byte at +0x80 and the format in one xmm
     * store (0xd650a9) */
    Object016baa48(const Name &name)
        : Object016ba268(name), type(0), stride(0), num(0), unknown80(0), dataFormat(0)
    {
    }

    virtual ~Object016baa48();

    /* kinds 1 and 2 keep their data in the buffer of their own and are
     * held in the array at 0x59497d0 (FUN_00d662a0, FUN_00d65170: `dec eax;
     * cmp eax, 1; ja` at 0xd65197) */
    bool isDynamic() const /* derived name */
    {
        return type == 1 || type == 2;
    }

    /* the data: the memory of the object's buffer (Object016b7108) for a
     * kind other than 1 and 2, else the buffer of its own */
    const void *data() const /* derived name */
    {
        if (unknown38 && type != 1 && type != 2)
            return object()->memory();
        return buffer.block;
    }

    /* the object made for it at +0x38 (FUN_00b8a230, FUN_00b8a310) */
    Object016b7108 *object() const /* derived name */
    {
        return static_cast<Object016b7108 *>(getObject());
    }

    /* the next `n` elements, taken from the buffer of its own */
    char *take(unsigned n) /* derived name */
    {
        char *result = static_cast<char *>(buffer.block) + num * stride;
        num += n;
        return result;
    }

    int type;        /* +0x40 */
    unsigned stride; /* +0x44 */
    unsigned num;    /* +0x48 */
    u32 unknown4c;   /* +0x4c */
    /* +0x50: the registered data: the header's flags (+0x68) get bit 30
     * from FUN_00b8a230; the pointer at +0x78 is tested with the data by
     * FUN_00d24510 */
    FileData00d44b30 buffer;
    /* +0x80: bit 0 set by FUN_00d85980 (a byte `or`, the store narrowed);
     * the creator clears the whole word (the xmm store at 0xd650a9) */
    u32 unknown80;
    int dataFormat; /* +0x84 */
};

static_assert(sizeof(Object016baa48) == 0x88 && __builtin_offsetof(Object016baa48, type) == 0x40 &&
                  __builtin_offsetof(Object016baa48, num) == 0x48 &&
                  __builtin_offsetof(Object016baa48, buffer) == 0x50 &&
                  __builtin_offsetof(Object016baa48, dataFormat) == 0x84,
              "Object016baa48: the registered StreamBuffer");

/* derived name: the data set from count elements of stride bytes
 * (leaf_00d662a0.cpp); 1 is returned (`mov eax, 1` at 0xd66511, tested by
 * the caller at 0xcc660a) */
int FUN_00d662a0(Object016baa48 *self, int kind, unsigned count, unsigned stride, const void *data,
                 int unknown5, int unknown6, int unknown7); /* derived name */
/* derived name: the buffer taken out of the array at 0x59497d0 where it
 * was held (kinds 1 and 2, bit 6 of the data's flags clear: the same tests
 * as FUN_00d662a0's append, under the lock at 0x59497e4 from 0xd651b5);
 * FUN_00d662a0 calls it first (not written) */
void FUN_00d65170(Object016baa48 *self); /* derived name */
/* derived name: room for `n` more elements (leaf_00d66530.cpp) */
char *FUN_00d66530(Object016baa48 *self, unsigned n); /* derived name */

extern Type00503fb0 *D_5949608;

#endif
