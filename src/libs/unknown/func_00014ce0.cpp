/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

// NONMATCHING: 15 of 69, 211 bytes for 214 (round 2452X's census). Round 94A's
// form: the index tested before the bits, so the bits test does not dominate the
// exit and EarlyCSE leaves the return its own compare; the scan's invariant bits
// test is unswitched out of it only by the compiler of docs/DECISIONS.md D42,
// which is not the gate's.
hkResult hkClassEnum::FUN_00014ce0(int flagValue, hkArray<const char *> &bitsOut,
                                   int &bitsOver) const /* derived name */
{
    bitsOut.clear();
    int bits = flagValue;
    for (int i = numItems - 1; (i >= 0) && (bits != 0); --i) {
        const Item &item = items[i];
        int value = item.getValue();
        if ((value & bits) == value) {
            int mask = ~value;
            bitsOut.pushBack(item.getName());
            bits &= mask;
        }
    }
    bitsOver = bits;
    return bits == 0 ? HK_SUCCESS : HK_FAILURE;
}
