/* src/include/tlg_game_object016ad7a0.h: the class whose vtable is at
 * 0x16ad7a0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AD7A0_H
#define TLG_GAME_OBJECT016AD7A0_H

#include "tlg_game_link0079ab40.h"
#include "tlg_game_name.h"
#include "tlg_game_object00774560.h"

/* derived names: the class whose vtable is at 0x16ad7a0
 * (config/vtables.derived.base.txt, stored by FUN_007970d0 FUN_00797370), derived from
 * Object00774560: slots 2 to 22 are the base's or override them.
 * Its own fields are traced only where its destructor FUN_00797370 tears them
 * down (the counted references at +0x138, +0x108, the Name at +0xfc); the rest are not traced. */
class Object016ad7a0 : public Object00774560 /* derived name */
{
  public:
    Object016ad7a0(const Name &name); /* FUN_007970d0 */
    virtual ~Object016ad7a0();
    virtual void slot6(const Start00774760 *start); /* FUN_00797500 */
    virtual void slot7(Start00774760 *pose);        /* FUN_00797d40 */
    virtual void slot14(Pose0077bac0 *pose);        /* FUN_00799350 */
    virtual void slot17(Pose0077bac0 *pose);        /* FUN_00799560 */

  private:
    /* the first link kept as the second, then set to a point of the path and a place near it
     * (leaf_00797b10.cpp) */
    void FUN_00797b10(const PathPoint00b0bbf0 *point, const Float4A &place); /* derived name */

    Name namefc; /* +0xfc: released by the destructor (`mov eax, [rbx+0xfc]; shl 5`) */
    /* +0x100, +0x130: two links, each reset by the constructor's body */
    Link0079ab40 link100;
    Link0079ab40 link130;
    int unknown160; /* +0x160: zero from the constructor; 1 from slot 14 while the body is held */
    float
        unknown164; /* +0x164: zero from the constructor; the least angle slot 7 asks (0x7987d7) */
    float unknown168;   /* +0x168: 45.0 from the constructor; the most (0x7987e0) */
    float unknown16c;   /* +0x16c: 0.001 from the constructor; not traced */
    int unknown170;     /* +0x170: handed to the body's tracker at +0x4fe0 by slot 17 */
    int unknown174;     /* +0x174: 1 from the constructor; not traced */
    u8 unknown178[0x8]; /* the rest of the 0x180 bytes the creator allocates; not traced */
};

#endif
