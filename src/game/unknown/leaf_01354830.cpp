/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: a record of three points, a copy of an array of vectors and
 * an int, built by FUN_0051b980 (not written) and appended there to an array
 * at +0x238 (FUN_00522d10, the array's push). The points are copied lane by
 * lane (Float4A's copy, `mov eax, [rsi]; mov [rbx], eax` four times each),
 * the array through its copy constructor (one memcpy of the count read again,
 * `shl edx, 4`), the int last. The points are 16-byte aligned: the push
 * grows the block with alignment 16 (`mov ecx, 0x10` at 0x522d84). A copy of
 * a record copies the array through the owner its block's header names
 * (0x522ea3: `movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx, 0xa`), where
 * the constructor's copy does not. What they mean is not traced. */
struct Record01354830 { /* derived name */
    Record01354830(const Float4A &first, const Float4A &second, const Float4A &third,
                   const Array01343a80<Vec4> &vectors, int value);

    Record01354830(const Record01354830 &other)
        : unknown0(other.unknown0), unknown10(other.unknown10), unknown20(other.unknown20),
          vectors(other.vectors, Array01343a80<Vec4>::Owned()), unknown48(other.unknown48)
    {
    }

    Float4A unknown0;            /* +0x0 */
    Float4A unknown10;           /* +0x10 */
    Float4A unknown20;           /* +0x20 */
    Array01343a80<Vec4> vectors; /* +0x30 */
    int unknown48;               /* +0x48 */
};

/* FUN_01354830 */
Record01354830::Record01354830(const Float4A &first, const Float4A &second, const Float4A &third,
                               const Array01343a80<Vec4> &vectors, int value)
    : unknown0(first), unknown10(second), unknown20(third), vectors(vectors), unknown48(value)
{
}

/* FUN_00522d10: the push of a record, out of line (FUN_0051b980 calls it
 * three times) */
template void Array05943280<Record01354830>::push(const Record01354830 &value);
