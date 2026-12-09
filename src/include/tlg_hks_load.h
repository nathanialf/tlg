/* Havok Script's loader of a compiled chunk: the buffered source its
 * values are read from (moved here from leaf_00dce910.cpp, shared with
 * leaf_00dcbbb0.cpp) */
#ifndef TLG_HKS_LOAD_H
#define TLG_HKS_LOAD_H
#include <stddef.h>

#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: a buffered source: the state at +0x0, the callback at
 * +0x8 asked (with the state, the argument at +0x18 and the size at +0x38
 * to fill) for the next buffer, kept at +0x30 with the position at +0x40 */
struct Source00dce910 { /* derived name */
    lua_State *state;
    const char *(*reader)(lua_State *state, void *argument, size_t *size); /* +0x8 */
    u64 unknown10;  /* +0x10, cleared by FUN_00de3540's qword store */
    void *argument; /* +0x18 */
    u64 unknown20;  /* +0x20, cleared by FUN_00de3540 */
    u64 keptCount; /* +0x28, the count of values kept (each in the table at the frame's second slot under its count, FUN_00dcde90) */
    const char *buffer; /* +0x30 */
    size_t size;        /* +0x38 */
    size_t position;    /* +0x40 */
};

/* derived names: an upvalue as it is made, closed: its header's mark bit at
 * +0x0, its own value at +0x10, which the pointer at +0x20 reaches, and the
 * link at +0x28 (tlg_hks.h's HksUpvalue, the fields its makers write: FUN_00df0050, FUN_00dce980) */
struct NewUpvalue00df0050 { /* derived name */
    u8 marked;              /* derived name */
    u8 unknown1[0xf];

    struct Body {         /* derived name */
        HksObject closed; /* +0x10 */
        HksObject *value; /* +0x20 */
        HksUpvalue *next; /* +0x28 */
    } body;
};

/* derived name: Lua's luaG_runerror by its arguments (FUN_00d9cfb0) */
void FUN_00d9cfb0(lua_State *s, const char *format, ...);

/* derived name: the next buffer asked from the source's callback, the
 * position restarted, "Error reading from buffer" reported when there is
 * none */
inline void refill(Source00dce910 *source)
{
    source->buffer = source->reader(source->state, source->argument, &source->size);
    source->position = 0;
    if (source->buffer == 0)
        FUN_00d9cfb0(source->state, "Error reading from buffer");
}

/* derived name: bytes read from the source into their place, copied in
 * pieces across the buffers (the piece's count grows by what is left of
 * the buffer, at most the size, and is copied, stepped over and added to
 * the copy's place whole) */
inline void readBytes(Source00dce910 *source, void *place, size_t size)
{
    char *to = static_cast<char *>(place);
    size_t count = 0;
    do {
        if (source->position == source->size)
            refill(source);
        const size_t left = source->size - source->position;
        count += left > size ? size : left;
        memcpy(to, source->buffer + source->position, count);
        source->position += count;
        to += count;
    } while (count < size);
}

/* derived name: a value of type T read from the source: straight from the
 * buffer when it holds the whole value, else read in pieces (readBytes) */
template <typename T> inline T readValue(Source00dce910 *source)
{
    if (source->position + sizeof(T) <= source->size) {
        const size_t position = source->position;
        source->position = position + sizeof(T);
        return *reinterpret_cast<const T *>(source->buffer + position);
    }
    T value;
    readBytes(source, &value, sizeof(T));
    return value;
}

#endif
