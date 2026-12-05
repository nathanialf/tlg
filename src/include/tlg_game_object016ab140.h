/* src/include/tlg_game_object016ab140.h: the class whose vtable is at 0x16ab140
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AB140_H
#define TLG_GAME_OBJECT016AB140_H

#include "tlg_game_name.h"
#include "tlg_game_object016ab058.h"
#include "tlg_game_object016ab0c8.h"
#include "tlg_game_object016c7948.h"

/* derived names: the class whose vtable is at 0x16ab140
 * (config/vtables.derived.base.txt, stored by FUN_00510fa0), 0x2a0 bytes
 * (`mov edi, 0x2a0` before operator new in its creator FUN_00510b30),
 * derived from Object016c7948 (its vtable stored first by the constructor,
 * that class's constructor inlined). Its constructor (leaf_00510fa0.cpp)
 * stores its own three types over the base's: the graph's, its nodes'
 * (Object016ab058) and its edges' (Object016ab0c8), the same three its slot
 * 10 FUN_00511190 stores. Its complete destructor is the body at 0x511160
 * three vtables share (leaf_00511160.cpp). No fields of its own. */
class Object016ab140 : public Object016c7948 /* derived name */
{
  public:
    Object016ab140(const Name &name); /* FUN_00510fa0 */
    virtual ~Object016ab140();
    virtual void setTypes(); /* slot 10: FUN_00511190, the three types (not written as a member) */
};

extern Type00503fb0 *D_57dac00; /* derived name: the type of Object016ab140 */

#endif
