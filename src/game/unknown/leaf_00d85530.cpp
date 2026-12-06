/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_object016baa48.h"

/* derived names: an element of 0x80 bytes of the buffers packed here, and
 * the 16 bytes kept of it */
struct Element00d85530 { /* derived name */
    u8 unknown0[0x5c];
    u32 unknown5c; /* +0x5c */
    u8 unknown60[0x10];
    u64 unknown70; /* +0x70 */
    u32 unknown78; /* +0x78 */
    u32 unknown7c; /* +0x7c */
};

struct Packed00d85530 { /* derived name */
    u64 unknown0;       /* +0x0 */
    u32 unknown8;       /* +0x8 */
    u32 unknownc;       /* +0xc */
};

/* derived name: the owner of the buffers, an array at +0x38 */
struct Owner00d85530 { /* derived name */
    u8 unknown0[0x38];
    Array05943280<Object016baa48 *> buffers; /* +0x38 */
};

class Object016bad08; /* derived name: the class whose vtable is at 0x16bad08 */

/* derived name: slot 1 of the vtable at 0x16bad08 (0x16bad10): every buffer
 * of the owner whose elements are 0x80 bytes is made again from the 16
 * bytes kept of each (the 64-bit word at +0x70 and the words at +0x5c and
 * +0x7c), through one block as large as the largest of them */
void FUN_00d85530(Object016bad08 *self, Owner00d85530 *owner) /* derived name */
{
    unsigned largest = 0;
    for (unsigned i = 0; i < owner->buffers.size(); ++i) {
        const Object016baa48 *buffer = owner->buffers.at(i);
        if (buffer->stride == sizeof(Element00d85530) && largest < buffer->count)
            largest = buffer->count;
    }
    if (!largest)
        return;
    Packed00d85530 *packed = new Packed00d85530[largest];
    for (unsigned i = 0; i < owner->buffers.size(); ++i) {
        Object016baa48 *buffer = owner->buffers.at(i);
        if (buffer->stride != sizeof(Element00d85530))
            continue;
        unsigned count = buffer->count;
        const Element00d85530 *elements =
            static_cast<const Element00d85530 *>(buffer->data().block);
        for (unsigned j = 0; j < count; ++j) {
            const Packed00d85530 entry = {elements[j].unknown70, elements[j].unknown5c,
                                          elements[j].unknown7c};
            packed[j] = entry;
        }
        FUN_00d662a0(buffer, 0, count, sizeof(Packed00d85530), packed, 0, 0, 0);
    }
    delete[] packed;
}
