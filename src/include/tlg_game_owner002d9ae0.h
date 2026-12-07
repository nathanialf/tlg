/* src/include/tlg_game_owner002d9ae0.h: an object holding counted
 * references at +0x2b0 and +0x2c8, as FUN_002d9ae0 and FUN_002c5420 use it
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OWNER002D9AE0_H
#define TLG_GAME_OWNER002D9AE0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"

/* derived names: the types FUN_00cbc5a0 makes a value and a group of under
 * the empty name (`mov rsi, [0x57cb368]` at 0x2d9d06, `mov rsi,
 * [0x57cb370]` at 0x2d9936); the creators FUN_002a8880 and FUN_002a8c50
 * leave the same records for Object016a7d48 and Object016a7d80 */
extern Type00503fb0 *D_57cb368;
extern Type00503fb0 *D_57cb370;

/* derived names: the referenced class, an int at +0x30 cleared when it is
 * added; the rest is not traced */
class Value002d9ae0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xc]; /* +0x24: in the root's tail padding; not traced */
    int unknown30;     /* +0x30 */

    /* a new one, the making as its own inline function: the name's
     * temporary ends inside it (as Value00d7ee10's) */
    static Value002d9ae0 *make()
    {
        return static_cast<Value002d9ae0 *>(FUN_00cbc5a0(D_5945a38, D_57cb368, Name(), 0));
    }
};

/* derived names: a group of the values in two arrays, which FUN_002c5420
 * moves into the owner; the rest is not traced */
class Group002c5420 : public Object016b9108 /* derived name */
{
  public:
    Array05943280<Ref00503fb0<Value002d9ae0>> values28; /* +0x28 */
    Array05943280<Ref00503fb0<Value002d9ae0>> values40; /* +0x40 */

    /* a new one, made as Value002d9ae0::make() makes a value */
    static Group002c5420 *make()
    {
        return static_cast<Group002c5420 *>(FUN_00cbc5a0(D_5945a38, D_57cb370, Name(), 0));
    }
};

struct Owner002d9ae0 {                                      /* derived name */
    void add(const Ref00503fb0<Value002d9ae0> &value);      /* derived name; FUN_002d9ae0 */
    void addGroup(const Ref00503fb0<Group002c5420> &group); /* derived name; FUN_002c5420 */
    inline Ref00503fb0<Group002c5420> takeGroup();          /* derived name; FUN_002d9830 */
    inline Ref00503fb0<Value002d9ae0> takeValue();          /* derived name; FUN_002d9c00 */

    u8 unknown0[0x2b0];
    Array05943280<Ref00503fb0<Group002c5420>> groups; /* +0x2b0 */
    Array05943280<Ref00503fb0<Value002d9ae0>> values; /* +0x2c8 */
};

/* NONMATCHING FUN_002d9830 (waits on its caller): a group to use: the
 * first of the ones kept, which leaves the array (its reference assigned,
 * then the element released and the rest moved down), else a new one.
 * Inline, as Sensors002dab30::take is: the base returns nothing in rax (the
 * link made the copy local and dropped the unread return), so it is
 * emitted only once its callers FUN_002b67a0 (three calls) and FUN_002b6530
 * are written. Round 1385B, a probe caller with leaf_00cbc5a0.cpp,
 * func_00cbb000.cpp and func_00503fb0.cpp: both copies equal but for the
 * probe's TLS form. */
inline Ref00503fb0<Group002c5420> Owner002d9ae0::takeGroup()
{
    Ref00503fb0<Group002c5420> group;
    if (groups.size()) {
        group = groups.at(0);
        groups.removeAt(0);
    } else {
        group.set(Group002c5420::make());
    }
    return group;
}

/* NONMATCHING FUN_002d9c00 (waits on its caller, FUN_002b67a0): a value
 * to use, the same way from the values */
inline Ref00503fb0<Value002d9ae0> Owner002d9ae0::takeValue()
{
    Ref00503fb0<Value002d9ae0> value;
    if (values.size()) {
        value = values.at(0);
        values.removeAt(0);
    } else {
        value.set(Value002d9ae0::make());
    }
    return value;
}

#endif
