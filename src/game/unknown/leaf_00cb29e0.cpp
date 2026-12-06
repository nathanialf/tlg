/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016baa48.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived name: the type of the buffer objects (`mov rsi, [0x5949608]`,
 * FUN_00d85980's) */
extern Type00503fb0 *D_5949608;

void FUN_00d665c0(Object016baa48 *element); /* derived name; leaf_00b8a230.cpp */

/* derived name: the count of stream buffers made, each one's name its
 * number (read and raised at 0xcb2a21 and 0xcb2a52) */
static unsigned D_594584c;

/* derived names: a stream buffer of `count` elements of `stride` bytes
 * from `data`, made under the next numbered name: kind 0 for a buffer
 * that is not dynamic, else 1, or 2 for one that is also `kind2`; bits 2
 * and 3 of its buffer's flags from the two flags, bit 0 of +0x80 set, and
 * handed to FUN_00d665c0. Null for no elements. */
// NONMATCHING: 92/101 in a mini with leaf_00cbc5a0.cpp (single-unit the name's index is read back
// from the frame for its release, as FUN_00d51e60's), 420 vs 419 bytes: registers only, the count
// in ebx and the hash and the last argument in r13 where the base has them the other way round
Object016baa48 *FUN_00cb29e0(unsigned count, unsigned stride, const void *data, int flag8,
                             int dynamic, int flag4, int kind2)
{
    Object016baa48 *buffer = 0;
    if (count) {
        Object05945a38 *objects = D_5945a38;
        String01331840 text;
        FUN_01331840(&text, "VertexCluster.create_steambuffer%08x", D_594584c++);
        buffer = static_cast<Object016baa48 *>(objects->object(Name(text), D_5949608));
        FUN_00d662a0(buffer, dynamic ? (kind2 ? 2 : 1) : 0, count, stride, data, 0, 0, 1);
        if (flag4)
            buffer->buffer.flags |= 4;
        if (flag8)
            buffer->buffer.flags |= 8;
        buffer->unknown80 |= 1;
        FUN_00d665c0(buffer);
    }
    return buffer;
}
