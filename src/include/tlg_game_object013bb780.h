/* src/include/tlg_game_object013bb780.h: the two global arrays of counted
 * references with their locks at 0x5989e88 and 0x5989ea0, FUN_00d701d0's
 * unit (func_00d701d0.cpp), whose complete destructor is FUN_013bb780
 * (leaf_013bb780.cpp) (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT013BB780_H
#define TLG_GAME_OBJECT013BB780_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object00d6eeb0.h"

/* derived name: the typed layer over the locked array of the root class's
 * references (tlg_game_array01343a80.h's RefArray0134f620), over the images
 * (registered as Texture): one append, 0x8a8de0, serves both arrays
 * (0xd70119 the first; 0xd6f471, 0xd6f615 and 0xd6f79b the second). The
 * initializer clears the block, the count and the capacity in one 16-byte
 * store, stores the owner's index at +0x10 and makes the lock at +0x14
 * free (0xd701f1 to 0xd70348). The destructor's own body is empty, so the
 * array's destructor, 0x134f620, runs as a tail call. */
class Object013bb780 : public RefArray0134f620<Object00d6eeb0> /* derived name */
{
  public:
    ~Object013bb780();

    /* the index of the reference to `value`'s object, or -1, the elements indexed unsigned (0xd6eae0,
     * 0xd6ec90), as tlg_game_object013baac0.h's: out of line beside the destructor, held in line twice
     * by FUN_00d6e9b0, which asks the reference for null again behind it */
    int indexOf(const Ref00503fb0<Object016b9108> &value) const; /* derived name */
};

extern Object013bb780 D_5989e88;
extern Object013bb780 D_5989ea0;

/* the append's instance is made once, in its own unit (leaf_008a8de0.cpp),
 * far from its callers here: the reference handed to it is asked for null
 * again after it (`call 0x8a8de0; test r14, r14; je` at 0xd70119, the same
 * at 0xd6f471, 0xd6f615 and 0xd6f79b), as tlg_game_object013baac0.h's */
extern template void RefArray0134f620<Object00d6eeb0>::push(const Ref00503fb0<Object016b9108> &);

#endif
