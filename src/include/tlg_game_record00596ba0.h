#ifndef TLG_GAME_RECORD00596BA0_H
#define TLG_GAME_RECORD00596BA0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_object0134f620.h"
#include "tlg_math.h"

/* derived names: the record FUN_00596ba0 builds in its slot: a locked
 * array, an eight-byte field cleared and five locked arrays (each lock made
 * free after its array's owner index: `mov dword [rbx+0x14], 0`), 0x98
 * bytes. FUN_00596d20 tears it down: the block at +0x18 released and each
 * array of references the first array holds deleted (`call 0x134f620`, then
 * operator delete), then the arrays last first, the one at +0x38 through
 * the references' array destructor (`lea rdi, [r14+0x38]; call
 * 0x134f620`). FUN_00596f80 copies one record over another: the elements of
 * +0x20, +0x50 and +0x68 are four bytes wide (`shl ebx, 2` at 0x597292,
 * 0x59737f, 0x597419), those of +0x80 hold four floats and a pointer
 * (0x5974d0 to 0x597500), and the last field is at +0x98. */
struct Entry596ba0 { /* derived name */
    Float4A unknown0;
    void *unknown10; /* +0x10 */
};

struct Record596ba0 { /* derived name */

    Record596ba0() : unknown18(0) {}

    ~Record596ba0()
    {
        releaseBlock(unknown18);
        const unsigned count = unknown0.size();
        for (unsigned i = 0; i < count; ++i)
            delete unknown0.at(i);
    }

    /* each array over the other record's; the list of the references by the
     * array's own assignment (the call of 0x138c8d0 at 0x5972b4), the others
     * through the owner their block names (0x597197, 0x597245, 0x597332,
     * 0x5973cc, 0x59746f) */
    Record596ba0 &operator=(const Record596ba0 &other)
    {
        unknown0.assignOwned(other.unknown0);
        unknown18 = other.unknown18;
        unknown20.assignOwned(other.unknown20);
        unknown38 = other.unknown38;
        unknown50.assignOwned(other.unknown50);
        unknown68.assignOwned(other.unknown68);
        unknown80.assignOwned(other.unknown80);
        unknown98 = other.unknown98;
        return *this;
    }

    Array01343a80<Object0134f620 *> unknown0;
    void *unknown18;                                      /* +0x18 */
    Array01343a80<int> unknown20;                         /* +0x20 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown38; /* +0x38 */
    Array01343a80<int> unknown50;                         /* +0x50 */
    Array01343a80<int> unknown68;                         /* +0x68 */
    Array01343a80<Entry596ba0> unknown80;                 /* +0x80 */
    int unknown98;                                        /* +0x98 */
};

#endif
