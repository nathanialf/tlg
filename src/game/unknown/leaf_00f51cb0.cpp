/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_object01382e60.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016cd548.h"

/* derived names: the records of Object016cd698's and Object016cd548's types
 * (leaf_009b3d80.cpp, leaf_009b3260.cpp) */
extern Type00503fb0 *D_5822380;
extern Type00503fb0 *D_5822350;

/* derived names: the first object of the list that resolves to an
 * Object016cd548: each element taken as a result (word 1), and while the
 * result's object is an Object016cd698 its slot 5 asked for the next one
 * with the context (an Object016cd698 that kindOf refuses ends the walk on
 * an empty result); the first element that ends on an object hands it back
 * if it is an Object016cd548, else null; null when none does. Called by
 * FUN_00f39850 and FUN_01203d30 with the array at +0x40 of an object and the
 * owner's object at +0x240; FUN_00f52e70, FUN_00f535f0, FUN_00f6d550 and
 * FUN_00fbb670 are the same body. */
// NONMATCHING: 616 bytes against 614 in a mini with func_00503fb0.cpp, func_00c14bc0.cpp, func_00cbb000.cpp,
// leaf_0139e0d0.cpp, leaf_00f54b50.cpp and leaf_01382e60.cpp (round 2162B): every instruction the base's but one.
// The empty element's 16-byte store at 0xf51dab goes through `lea rax, [rbp-0x40]` here (a memset made by the
// link from two stores of different classes) where the base folds the address (a vector store of two words of one
// type, which the constructor of two references gives, with the null way placed before the raise instead)
Object016cd548 *FUN_00f51cb0(const Array01343a80<Ref00503fb0<Object016b9108>> &list,
                             Object016b85e0 *context) /* derived name */
{
    for (unsigned i = 0; i < list.size(); ++i) {
        Object01382e60 result(1, Ref00503fb0<Object016b9108>(list.at(i)).get());
        while (Object016b9108 *object = result.unknown8.get()) {
            if (!kindOfInLine(object, D_5822380))
                break;
            Object016cd698 *link =
                isA(object, D_5822380) ? static_cast<Object016cd698 *>(object) : 0;
            if (link) {
                result = link->slot5(context, 0);
            } else {
                result =
                    Object01382e60(1, Ref00503fb0<Object016b9108>(), Ref00503fb0<Object016b9108>());
                break;
            }
        }
        if (Object016b9108 *object = result.unknown8.get())
            return isA(object, D_5822350) ? static_cast<Object016cd548 *>(object) : 0;
    }
    return 0;
}
