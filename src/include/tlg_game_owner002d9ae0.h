/* src/include/tlg_game_owner002d9ae0.h: an object holding counted
 * references at +0x2b0 and +0x2c8, as FUN_002d9ae0 and FUN_002c5420 use it
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OWNER002D9AE0_H
#define TLG_GAME_OWNER002D9AE0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the referenced class, an int at +0x30 cleared when it is
 * added; the rest is not traced */
class Value002d9ae0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xc]; /* +0x24: in the root's tail padding; not traced */
    int unknown30;     /* +0x30 */
};

/* derived names: a group of the values in two arrays, which FUN_002c5420
 * moves into the owner; the rest is not traced */
class Group002c5420 : public Object016b9108 /* derived name */
{
  public:
    Array05943280<Ref00503fb0<Value002d9ae0>> values28; /* +0x28 */
    Array05943280<Ref00503fb0<Value002d9ae0>> values40; /* +0x40 */
};

struct Owner002d9ae0 {                                      /* derived name */
    void add(const Ref00503fb0<Value002d9ae0> &value);      /* derived name; FUN_002d9ae0 */
    void addGroup(const Ref00503fb0<Group002c5420> &group); /* derived name; FUN_002c5420 */

    u8 unknown0[0x2b0];
    Array05943280<Ref00503fb0<Group002c5420>> groups; /* +0x2b0 */
    Array05943280<Ref00503fb0<Value002d9ae0>> values; /* +0x2c8 */
};

#endif
