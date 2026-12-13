/* src/include/tlg_game_object016d1a78.h: the class whose vtable is at
 * 0x16d1a78 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D1A78_H
#define TLG_GAME_OBJECT016D1A78_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_constraint.h"

/* derived names: the class whose vtable is at 0x16d1a78
 * (config/vtables.derived.base.txt), over ConstraintPivot: its creator
 * FUN_00ccfe60 allocates 0xa0 bytes, calls ConstraintData's constructor
 * with 0 (0xccff5e), then stores the vptr and the four points and
 * rotations as two 32-byte copies of (0, 0, 0, 1, 0, 0, 0, 1) (0x14e8480;
 * 0xccff85, 0xccff8e).
 * Registered as "ConstraintFixed" (regs.txt: 0xa0 bytes, parent
 * "ConstraintPivot", FUN_00ccffd0 0xcd0587: "m_rotation0" +0x80,
 * "m_rotation1" +0x90). */
class Object016d1a78 : public ConstraintPivot /* derived name */
{
  public:
    /* inlined in the creator: the pivot built with type 0, then each
     * rotation the identity */
    Object016d1a78(const Name &name)
        : ConstraintPivot(name, 0), m_rotation0(0.0f, 0.0f, 0.0f, 1.0f),
          m_rotation1(0.0f, 0.0f, 0.0f, 1.0f)
    {
    }

    virtual ~Object016d1a78();

  private:
    Float4 m_rotation0; /* +0x80: "m_rotation0" */
    Float4 m_rotation1; /* +0x90: "m_rotation1" */
};

extern Type00503fb0 *D_5945d10; /* derived name: the type of Object016d1a78 */

#endif
