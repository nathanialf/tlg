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
// NONMATCHING: in a mini with func_00503fb0.cpp and func_00c14bc0.cpp (base 614 bytes):
// the walk and the record handling are the base's; two classes left. (1) The base tests the object
// for null again before the second kind walk on the parent path only (`test rsi, rsi; je` at
// 0xf51e30), a value LVI cannot prove non-null there, while its type compare is folded (a reload of
// the object, v2 of round 985D, keeps both; the same SSA object, this form, drops both). (2) The
// base keeps the list in r12 and the found object in a stack slot initialised to 0 (`mov [rbp-0x88],
// rax` in the preheader); here the found object is a phi from undef in r15 and the list spilled. A
// found variable set before a break gives the base's frame (0x68) but drops the flag: 536 bytes.
Object016cd548 *FUN_00f51cb0(const Array01343a80<Ref00503fb0<Object016b9108>> &list,
                             Object016b85e0 *context) /* derived name */
{
    for (unsigned i = 0; i < list.size(); ++i) {
        Object01382e60 result(1, list.at(i), Ref00503fb0<Object016b9108>());
        while (Object016b9108 *object = result.unknown8.get()) {
            if (!isA(object, D_5822380))
                break;
            Object016cd698 *link =
                isA(object, D_5822380) ? static_cast<Object016cd698 *>(object) : 0;
            if (!link) {
                result =
                    Object01382e60(1, Ref00503fb0<Object016b9108>(), Ref00503fb0<Object016b9108>());
                break;
            }
            result = link->slot5(context, 0);
        }
        if (result.unknown8.get())
            return static_cast<Object016cd548 *>(kindOf(result.unknown8.get(), D_5822350));
    }
    return 0;
}
