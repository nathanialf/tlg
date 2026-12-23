/* src/include/tlg_game_textbuffer00d705f0.h: a text buffer written out to a
 * file (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TEXTBUFFER00D705F0_H
#define TLG_GAME_TEXTBUFFER00D705F0_H

#include "tlg_game_block.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_libc.h"
#include "tlg_types.h"
#include <stdarg.h>

void *FUN_00ca21b0(void *block, u32 size); /* derived name: the block grown to `size` bytes */

/* derived names: a text buffer over a file (+0x0, the file at its first
 * word): its block (+0x8), capacity (+0x10) and length (+0x14).
 * FUN_00d705f0 appends a string: room is made for its length (the buffer
 * written out first when it does not fit and holds something, then the
 * block grown by the larger of the length and the string's when it still
 * does not fit or there is no file), then the bytes copied in at the old
 * length, or at -1 when the block could not grow. FUN_00d706c0 appends a
 * formatted text the same way. */
struct File00d705f0 { /* derived name */

    /* bytes written at the file's end, through the game's file system (what
     * is written is read before the handle: 0xd451d7, 0xa2637e) */
    void write(const void *bytes, size_t size) /* derived name */
    {
        D_5938c40->fileSystem->write(handle, bytes, size);
    }

    void *handle; /* +0x0 */
};

class TextBuffer00d705f0 /* derived name */
{
  public:
    /* no file, nothing held (0xa262fe to 0xa26319) */
    TextBuffer00d705f0() : file(0), block(0), capacity(0), length(0) {}

    /* the block given back (0xa26489 to 0xa26504) */
    ~TextBuffer00d705f0()
    {
        releaseBlock(block);
    }

    /* begun over a file, or over none: what it holds is forgotten, the
     * block kept (0xd45116 to 0xd45135) */
    void start(File00d705f0 *file) /* derived name */
    {
        length = 0;
        this->file = file;
    }

    const char *bytes() const /* derived name */
    {
        return block;
    }

    u32 size() const /* derived name */
    {
        return length;
    }

    void FUN_00d705f0(const char *text);
    void FUN_00d70520(const void *bytes, u32 size);
    void FUN_00d706c0(const char *format, ...);

  private:
    /* the offset at which `size` more bytes go, the length raised by them;
     * -1 when the block cannot grow */
    u32 reserve(u32 size); /* derived name */

    File00d705f0 *file; /* +0x0 */
    char *block;        /* +0x8 */
    u32 capacity;       /* +0x10 */
    u32 length;         /* +0x14 */
};

inline u32 TextBuffer00d705f0::reserve(u32 size)
{
    u32 offset = length;
    if (size) {
        if (offset + size > capacity) {
            if (file && offset) {
                file->write(block, offset);
                start(file);
                offset = 0;
            }
            if (!file || capacity < size) {
                capacity += offset < size ? size : offset;
                block = static_cast<char *>(FUN_00ca21b0(block, capacity));
                if (!block)
                    return -1;
            }
        }
        length += size;
    }
    return offset;
}

/* appends a formatted text: at most 4095 characters formatted into a frame
 * buffer of 4096, its last byte cleared, then appended as FUN_00d705f0
 * appends a string, the whole buffer when the format fails. Its callers
 * (FUN_005823a0, FUN_0135b0f0) all pass ", %s". Inline: the link makes
 * the used definition local, IPSCCP folds the one format into it
 * (SCCP.cpp:1720, local linkage) and DeadArgumentElimination leaves the
 * argument unset at the calls; a variadic function is never inlined
 * (InlineFunction.cpp:931), so it stays out of line */
// NONMATCHING: 100 of 102 (whole module: the format folded as the base): the base tests the capacity
// before the file where the block may grow (0xd707f2), as FUN_00d705f0 does, which takes FUN_00d70520
// in inside their common file (leaf_00d70520.cpp); in this header the append's text stands in reserve()
inline void TextBuffer00d705f0::FUN_00d706c0(const char *format, ...)
{
    char text[0x1000];
    text[sizeof(text) - 1] = 0;
    va_list arguments;
    va_start(arguments, format);
    const int written = vsnprintf(text, sizeof(text) - 1, format, arguments);
    va_end(arguments);
    const u32 size = written < 0 ? sizeof(text) : written;
    const u32 offset = reserve(size);
    memcpy(block + offset, text, size);
}

#endif
