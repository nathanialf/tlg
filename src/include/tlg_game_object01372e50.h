/* src/include/tlg_game_object01372e50.h: the class whose destructor is
 * 0x1372e50 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01372E50_H
#define TLG_GAME_OBJECT01372E50_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016cc308.h"

/* derived names: the class whose vtable is at 0x16cc378
 * (config/vtables.derived.base.txt, stored by FUN_00886dc0, FUN_0088b4e0,
 * FUN_008a4490 and FUN_01372e50): two slots, the destructors. A menu's
 * entry, 0x30 bytes: a member at +0x10 of the 64-byte records FUN_01372960
 * empties, the elements of the arrays at +0x18 of Record01372af0 and at
 * +0x38 of Record01372c50 (tlg_game_record01372af0.h), and the entries
 * func_0088b4e0.cpp's and func_008a4490.cpp's menus search by their items'
 * ids (FUN_0087aab0 places each of these). Four counted references from
 * +0x8: the item the entry shows, then three scene nodes; the destructor
 * (leaf_01372e40.cpp) hands the first and the third node to FUN_00c57220
 * before the members go. One class over the views of rounds before 1614C
 * (Entry008ab9e0 in leaf_0087aab0.cpp, leaf_0087acf0.cpp and
 * func_0088b4e0.cpp, Entry008a4490, Element01372af0, Element01372c50). */
class Object016cc378 /* derived name */
{
  public:
    /* the references empty and the offset 0 (0x885d16 to 0x885d2a: the
     * vptr, 32 bytes cleared at +0x8, then 8 at +0x28) */
    Object016cc378() : offset() {}

    virtual ~Object016cc378();

    Ref00503fb0<Object016cc308> item;   /* +0x8: the item the entry shows */
    Ref00503fb0<Object016b85e0> root;   /* +0x10: the node placed, when the entry has one */
    Ref00503fb0<Object016b85e0> layout; /* +0x18: the node of the layout component */
    Ref00503fb0<Object016b85e0> panel;  /* +0x20: the panel of the entry's text */
    Vec2 offset;                        /* +0x28: added to the position the entry is given */
};

/* derived names: an opening credit as FUN_00885840 and FUN_00886300 collect
 * it, 16 bytes: the demo state it starts in, the time it starts at and the
 * menu item made for it. The elements of their lists (the append, 0x8a9550,
 * at 0x885bf6 and 0x8866b6; the lists' destructor, 0x13730a0) and the start
 * of the entries below, assigned one from the other (0x885d5d, 0x88681d). */
struct Credit008a9640 /* derived name */
{
    /* 0x8a9640: the name, the time and the reference assigned in turn */
    void operator=(const Credit008a9640 &other);

    Name stateName;                   /* +0x0: a credit's "startDemoStateName" */
    float playTime;                   /* +0x4: its "startDemoPlayTime" */
    Ref00503fb0<Object016cc308> item; /* +0x8 */
};

/* the append (0x8a9550, leaf_008a9550.cpp) is a call where the credits are
 * collected (0x885bf6, 0x8866b6) */
extern template void Array05943280<Credit008a9640>::push(const Credit008a9640 &);

/* derived names: 64 bytes, a credit and the menu entry that shows it
 * (0x1372960: `shl rbx, 6`, the member at +0x10 destroyed first by
 * 0x1372e50, then the reference at +0x8 and the name) */
struct Entry01372960 /* derived name */
{
    Credit008a9640 credit; /* +0x0 */
    Object016cc378 entry;  /* +0x10 */
};

#endif
