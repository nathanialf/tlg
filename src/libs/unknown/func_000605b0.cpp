/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The pair index of every two cells (derived name): entry [b][a] for the
 * cells a - 1 and b - 1, 0 meaning no cell (a missing cell paired with the
 * other one itself, none with none 0xff); read by the collide steps
 * (0x76f3c, 0x15cd73). External in the base: its readers' GOT loads are
 * relaxed to `lea`s. */
extern u8 D_57c1660[17][17];

// NONMATCHING: 192 bytes against 277: the pair index has the base's form (0x60611, 0x6066c,
// 0x60690), and what is left is the inner loop kept whole: the base holds it twice, once for
// a == 0 (0x60600 to 0x60632), which is LoopUnswitch's non-trivial split. LLVM 3.3 makes none at
// -O2 (LoopUnswitch.cpp:651); the library line that would is docs/DECISIONS-3.md D173, not
// adopted. With that line this text is 293 bytes.
hknpSpaceSplitter::hknpSpaceSplitter(int type) : type(type)
{
    for (int a = 0; a < 17; a++) {
        for (int b = 0; b < 17; b++) {
            if (a == 0 && b == 0) {
                D_57c1660[b][a] = 0xff;
                continue;
            }
            int cellA = a - 1;
            int cellB = b - 1;
            if (a == 0) {
                cellA = cellB;
            }
            if (b == 0) {
                cellB = cellA;
            }
            if (cellA > cellB) {
                D_57c1660[b][a] = u8(cellPairIndex(cellA, cellB));
            } else {
                D_57c1660[b][a] = u8(cellPairIndex(cellB, cellA));
            }
        }
    }
}
