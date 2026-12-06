/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013baac0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00d667c0 is this file's static initializer, FUN_00e63c90's
 * bytes (func_00e63c90.cpp). It builds the vector constants of
 * tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then three arrays of counted references
 * (tlg_game_object013baac0.h), each with its owner index from the calling
 * thread's heap and registered with its destructor (0x13baac0), in this
 * order. What reads them is not traced (FUN_00d65170 and the functions after
 * it). */
Object013baac0 D_59497d0;
Object013baac0 D_5949800;
Object013baac0 D_59497e8;

/* derived name: room made in the array at 0x59497e8 for the references of
 * the one at 0x5949800, then each of them appended to it (FUN_00d66d70), the
 * second array left as it is. */
/* FUN_00d66d70 is its own instantiation of the push (element Counted00d66d70,
 * not FUN_00b16e40's Object016b9108), while these arrays are Object013baac0's
 * Object0134f620 (their destructor 0x134f620 is that array's): the call is
 * made through the casts below until the arrays' element class is ruled on */
void FUN_00d66cb0()
{
    typedef Array05943280<Ref00503fb0<Counted00d66d70>> Array00d66d70; /* derived name */
    D_59497e8.reserve(D_59497e8.size() + D_5949800.size());
    for (const Ref00503fb0<Object016b9108> *value = D_5949800.begin(), *last = D_5949800.end();
         value != last; ++value)
        FUN_00d66d70(reinterpret_cast<Array00d66d70 *>(static_cast<Object0134f620 *>(&D_59497e8)),
                     reinterpret_cast<const Ref00503fb0<Counted00d66d70> &>(*value));
}
