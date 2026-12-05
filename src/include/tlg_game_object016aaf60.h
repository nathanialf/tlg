/* src/include/tlg_game_object016aaf60.h: the class whose vtable is at 0x16aaf60
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AAF60_H
#define TLG_GAME_OBJECT016AAF60_H

#include "tlg_game_name.h"
#include "tlg_game_object016aae78.h"
#include "tlg_game_object016aaee8.h"
#include "tlg_game_object016c7948.h"

/* derived names: the class whose vtable is at 0x16aaf60
 * (config/vtables.derived.base.txt, stored by FUN_00510130), 0x2a0 bytes
 * (`mov edi, 0x2a0` before operator new in its creator FUN_0050bc40),
 * derived from Object016c7948 (its vtable stored first by the constructor,
 * that class's constructor inlined). Its constructor (leaf_00510300.cpp)
 * stores its own three types over the base's: the graph's, its nodes'
 * (Object016aae78) and its edges' (Object016aaee8), the same three its slot
 * 10 FUN_00510330 stores. Its complete destructor's body is empty
 * (leaf_00510300.cpp, the class's key function). No fields of its own. */
class Object016aaf60 : public Object016c7948 /* derived name */
{
  public:
    Object016aaf60(const Name &name); /* FUN_00510130 */
    virtual ~Object016aaf60();
    virtual void setTypes(); /* slot 10: FUN_00510330, the three types (not written as a member) */
};

extern Type00503fb0 *D_57da758; /* derived name: the type of Object016aaf60 */

#endif
