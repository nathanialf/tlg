/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_libc.h"
#include "tlg_simd.h"

/* derived names: FUN_0134bc60, called by FUN_00317cb0 and FUN_004477a0: an
 * array of vectors (16-byte aligned, `vmovaps`) with a copy of a vector put
 * at an index, the elements from there on moved up one. At the count the
 * vector is appended (the count made the index plus one, `lea eax,
 * [r15+1]`); otherwise the count of the elements moved is taken first
 * (`mov r13d, eax; sub r13d, r15d; jne`), the block grown, one memmove of
 * them to the next slot (the byte count 32-bit, `shl r13d, 4`) and the
 * vector stored with the block read again; the bytes are worked out
 * before the count is raised (`shl r13d, 4` before its store), the vector
 * read after the growth and after the block (placement new in the slot). The holders are not traced. */
struct Vectors0134bc60 : Array05943280<Vec4> { /* derived name */
    void insert(const Vec4 &value, unsigned index);
};

void Vectors0134bc60::insert(const Vec4 &value, unsigned index)
{
    const unsigned moved = count - index;
    if (moved == 0) {
        new (append()) Vec4(value);
        return;
    }
    const unsigned bytes = moved * unsigned(sizeof(Vec4));
    append();
    memmove(&data[index] + 1, &data[index], bytes);
    new (&data[index]) Vec4(value);
}
