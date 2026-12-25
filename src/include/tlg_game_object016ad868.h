/* src/include/tlg_game_object016ad868.h: the class whose vtable is at 0x16ad868
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AD868_H
#define TLG_GAME_OBJECT016AD868_H

#include "tlg_game_object00774560.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16ad868 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_00799900): it stores the vtable, releases its Name at +0xfc, then
 * tail-calls its base's destructor (0x774560). FUN_00799a70, slot 1, is the
 * deleting one. The destructor is the class's key function, so leaf_00799a10.cpp
 * emits the vtable. The other members are not traced. */
class Object016ad868 : public Object00774560 /* derived name */
{
  public:
    Object016ad868(const Name &name); /* 0x799900, its row named after it (D15) */
    virtual ~Object016ad868();
    virtual void slot6(const Start00774760 *start); /* FUN_00799ae0 (func_00775420.cpp) */
    virtual void slot17(Pose0077bac0 *pose);        /* derived name; FUN_0079a690 */

  private:
    Name namefc;    /* +0xfc */
    int unknown100; /* +0x100: set to 1 by slot 17 when it stores the body's offset */
    u8 unknown104[0xc];
    Float4A unknown110; /* +0x110: the point slot 17 takes the context's position off */
    u8 unknown120[0x10];
    /* +0x130 to +0x150: set by the constructor; the type registration
     * (before the creator's address is stored) names +0x130
     * "AcceptTrunkUpAngle" (a float) and +0x150 "Flags" (an int) */
    float acceptTrunkUpAngle; /* +0x130: 60 */
    float unknown134;         /* +0x134: 0.95; the step toward the body's direction (slot 17) */
    Float4A unknown140;       /* +0x140: (0, 1, 0, 0), `vmovaps`; a direction (slot 17) */
    int flags150;             /* +0x150: 15; registered as "Flags" */
};

#endif
