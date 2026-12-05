/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stddef.h>

#include "tlg_game_scriptcode.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a block read of the script loader (its message "%s: %s in
 * precompiled chunk", as Lua's lundump.c): FUN_013bd670 reads the block, and
 * when the int at +0x34 is set (the chunk's byte order differs) each element
 * of the size (1, 2, 4 or 8: the jump table 0x1559d28 over 1 to 8) has its
 * bytes reversed; any other size pushes "bad size" with FUN_00d96630 (as
 * luaO_pushfstring, with the state at +0x0 and the chunk's name at +0x70 of
 * the stream) and gives 0. Returns 0 when the read fails, else 1. The
 * stream's and the reader's other fields are not traced. */
struct State00d97940; /* derived name */

struct Stream00d97940 {   /* derived name */
    State00d97940 *state; /* +0x0 */
    u8 unknown8[0x68];
    const char *name; /* +0x70 */
};

void FUN_00d96630(State00d97940 *state, const char *format, ...); /* derived name */

/* derived names: the reader's source of blocks, called with the value at
 * +0x8 and its data at +0x18: the next block and its size, null or empty
 * at the end */
typedef const u8 *(*ReadFunction00d97940)(void *owner, void *data, size_t *size);

struct Reader00d97940 {        /* derived name */
    Stream00d97940 *stream;    /* +0x0 */
    HksState00dd1740 *owner;   /* +0x8: the script state, whose heap gives the buffer */
    ReadFunction00d97940 read; /* +0x10 */
    void *data;                /* +0x18 */
    size_t available;          /* +0x20: the bytes left of the block */
    const u8 *cursor;          /* +0x28 */
    int ended;                 /* +0x30: 1 once the source has no more */
    int swap;                  /* +0x34 */
    u32 sizeSize;              /* +0x38: the chunk's size_t width */
    u8 unknown3c[0x4];
    char *buffer;      /* +0x40: a string's characters, from the state's heap */
    size_t bufferSize; /* +0x48 */
    size_t total;      /* +0x50: the bytes read */

    /* derived name: the next block of the source taken, false at its end */
    bool fill()
    {
        size_t size;
        const u8 *block = read(owner, data, &size);
        if (!block || !size) {
            ended = 1;
            return false;
        }
        available = size;
        cursor = block;
        return ended != 1;
    }
};

/* derived name: `bytes` bytes of the chunk copied to `data`, across the
 * source's blocks; "unexpected end" pushed (as FUN_00d97940's message) and
 * 0 when the source ends first, else 1 */
int FUN_013bd670(Reader00d97940 *self, u8 *data, size_t bytes) /* derived name */
{
    if (self->available >= bytes) {
        memcpy(data, self->cursor, bytes);
        self->available -= bytes;
        self->cursor += bytes;
        self->total += bytes;
        return 1;
    }
    while (bytes) {
        if (self->available) {
            size_t count = self->available > bytes ? bytes : self->available;
            memcpy(data, self->cursor, count);
            self->available -= count;
            self->cursor += count;
            self->total += count;
            bytes -= count;
            if (!bytes)
                break;
            data += count;
        }
        if (!self->fill()) {
            FUN_00d96630(self->stream->state, "%s: %s in precompiled chunk", self->stream->name,
                         "unexpected end");
            return 0;
        }
    }
    return 1;
}

int FUN_00d97940(Reader00d97940 *self, u8 *data, size_t bytes, size_t size) /* derived name */
{
    if (!FUN_013bd670(self, data, bytes))
        return 0;
    if (!self->swap)
        return 1;
    switch (size) {
    case 1:
        break;
    case 2:
        for (u8 *p = data; bytes != 0; bytes -= 2, p += 2) {
            u8 t = p[0];
            p[0] = p[1];
            p[1] = t;
        }
        break;
    case 4:
        for (u8 *p = data; bytes != 0; bytes -= 4, p += 4) {
            u8 t = p[0];
            p[0] = p[3];
            p[3] = t;
            t = p[1];
            p[1] = p[2];
            p[2] = t;
        }
        break;
    case 8:
        for (u8 *p = data; bytes != 0; bytes -= 8, p += 8) {
            u8 t = p[0];
            p[0] = p[7];
            p[7] = t;
            t = p[1];
            p[1] = p[6];
            p[6] = t;
            t = p[2];
            p[2] = p[5];
            p[5] = t;
            t = p[3];
            p[3] = p[4];
            p[4] = t;
        }
        break;
    default:
        FUN_00d96630(self->stream->state, "%s: %s in precompiled chunk", self->stream->name,
                     "bad size");
        return 0;
    }
    return 1;
}

/* derived name: Lua's LoadString (lundump.c): a string of the chunk, its
 * size first (the chunk's size_t width; a 4-byte one read as FUN_00d97940
 * reads it, inlined), then its characters (the trailing nul counted in the
 * size) into the reader's buffer, grown to the size and 16 more (the old
 * one given back, tag 12), and made a string of the state; a size of 0 is
 * a null string. 0 when a read fails */
int FUN_00d97a60(Reader00d97940 *self, Name016bb0c0 **string) /* derived name */
{
    size_t size;
    int ok;
    const size_t width = self->sizeSize;
    if (width == 4) {
        u32 size32;
        ok = FUN_00d97940(self, reinterpret_cast<u8 *>(&size32), 4, 4);
        size = size32;
    } else {
        size_t sizeWide;
        ok = FUN_00d97940(self, reinterpret_cast<u8 *>(&sizeWide), width, width);
        size = sizeWide;
    }
    if (size == 0 && ok) {
        *string = 0;
        return 1;
    }
    if (size > self->bufferSize) {
        if (self->buffer)
            externalFree(self->owner, self->buffer, self->bufferSize, 12);
        self->bufferSize = size + 16;
        self->buffer = static_cast<char *>(FUN_013bd790(self->owner, size + 16, 12));
    }
    if (!ok || !FUN_013bd670(self, reinterpret_cast<u8 *>(self->buffer), size))
        return 0;
    *string = FUN_00dd0a60(&self->owner->allocator->names, self->owner, self->buffer, size - 1);
    return 1;
}
