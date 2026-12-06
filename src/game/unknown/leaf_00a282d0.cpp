/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_types.h"

namespace std
{
/* the C++ library's position error (the import _ZSt14_Xout_of_rangePKc, its
 * NID computed by tools/nid_names.py --name: ozMAr28BwSY) */
[[noreturn]] void _Xout_of_range(const char *message);
} // namespace std

/* derived names: a string of the C++ library's kind (the base's bytes:
 * sixteen bytes in place, a pointer when the capacity at +0x20 is 16 or
 * more, the length at +0x18, a word at +0x0 before them, not traced) */
struct String00a282d0 { /* derived name */

    /* the characters: in place below a capacity of 16 */
    char *data()
    {
        return 16 <= capacity ? pointer : buffer;
    }

    /* whether a pointer points into the characters */
    bool inside(const char *where)
    {
        if (where == 0 || where < data() || data() + length <= where)
            return false;
        return true;
    }

    /* the length set and the terminator stored */
    void terminate(size_t newLength) /* derived name */
    {
        length = newLength;
        data()[newLength] = 0;
    }

    /* count characters of another string from a position */
    void append(String00a282d0 &other, size_t offset, size_t count);

    void *unknown0; /* +0x0: not traced */

    union {
        char buffer[16]; /* +0x8 */
        char *pointer;   /* +0x8 */
    };

    size_t length;   /* +0x18 */
    size_t capacity; /* +0x20 */
};

/* derived names: room for a length made (false: nothing to copy; not
 * written) and the length error (leaf_004cdc70.cpp) */
bool FUN_004cda20(String00a282d0 *self, size_t newLength);
void FUN_004cdc70();

inline void String00a282d0::append(String00a282d0 &other, size_t offset, size_t count)
{
    if (other.length < offset)
        std::_Xout_of_range("invalid string position");
    const size_t left = other.length - offset;
    if (left < count)
        count = left;
    if (size_t(-1) - length <= count)
        FUN_004cdc70();
    size_t newLength;
    if (0 < count && FUN_004cda20(this, newLength = length + count)) {
        memcpy(data() + length, other.data() + offset, count);
        terminate(newLength);
    }
}

/* derived name: count characters appended; characters of the string itself
 * are appended as a part of it, by position (the position error when it is
 * past the end), the count cut to what is there */
// NONMATCHING: 80/116 in a mini with leaf_004cdc70.cpp (its call noreturn there), 367 bytes against 361:
// registers: the length read by inside() lives in r12 and is joined with the new length (`add r12, r14`),
// the base keeps it in rax and forms the new length by `lea r12, [rax + r14]`; capacity and pointer swap
// rcx and rax in the first test.
void FUN_00a282d0(String00a282d0 *self, const char *text, size_t count) /* derived name */
{
    if (self->inside(text)) {
        self->append(*self, text - self->data(), count);
        return;
    }
    if (size_t(-1) - self->length <= count)
        FUN_004cdc70();
    size_t newLength;
    if (0 < count && FUN_004cda20(self, newLength = self->length + count)) {
        memcpy(self->data() + self->length, text, count);
        self->terminate(newLength);
    }
}
