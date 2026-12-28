/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_object01382e60.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016cd548.h"
#include "tlg_game_object016cd580.h"
#include "tlg_game_object016cd660.h"
#include "tlg_game_object016cde78.h"
#include "tlg_game_object016cdeb0.h"

/* derived names: the records of Object016cd698's type (leaf_009b3d80.cpp) and of the five classes
 * the lists below are resolved to: "ReachHandParam", "StrokeHandParam", "FeatherHandParam" and
 * "GazeParam" by the executable's type registration, and the one at 0x5822340 */
extern Type00503fb0 *D_5822380;
extern Type00503fb0 *D_5822350;
extern Type00503fb0 *D_5822378;
extern Type00503fb0 *D_5822358;
extern Type00503fb0 *D_5822330;
extern Type00503fb0 *D_5822340;

/* derived names: the first object of the list that resolves to a T: each
 * element taken as a result (word 1), and while the result's object is an
 * Object016cd698 its slot 5 asked for the next one with the context and the
 * second argument (an Object016cd698 that kindOf refuses ends the walk on an
 * empty result); the first element that ends on an object hands it back if
 * it is of T's type, else null; null when none does. One body for five
 * types: 0xf51cb0, 0xf52e70, 0xf535f0 and 0xf6d550 differ in the load of the
 * type's record alone (+0x1d1) and hand slot 5 a 0, 0xfbb670 hands it its
 * own third argument (0xfbb79a) */
// NONMATCHING: FUN_00f51cb0, FUN_00f52e70, FUN_00f535f0 and FUN_00f6d550 614 bytes for 614, 59 of
// 161 instructions in place (round 2932F, a mini). FUN_00fbb670 613 for 613, 60 of 162. Left in
// all five: the empty element's 16-byte store goes through `lea rax, [rbp-0x40]` where the base
// stores at [rbp-0x40] (0xf51dab, 0xfbb76b), and what follows stands four bytes on up to the next
// padding. The result made from the element's pointer, from two references by value, from one or
// two references copied leaves the same lea (round 2932F)
template <class T, Type00503fb0 **TYPE>
static inline T *firstResolved(const Array01343a80<Ref00503fb0<Object016b9108>> &list,
                               Object016b85e0 *context, void *second) /* derived name */
{
    for (unsigned i = 0; i < list.size(); ++i) {
        Object01382e60 result(1, Ref00503fb0<Object016b9108>(list.at(i)).get());
        while (Object016b9108 *object = result.unknown8.get()) {
            if (!kindOfInLine(object, D_5822380))
                break;
            Object016cd698 *link =
                isA(object, D_5822380) ? static_cast<Object016cd698 *>(object) : 0;
            if (link) {
                result = link->slot5(context, second);
            } else {
                result =
                    Object01382e60(1, Ref00503fb0<Object016b9108>(), Ref00503fb0<Object016b9108>());
                break;
            }
        }
        if (Object016b9108 *object = result.unknown8.get())
            return isA(object, *TYPE) ? static_cast<T *>(object) : 0;
    }
    return 0;
}

Object016cd548 *FUN_00f51cb0(const Array01343a80<Ref00503fb0<Object016b9108>> &list,
                             Object016b85e0 *context) /* derived name */
{
    return firstResolved<Object016cd548, &D_5822350>(list, context, 0);
}

Object016cd660 *FUN_00f52e70(const Array01343a80<Ref00503fb0<Object016b9108>> &list,
                             Object016b85e0 *context) /* derived name */
{
    return firstResolved<Object016cd660, &D_5822378>(list, context, 0);
}

Object016cd580 *FUN_00f535f0(const Array01343a80<Ref00503fb0<Object016b9108>> &list,
                             Object016b85e0 *context) /* derived name */
{
    return firstResolved<Object016cd580, &D_5822358>(list, context, 0);
}

Object016cdeb0 *FUN_00f6d550(const Array01343a80<Ref00503fb0<Object016b9108>> &list,
                             Object016b85e0 *context) /* derived name */
{
    return firstResolved<Object016cdeb0, &D_5822330>(list, context, 0);
}

Object016cde78 *FUN_00fbb670(const Array01343a80<Ref00503fb0<Object016b9108>> &list,
                             Object016b85e0 *context, void *second) /* derived name */
{
    return firstResolved<Object016cde78, &D_5822340>(list, context, second);
}
