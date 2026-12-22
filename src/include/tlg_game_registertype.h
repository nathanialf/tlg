/* src/include/tlg_game_registertype.h: a class registered with no field at
 * the root of the types (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_REGISTERTYPE_H
#define TLG_GAME_REGISTERTYPE_H

#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

class Object00cb65f0;

/* derived name: the registry's entry of a new type (func_00a06650.cpp) */
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived name: a type entered under "Object": the root's index is read once
 * the caller has chosen the creator and the deleter (0xe01a57, 0x5a7367, the
 * two functions that register such a class without a field; written in the
 * caller's own argument list the index is read before both choices) */
inline Type00503fb0 *registerRootType(Object05945a38 *registry, const Name &name, unsigned size,
                                      Array05943280<Record002033c0> *fields, int flags,
                                      Object016b9108 *(*create)(void *, const Name &),
                                      void (*destroy)(Object00cb65f0 *))
{
    return FUN_00cbb0e0(registry, name, D_5949950[0].index, size, fields, flags, create, destroy, 0,
                        0);
}

#endif
