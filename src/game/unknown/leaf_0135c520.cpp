/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb240.h"

/* derived name: the record made with 5 and 0.2, the lists empty, then the
 * record's weight set to 1 (stored last, after the lists' heap indices) */
// NONMATCHING: the record's four -1 words: the base stores them as one SLP
// vector (`vpcmpeqd; vmovdqu [rbx+0x18]`) between dword stores of the zeros;
// here the four stores are one run of one byte value, which MemCpyOpt turns
// into a 16-byte memset (lowered as two qword stores), and the DAG merges the
// zero and float pairs at +0x30/+0x38 into qwords. The base's program order
// interleaves the -1 stores with others (round 781C notes).
Object016cb240::Object016cb240() : entry8(5.0f, 0.2f)
{
    entry8.weight = 1.0f;
}

/* derived name: both sets of lists cleared (their items deleted, FUN_0135e0d0
 * out of line), then the members torn down, the lists' blocks given back
 * from the last. The complete destructor 0x135c520 is aliased to the
 * base-object one; the deleting one 0x135e260 calls it. */
Object016cb240::~Object016cb240()
{
    lists60.clear();
    listsD8.clear();
}
