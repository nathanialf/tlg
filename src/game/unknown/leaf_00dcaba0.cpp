/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"
#include "tlg_libc.h"

/* derived name: a string as the profiler's records hold it: at most 63
 * characters, the room they take (with their terminator, rounded up to 8)
 * and the count with the terminator, both as u32, then the characters and a
 * zero in that room (no string: an empty one; the room's end tested once,
 * the copy still made). For the header pass: tlg_hks_profiler.h's
 * Buffer00dcaee0, beside write(). */
static inline void writeString(Buffer00dcaee0 *buffer, const char *text, size_t length)
{
    size_t count = length < 0x3f ? length : 0x3f;
    if (!text) {
        text = "";
        count = 0;
    }
    size_t size = count + 1;
    size_t room = (size + 7) & ~size_t(7);
    buffer->write(u32(room));
    buffer->write(u32(size));
    if (buffer->size + room > 0x3fe00)
        buffer->full = 1;
    memcpy(buffer->data + buffer->size, text, count);
    buffer->data[buffer->size + count] = 0;
    buffer->size += room;
}

/* derived names: a record of tag 0xf: FUN_013bcc20 starts it, then the
 * object's address as a 64-bit value and its name; a buffer that came out
 * full is handed to FUN_00dca5c0. Called from FUN_00dca9c0 with a function's source name. */
// NONMATCHING: 81/102 (431 bytes, base 432): the 64-bit swap's schedule only (FUN_00dcaee0's
// class): the base copies the value four times, shifts and masks each as a group and ors into
// the bit-56 term's register; the build interleaves them. The rest is the base's.
void FUN_00dcaba0(Writer00dcaee0 *writer, const void *object, const char *name,
                  size_t length) /* derived name */
{
    FUN_013bcc20(writer, 0xf);
    writer->buffer->write(reinterpret_cast<u64>(object));
    writeString(writer->buffer, name, length);
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}

/* derived names: a record of tag 0xd: FUN_013bcc20 starts it, then the
 * state's address as a 64-bit value and its name; a buffer that came out
 * full is handed to FUN_00dca5c0. Called from FUN_00dd0320. */
// NONMATCHING: 73/96 (429 bytes, as the base): the 64-bit swap's schedule only (FUN_00dcaee0's
// class, as FUN_00dcaba0); the rest is the base's.
void FUN_00dcb2e0(Writer00dcaee0 *writer, lua_State *state) /* derived name */
{
    FUN_013bcc20(writer, 0xd);
    writer->buffer->write(reinterpret_cast<u64>(state));
    writeString(writer->buffer, state->name->data, state->name->length());
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}

/* derived names: a record of tag 0xc: FUN_013bcc20 starts it, then the
 * function's address as a 64-bit value, its source's name, its own name
 * ("(anonymous)" without one) and the line it is defined on; a stripped
 * function's names are "(*stripped)" and its line -1. A buffer that came
 * out full is handed to FUN_00dca5c0. */
// NONMATCHING: 247/269 single-unit and in a mini, 1415 bytes as the base (round 1394E, 1 compile; 1431E): the 64-bit swap's schedule only
// (FUN_00dcaee0's class, as FUN_00dcaba0: the base copies the value four times, shifts and masks each as
// a group and ors into the bit-56 term's register); every block, string and store is the base's.
void FUN_00dcb620(Writer00dcaee0 *writer, HksProto *proto) /* derived name */
{
    FUN_013bcc20(writer, 0xc);
    writer->buffer->write(reinterpret_cast<u64>(proto));
    if (proto->debugInfo) {
        writeString(writer->buffer, proto->debugInfo->source->data,
                    proto->debugInfo->source->length());
        if (HksString *name = proto->debugInfo->name)
            writeString(writer->buffer, name->data, strlen(name->data));
        else
            writeString(writer->buffer, "(anonymous)", 11);
        writer->buffer->write(u32(proto->debugInfo->lineDefined));
    } else {
        writeString(writer->buffer, "(*stripped)", 11);
        writeString(writer->buffer, "(*stripped)", 11);
        writer->buffer->write(u32(-1));
    }
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}
