/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include <functional>
#include "tlg_libc.h"

/* derived names: a string of the C++ library's form (its basic_string of
 * char): the characters in the 16 bytes at +0x8 while the room at +0x20 is
 * under 16, else a block whose address is there; the length at +0x18. The
 * word at +0x0 is not read here. */
struct String004cda20 { /* derived name */

    enum { BUFFER = 16 };

    void *unknown0; /* +0x0: not traced */

    union {
        char buffer[BUFFER];
        char *block;
    } text; /* +0x8 */

    size_t length; /* +0x18 */
    size_t room;   /* +0x20 */

    static size_t maxSize() /* derived name */
    {
        return size_t(-2);
    }

    char *chars() /* derived name */
    {
        return BUFFER <= room ? text.block : text.buffer;
    }

    void terminate(size_t at) /* derived name */
    {
        length = at;
        chars()[at] = 0;
    }

    static char *allocate(size_t count) /* derived name */
    {
        void *block = 0;
        if (count == 0)
            ;
        else if (size_t(-1) < count || (block = operator new(count)) == 0)
            std::_Xbad_alloc();
        return static_cast<char *>(block);
    }

    /* the characters moved to a block of room for at least `wanted`, the
     * room grown by half where that is more, the first `kept` kept */
    void copy(size_t wanted, size_t kept) /* derived name */
    {
        size_t newRoom = wanted | (BUFFER - 1);
        if (maxSize() < newRoom)
            newRoom = wanted;
        else if (room / 2 <= newRoom / 3)
            ;
        else if (room <= maxSize() - room / 2)
            newRoom = room + room / 2;
        else
            newRoom = maxSize();
        char *block = allocate(newRoom + 1);
        if (0 < kept)
            memcpy(block, chars(), kept);
        if (BUFFER <= room)
            operator delete(text.block);
        text.block = block;
        room = newRoom;
        terminate(kept);
    }
};

/* derived name: "string too long" (leaf_004cdc70.cpp); it does not return,
 * so the call stays a call before `ud2` (InlineCost.cpp:1127 gives a call
 * followed by unreachable a threshold of 0) */
[[noreturn]] void FUN_004cdc70();

/* derived name: the string given room for `wanted` characters (the library
 * string's _Grow without trimming); emptied for 0; whether `wanted` is not
 * 0 */
bool FUN_004cda20(String004cda20 *self, size_t wanted) /* derived name */
{
    if (String004cda20::maxSize() < wanted)
        FUN_004cdc70();
    if (self->room < wanted)
        self->copy(wanted, self->length);
    else if (wanted == 0)
        self->terminate(0);
    return 0 < wanted;
}
